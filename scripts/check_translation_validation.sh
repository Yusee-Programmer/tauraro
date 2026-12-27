#!/usr/bin/env bash
# End-to-end compiler-to-Lean translation validation gate (12_formal_core.md §8 A1).
#
# For every positive test under tests/proof_validate/:
#   1. Compiles and runs natively with ./tauraroc to verify runtime behavior.
#   2. Emits a Lean 4 validation proof via `./tauraroc --emit-proof <out.lean>`
#      covering BOTH the core calculus (Tauraro.Validate) AND live Perceus
#      OC-MIR CFGs (Tauraro.MirValidate).
#   3. Checks no forbidden proof keywords in emitted source.
#   4. Typechecks the emitted .lean file with Lean 4.15.0 (lake env lean) and
#      verifies #print axioms reports only standard Lean axioms for every
#      core and live-MIR theorem.
#
# For every negative emitter test (unsupported constructs):
#   - Verifies `--emit-proof` exits non-zero with [PROOF-UNSUPPORTED] and writes
#     no fake .lean output file.
#
# For every negative Lean proof-corruption test:
#   - Mutates a real emitted .lean proof (core AND live OC-MIR: leak, UAF,
#     dangling borrow, drop-flag misuse, MIR leak, MIR double-drop, MIR missing
#     edge drop / unbalanced join, MIR use-after-drop) and verifies Lean 4.15.0's
#     kernel REJECTS it.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
COMPILER="${1:-./tauraroc}"
[ -x "$COMPILER" ] || { echo "ERROR: compiler not found at $COMPILER"; exit 1; }
command -v lake >/dev/null 2>&1 || { echo "ERROR: lake not found on PATH (export PATH=/workspace/lean-4.15.0-linux/bin:\$PATH)"; exit 1; }
[ -d "$ROOT/proof/.lake/build" ] || { echo "==> Building proof/.lake/build first"; (cd "$ROOT/proof" && lake build); }

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

POSITIVE=(
  "tests/proof_validate/01_alloc_move_drop.tr"
  "tests/proof_validate/02_field_store_load.tr"
  "tests/proof_validate/03_borrow_elision.tr"
  "tests/proof_validate/04_branch_dropflag.tr"
  "tests/proof_validate/05_loop_break_continue.tr"
  "tests/proof_validate/06_calls_modes.tr"
  "tests/proof_validate/07_throws_raise_qm.tr"
  "tests/proof_validate/09_try_except.tr"
  "tests/proof_validate/11_recursion.tr"
  "tests/proof_validate/12_try_except_finally.tr"
  "tests/proof_validate/13_with_defer.tr"
  "tests/proof_validate/14_for_range_match.tr"
  "tests/proof_validate/15_try_loop_exits.tr"
)

UNSUPPORTED=(
  "tests/proof_validate/08_unsupported_list.tr"
  "tests/proof_validate/10_unsupported_multi_field.tr"
  "tests/proof_validate/16_unsupported_unsafe.tr"
)

pos_ok=0
echo "==> [1/3] Positive translation-validation tests (${#POSITIVE[@]})"
for f in "${POSITIVE[@]}"; do
  base="$(basename "$f" .tr)"
  exe="$WORK/$base"
  lean_out="$WORK/$base.lean"
  lean_ax="$WORK/${base}_ax.lean"

  # 1. Native compile + run
  rm -rf build
  "$COMPILER" "$f" -o "$exe" >/dev/null 2>&1 || { echo "FAIL: native compile failed for $f"; exit 1; }
  run_out="$("$exe")"

  # 2. Emit Lean proof (core + live OC-MIR)
  emit_msg="$("$COMPILER" "$f" --emit-proof "$lean_out")"

  # 3. Forbid sorry / admit / axiom / native_decide / unsafe in emitted source
  if grep -v '^--' "$lean_out" | grep -nE '\b(sorry|admit|native_decide|unsafe)\b|^axiom '; then
    echo "FAIL: forbidden token in emitted proof for $f"
    exit 1
  fi

  # 4. Lean kernel check + axiom audit (core + live OC-MIR)
  cp "$lean_out" "$lean_ax"
  cat << 'EOF' >> "$lean_ax"
#print axioms Tauraro.Emitted.emitted_valid
#print axioms Tauraro.Emitted.emitted_no_memory_error
#print axioms Tauraro.Emitted.emitted_rc_invariant
#print axioms Tauraro.Emitted.emitted_leak_only_cycles
#print axioms Tauraro.Emitted.emitted_elision_sound
#print axioms Tauraro.Emitted.Mir.emitted_mir_valid
#print axioms Tauraro.Emitted.Mir.emitted_mir_no_error
#print axioms Tauraro.Emitted.Mir.emitted_mir_no_leak
#print axioms Tauraro.Emitted.Mir.emitted_mir_balanced_join
EOF
  if grep -q "theorem emitted_no_leak_store_free" "$lean_out"; then
    echo "#print axioms Tauraro.Emitted.emitted_no_leak_store_free" >> "$lean_ax"
  fi

  if ! ax_out="$(cd "$ROOT/proof" && lake env lean "$lean_ax" 2>&1)"; then
    echo "FAIL: Lean rejected emitted proof for $f"
    echo "$ax_out" | head -n 30
    exit 1
  fi
  if echo "$ax_out" | grep -qE 'sorryAx|Lean\.ofReduceBool|Lean\.trustCompiler'; then
    echo "FAIL: forbidden axiom in emitted proof for $f"
    echo "$ax_out"
    exit 1
  fi
  if echo "$ax_out" | grep -qE 'error:|warning:'; then
    echo "FAIL: unexpected Lean diagnostic for $f"
    echo "$ax_out"
    exit 1
  fi

  extra=""
  if grep -q "theorem emitted_no_leak_store_free" "$lean_out"; then
    extra=", store-free=zero-leak"
  fi
  run_one="$(echo "$run_out" | tr '\n' ' ' | sed 's/ *$//')"
  echo "  PASS $base: $emit_msg | run=[$run_one]$extra"
  pos_ok=$((pos_ok + 1))
done
rm -rf build

rej_ok=0
echo "==> [2/3] Unsupported-construct rejection tests (${#UNSUPPORTED[@]})"
for f in "${UNSUPPORTED[@]}"; do
  base="$(basename "$f" .tr)"
  lean_out="$WORK/$base.lean"
  if out="$("$COMPILER" "$f" --emit-proof "$lean_out" 2>&1)"; then
    echo "FAIL: expected --emit-proof to reject $f, but it succeeded: $out"
    exit 1
  fi
  if ! echo "$out" | grep -Fq "[PROOF-UNSUPPORTED]"; then
    echo "FAIL: expected [PROOF-UNSUPPORTED] diagnostic for $f, got: $out"
    exit 1
  fi
  if [ -e "$lean_out" ]; then
    echo "FAIL: rejected file $f still wrote $lean_out"
    exit 1
  fi
  echo "  PASS reject $base: $(echo "$out" | head -n 1)"
  rej_ok=$((rej_ok + 1))
done

echo "==> [3/3] Negative Lean proof-corruption tests (8: 4 core + 4 live OC-MIR)"
corrupt_ok=0
check_corrupt() {
  local label="$1"
  local file="$2"
  local out
  if out="$(cd "$ROOT/proof" && lake env lean "$file" 2>&1)"; then
    echo "FAIL: Lean ACCEPTED corrupted proof ($label)!"
    exit 1
  fi
  if echo "$out" | grep -q "unexpected token"; then
    echo "FAIL: corrupted proof ($label) failed with a syntax error instead of ownership rejection:"
    echo "$out" | head -n 10
    exit 1
  fi
  echo "  PASS rejected corruption: $label"
  corrupt_ok=$((corrupt_ok + 1))
}

# Core calculus corruptions (Tauraro.Validate)
python3 -c 's=open("'"$WORK"'/01_alloc_move_drop.lean").read().replace("[call 0 1 [],\n   drop 0]", "[call 0 1 []]"); assert "drop 0" not in s.split("emittedMain")[1].split("local macro")[0]; open("'"$WORK"'/corrupt_leak.lean","w").write(s)'
check_corrupt "core leak (missing drop in 01_alloc_move_drop)" "$WORK/corrupt_leak.lean"

sed 's/endb 1,/endb 1,\n    print 1,/' "$WORK/03_borrow_elision.lean" > "$WORK/corrupt_uaf.lean"
check_corrupt "core use-after-free (print after endb in 03_borrow_elision)" "$WORK/corrupt_uaf.lean"

grep -v '^    endb 1,$' "$WORK/03_borrow_elision.lean" > "$WORK/corrupt_dangling.lean"
check_corrupt "core dangling borrow [B-1] (missing endb before drop in 03_borrow_elision)" "$WORK/corrupt_dangling.lean"

sed 's/dropf 1,/drop 1,/' "$WORK/04_branch_dropflag.lean" > "$WORK/corrupt_dropflag.lean"
check_corrupt "core drop-flag misuse (dropf -> drop in 04_branch_dropflag)" "$WORK/corrupt_dropflag.lean"

# Live OC-MIR corruptions (Tauraro.MirValidate)
python3 -c 's=open("'"$WORK"'/01_alloc_move_drop.lean").read(); p=s.index("def mirFn_0"); t=s[p:].replace("      MirOp.mDrop 0", "", 1); t=t.replace(",\n      ]", "]").replace(",\n      ,", ","); assert t!=s[p:]; s2=s[:p]+s[p:].replace("      MirOp.mDrop 0", "      MirOp.mEval [] []", 1); open("'"$WORK"'/corrupt_mir_leak.lean","w").write(s2)'
check_corrupt "MIR leak (mDrop removed in 01_alloc_move_drop)" "$WORK/corrupt_mir_leak.lean"

python3 -c 's=open("'"$WORK"'/01_alloc_move_drop.lean").read(); p=s.index("def mirFn_0"); s2=s[:p]+s[p:].replace("MirOp.mDrop 0", "MirOp.mDrop 0,\n      MirOp.mDrop 0", 1); assert s2!=s; open("'"$WORK"'/corrupt_mir_double_drop.lean","w").write(s2)'
check_corrupt "MIR double-drop (duplicate mDrop in 01_alloc_move_drop)" "$WORK/corrupt_mir_double_drop.lean"

python3 -c 's=open("'"$WORK"'/04_branch_dropflag.lean").read(); s2=s.replace("[⟨0, 2, false, [0]⟩]", "[]", 1); assert s2!=s; open("'"$WORK"'/corrupt_mir_edge_drop.lean","w").write(s2)'
check_corrupt "MIR unbalanced join (missing edgeDrop in 04_branch_dropflag)" "$WORK/corrupt_mir_edge_drop.lean"

python3 -c 's=open("'"$WORK"'/04_branch_dropflag.lean").read(); p=s.index("def mirFn_0"); s2=s[:p]+s[p:].replace("MirOp.mDrop 0", "MirOp.mDrop 0,\n      MirOp.mEval [] [0]", 1); assert s2!=s; open("'"$WORK"'/corrupt_mir_uaf.lean","w").write(s2)'
check_corrupt "MIR use-after-drop (mEval borrow after mDrop in 04_branch_dropflag)" "$WORK/corrupt_mir_uaf.lean"

echo "==> Translation validation gate PASSED: $pos_ok/${#POSITIVE[@]} positive, $rej_ok/${#UNSUPPORTED[@]} unsupported rejected, $corrupt_ok/8 corruptions rejected"
