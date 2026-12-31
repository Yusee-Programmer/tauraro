#!/usr/bin/env bash
# C-step ownership-trace validation gate (12_formal_core.md §8 A1, G-50).
#
# The Lean translation-validation gate (scripts/check_translation_validation.sh)
# checks the compiler's exported core program and live OC-MIR. This gate checks
# the next step, the emitted C, at TESTING level (runs, not all paths):
#
# For every positive program of tests/proof_validate/:
#   1. `tauraroc --emit-proof` (the same Lean export the TV gate kernel-checks).
#   2. `tauraroc --emit c` (the emitted C, unchanged) and a default native build.
#   3. Build the SAME emitted C with -DTAURARO_OWN_TRACE -finstrument-functions
#      (recording layer at the end of runtime/tauraro_rt.h, compiled out by
#      default) and run it with TAURARO_OWN_TRACE_FILE set.
#   4. Its stdout must equal the default build's stdout.
#   5. scripts/cval_check.py must ACCEPT the trace against the exported model
#      (V1 refcount automaton, V2 no leak at exit, V3 frame-exit leak freedom
#      where the OC-MIR gives no escape route, V4 only validated functions run).
#
# Negative tests: corrupt the emitted C (drop a release, duplicate a release,
# drop a retain, add a retain, bypass the primitives with a raw count change,
# drop a release on one path only) and require the
# checker to REJECT each run with the expected check.
#
# Usage: scripts/check_c_validation.sh [path/to/tauraroc]
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
COMPILER="${1:-./tauraroc}"
case "$COMPILER" in /*) ;; *) COMPILER="$ROOT/${COMPILER#./}" ;; esac
[ -x "$COMPILER" ] || { echo "ERROR: compiler not found at $COMPILER"; exit 1; }
CC="${CC:-gcc}"
command -v "$CC" >/dev/null 2>&1 || { echo "ERROR: $CC not found"; exit 1; }

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

POSITIVE=(
  01_alloc_move_drop 02_field_store_load 03_borrow_elision 04_branch_dropflag
  05_loop_break_continue 06_calls_modes 07_throws_raise_qm 09_try_except
  11_recursion 12_try_except_finally 14_for_range_match 15_try_loop_exits
)

# Known C-step divergences found by this gate. Each must still be REJECTED with
# the recorded check and message fragment; once the compiler is fixed the gate
# fails and asks for the program to be moved to POSITIVE.
#   13_with_defer: `with make_res(5) as r:` -- the exported core program
#   (`drop 0`) and OC-MIR (`mDrop 0`) release the resource at the end of the
#   `with` block, the emitted C never releases it (`__auto_type r = make_res(5LL);`,
#   no `_tr_obj_release`); LeakSanitizer confirms the 16-byte leak.
XFAIL=(
  "13_with_defer|V3|activation #1 of 'use_with_defer' returned while object 1 (allocated at make_res 6) is still live"
)

TRACE_CFLAGS=(-O0 -fwrapv -fno-strict-aliasing -w -DTAURARO_OWN_TRACE
  -finstrument-functions -finstrument-functions-exclude-file-list=tauraro_rt.h,tauraro_types.h
  -rdynamic)

# build_traced <dir-with-build/> <exe>
build_traced() {
  "$CC" "${TRACE_CFLAGS[@]}" -I"$1/build" -o "$2" "$1/build/main.c" -lm -ldl -lpthread
}

# emit <name>: emitted Lean, emitted C (in $WORK/<name>/build) and default exe
emit() {
  local n="$1" d="$WORK/$1"
  mkdir -p "$d"
  "$COMPILER" "tests/proof_validate/$n.tr" --emit-proof "$d/$n.lean" >/dev/null
  (cd "$d" && "$COMPILER" "$ROOT/tests/proof_validate/$n.tr" --emit c >/dev/null 2>&1)
  [ -f "$d/build/main.c" ] || { echo "FAIL: --emit c produced no main.c for $n"; exit 1; }
  (cd "$d" && "$COMPILER" "$ROOT/tests/proof_validate/$n.tr" -o "$d/$n.native" >/dev/null 2>&1)
}

pos_ok=0
echo "==> [1/2] Positive C-step trace validation (${#POSITIVE[@]} programs)"
for n in "${POSITIVE[@]}"; do
  d="$WORK/$n"
  emit "$n"
  build_traced "$d" "$d/$n.traced"
  native_out="$("$d/$n.native")"
  traced_out="$(cd "$d" && TAURARO_OWN_TRACE_FILE="$d/trace.txt" "$d/$n.traced")" || {
    echo "FAIL: traced run of $n exited non-zero"; tail -n 5 "$d/trace.txt"; exit 1; }
  if [ "$native_out" != "$traced_out" ]; then
    echo "FAIL: instrumented build of $n changed stdout"
    diff <(echo "$native_out") <(echo "$traced_out") | head -n 10
    exit 1
  fi
  if ! verdict="$(python3 scripts/cval_check.py "$d/$n.lean" "$d/trace.txt")"; then
    echo "FAIL: $n: $verdict"
    exit 1
  fi
  echo "  PASS $n: $verdict"
  pos_ok=$((pos_ok + 1))
done

xf_ok=0
echo "==> Known C-step divergences (must still be rejected: ${#XFAIL[@]})"
for e in "${XFAIL[@]}"; do
  IFS='|' read -r n want frag <<< "$e"
  d="$WORK/$n"
  emit "$n"
  build_traced "$d" "$d/$n.traced"
  (cd "$d" && TAURARO_OWN_TRACE_FILE="$d/trace.txt" "$d/$n.traced" >/dev/null 2>&1) || true
  if verdict="$(python3 scripts/cval_check.py "$d/$n.lean" "$d/trace.txt")"; then
    echo "FAIL: known divergence $n is now ACCEPTED ($verdict): move it to POSITIVE and update the docs"
    exit 1
  fi
  case "$verdict" in
    "REJECT $want:"*"$frag"*) ;;
    *) echo "FAIL: known divergence $n rejected differently than recorded: $verdict"; exit 1 ;;
  esac
  echo "  XFAIL $n (known codegen leak, see comment above): $verdict"
  xf_ok=$((xf_ok + 1))
done

# mutate <name> <label> <expected-check> <python-replace-expr>
neg_ok=0
NEG_TOTAL=7
mutate() {
  local n="$1" label="$2" want="$3" pyexpr="$4"
  local d="$WORK/$n" m="$WORK/mut_${n}_$RANDOM"
  mkdir -p "$m/build"
  cp "$d/build/"* "$m/build/"
  MAIN="$m/build/main.c" python3 -c "
import os
p = os.environ['MAIN']; s = open(p).read()
$pyexpr
assert t != s, 'mutation pattern not found'
open(p, 'w').write(t)
"
  build_traced "$m" "$m/exe"
  (cd "$m" && TAURARO_OWN_TRACE_FILE="$m/trace.txt" "$m/exe" >/dev/null 2>&1) || true
  local verdict
  if verdict="$(python3 scripts/cval_check.py "$d/$n.lean" "$m/trace.txt")"; then
    echo "FAIL: checker ACCEPTED corrupted C ($label): $verdict"
    exit 1
  fi
  case "$verdict" in
    "REJECT $want:"*) ;;
    *) echo "FAIL: corrupted C ($label) rejected for the wrong reason (want $want): $verdict"; exit 1 ;;
  esac
  echo "  PASS rejected: $label -> $verdict"
  neg_ok=$((neg_ok + 1))
}

echo "==> [2/2] Negative tests: corrupted emitted C must be rejected ($NEG_TOTAL)"
mutate 04_branch_dropflag "missing release (run_branch drops no Token)" V3 \
  't = s.replace("    _tr_obj_release(tok, _trdrop_Token);\n", "", 1)'
mutate 01_alloc_move_drop "duplicated release (b released twice)" V1 \
  't = s.replace("    _tr_obj_release(b, _trdrop_Node);\n", "    _tr_obj_release(b, _trdrop_Node);\n    _tr_obj_release(b, _trdrop_Node);\n", 1)'
mutate 02_field_store_load "missing retain on field store (h.item = x)" V1 \
  't = s.replace("Item* _cltmp_t1 = _tr_obj_retain(x);", "Item* _cltmp_t1 = x;", 1)'
mutate 06_calls_modes "missing retain on owned return (copy_keep returns r)" V1 \
  't = s.replace("return _tr_obj_retain(r);", "return r;", 1)'
mutate 06_calls_modes "extra retain (a retained, never released)" V3 \
  't = s.replace("    a->val = 5LL;\n", "    a->val = 5LL;\n    _tr_obj_retain(a);\n", 1)'
mutate 02_field_store_load "retain done by a raw count increment (bypasses the traced primitives)" V1 \
  't = s.replace("Item* _cltmp_t1 = _tr_obj_retain(x);", "Item* _cltmp_t1 = ({ (*(size_t*)x)++; x; });", 1)'
mutate 12_try_except_finally "missing release on the early-return path only (flag == 0)" V3 \
  't = s.replace("            _tr_obj_release(h, _trdrop_Handle);\n            return 1LL;", "            return 1LL;", 1)'

echo "==> C-step trace validation gate PASSED: $pos_ok/${#POSITIVE[@]} positive programs accepted, $neg_ok/$NEG_TOTAL corrupted-C runs rejected, $xf_ok/${#XFAIL[@]} known divergence(s) still rejected"
