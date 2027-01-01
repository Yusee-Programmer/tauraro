# 02 — Building and Contributing to Tauraro

---

## Prerequisites

- GCC or Clang on `PATH` (the compiler shells out to whichever it detects — see
  `detect_c_compiler` in `src/main.tr`).
- A `tauraroc` binary to bootstrap from. No binary is checked in: build one from the
  portable C seed in `bootstrap/c/` (below), or use a release download.

Tauraro has **no separate build system of its own**: "building Tauraro" means using
a `tauraroc` to compile `src/main.tr` (the compiler's own source) into a new
`tauraroc`. It is not a Cargo/Rust project.

---

## The Bootstrap (Self-Hosting) Build

The compiler is written in Tauraro and compiles itself. From a fresh clone:

```bash
bash scripts/stage0.sh ./stage0                       # C compiler over bootstrap/c/
./stage0 src/main.tr -o tauraroc --link runtime/tauraro_llvm.c
```

`scripts/build.sh` (Linux/macOS) and `scripts/build.ps1` (Windows) do the second
step with the binary named by `BOOTSTRAP_BIN` (default: `tauraroc` on `PATH`).
`--link runtime/tauraro_llvm.c` supplies the LLVM shim the compiler refers to.

A change to `src/*.tr` isn't "real" until it survives the fixpoint:

```bash
bash scripts/fixpoint.sh
```

It builds stage0 from `bootstrap/c/`, then stage1, stage2 and stage3 from
`src/main.tr`, and requires (1) **stage2 and stage3 byte-identical** and
(2) `stage2 --emit c` to equal `bootstrap/c/` (the committed seed is fresh).
`--no-seed-check` skips the second check.

When `src/` or the generated C changes, regenerate the seed and commit it:

```bash
bash scripts/regen-bootstrap.sh ./tauraroc            # .ps1 variant for Windows
```

It runs `--emit c` on `src/main.tr`, replaces `bootstrap/c/` with the result and
copies `runtime/tauraro_llvm.c` in as `module_tauraro_llvm.c`. Do this with a
compiler built from your current sources, so that the seed matches what that
compiler emits.

---

## "Never Patch Generated C Files"

`build/*.c`, `build/include/**/*.c`, `build/tauraro_types.h` are **always
regenerated** by `CGenerator` on every compile. Any hand-edit to a file under
`build/` is silently overwritten the next time `tauraroc` runs.

**Rule:** every fix goes into the `.tr` source (`src/`, `std/`) or the
hand-written runtime header (`runtime/tauraro_rt.h`), then you rebuild. If you find
yourself editing a `.c` file to test a fix, that's a signal to find the codegen
function in `src/codegen/c.tr` that emits that pattern and fix it there instead.

This also applies to GCC-crash workarounds — e.g. `pragma GCC optimize(...)` in
generated C triggers an implicit-LTO crash on GCC 15.2/MinGW; the fix is to never
emit that pragma from `c.tr`, not to strip it from `build/*.c` after the fact.

---

## Runtime Header Sync Rule

`runtime/tauraro_rt.h` is the **canonical, hand-written runtime** (allocator macros,
`TrStr` refcounting, `_TrIOPoll`, collection helpers, etc.). It is the single source
of truth.

- `main.tr`'s `read_runtime_header` searches, in order: `tauraro/runtime/tauraro_rt.h`
  (repo-relative), next to the compiler binary, `<bin>/runtime/`, then paths relative
  to the input source file, then `runtime/` in the CWD, and last a walk up from the
  compiler binary.
- After every compile, `sync_headers_to_runtime` writes the *active* runtime header
  back to `tauraro/runtime/tauraro_rt.h` — so editing the copy that ships next to a
  binary and recompiling will propagate back to the canonical copy. **But the
  intended direction is: edit `runtime/tauraro_rt.h` directly, then rebuild.**
- If a packaged install exists at `~/.taupkg/bin/tauraroc-windows-x64/` (this
  machine has one), it has its own `runtime/tauraro_rt.h` and `std/` copies — these
  are a **separate, packaged distribution** used by `taupkg`-installed projects
  (e.g. watax, templa). After blessing a new `tauraroc.exe` and/or runtime header,
  copy the updated `tauraroc.exe`, `runtime/`, and `std/` into that directory too if
  external projects need the fix. (Path layout observed:
  `~/.taupkg/bin/tauraroc-windows-x64/{tauraroc.exe, runtime/, std/}`.)

---

## Validation Checklist Before "Blessing" a New Binary

"Blessing" = treating a newly built `tauraroc` as the new baseline, which in the
repository means committing a regenerated `bootstrap/c/`.

1. **Self-host fixpoint and seed** — `bash scripts/fixpoint.sh`.
2. **Regression, soundness and example suites** — `bash scripts/run_tests.sh`
   (`tests/lang`, `tests/regression`), `bash scripts/run_soundness.sh`
   (`tests/soundness/{reject,accept}`), `bash scripts/run_examples.sh`
   (`examples/`, with golden output).
3. **Memory changes** — `bash scripts/leak_check.sh`, `bash scripts/fuzz_check.sh`,
   and on Linux
   `LEAKS=1 bash scripts/asan_check.sh $(cat tests/asan_clean.list)`. A test listed
   in `tests/asan_clean.list` must stay leak-free; `tests/asan_leak_allow.list`
   currently has one entry (`global_assign_from_local`, see G-52 in the known gaps).
4. **Docs** — `bash scripts/check_doc_claims.sh` and
   `python3 scripts/gen_explain.py --check`.
5. **Bless** — `bash scripts/regen-bootstrap.sh <new binary>` and commit the seed.

---

## What CI runs

| Workflow | Jobs |
|---|---|
| `.github/workflows/build.yml` | `build` (Linux x64/arm64, Windows x64, macOS arm64), `build-termux-android`, `benchmark` (pushes to `master` of the main repository), `release` (`v*` tags) |
| `.github/workflows/verify.yml` | `docs` (retired claims, `--explain` table, metrics report), `lean-proof` (`proof/check.sh`), `bootstrap-fixpoint`, `fuzz-and-fmt` (`fmt_check.sh`, `audit_check.sh`, `lint_check.sh`, `check_translation_validation.sh`, `check_c_validation.sh`, `tests/fuzz/ci_fuzz.sh ci`), `std-strict` (`std_strict_metric.sh`), `ub-oracle` and `compile-speed` (both non-blocking), `fuzz-nightly` (scheduled) |
| `.github/workflows/o2-diff.yml` | manual: `-O1` vs `-O2` output comparison on macOS |
| `.github/workflows/auto-resolve-conflicts.yml` | repository automation |

`scripts/check_translation_validation.sh` needs Lean 4.15.0 and checks the proofs
exported by `--emit-proof` for `tests/proof_validate/`;
`scripts/check_c_validation.sh` checks ownership traces of *runs* of the emitted C
(testing level, not a proof).

---

## Metrics and known-answer vectors

Two scripts publish numbers rather than pass/fail verdicts (CI posts them to the step summary):

- `bash scripts/compile_speed.sh [--full] [--json FILE]` — how fast `tauraroc` processes its own source:
  best-of-`RUNS` seconds, peak RSS and Tauraro source lines per second for `--check` and `--emit c`
  (`--full` adds the complete self-host build, gcc included). Run it before and after a change that touches
  the front end or codegen; compare on a quiet machine, since shared CI runners are noisy.
- `bash scripts/project_metrics.sh` — std strict-clean share, ASan leak-allowlist size, corpus sizes and
  documented diagnostic codes, counted from the committed lists.

Crypto changes: `tests/vectors/*.kat` hold the known-answer vectors read by `tests/lang/330`-`335`
(Project Wycheproof plus FIPS/NIST/RFC values); regenerate them with `python3 scripts/gen_crypto_kat.py`.
A change to a `std.crypto` primitive must keep those tests green, and a fix for a mismatch gets a vector.

Platform and edition rules live in [11 — Platform Support Tiers](11_platform_support_tiers.md) and
[12 — Language Editions Policy](12_editions_policy.md).

---

## Running a Single Example

```bash
./tauraroc examples/05_strings.tr -o /tmp/test && /tmp/test
```

(On Windows the binary is `tauraroc.exe`.)

Useful variants while developing:

```bash
# Inspect generated C without compiling
./tauraroc.exe examples/05_strings.tr --emit c
# -> writes build/ (main.c, tauraro_types.h, tauraro_rt.h, module_*.c)

# Type-check only, no codegen
./tauraroc.exe examples/05_strings.tr --check

# Compile and run in one step (no .exe kept)
./tauraroc.exe --run examples/05_strings.tr

# Debug build: ASAN + bounds-check assertions, useful for memory bugs
./tauraroc.exe --debug -o /tmp/test_dbg.exe examples/05_strings.tr && /tmp/test_dbg.exe
```

On Windows (PowerShell), paths and the `&&`-equivalent differ — see the CLI
reference in `docs/lang/01_intro.md`.

---

## Commit Conventions

There is no `CONTRIBUTING.md` in this repo yet; conventions are inferred from
`git log --oneline`. Observed style:

- **Imperative, descriptive sentences**, often starting with a verb: "Enhance
  memory management by...", "Fix...", "Add...", "Refactor...".
- Commits frequently describe the **why** (which leak/bug class) and the
  **what** (which files/functions changed), sometimes in a single long sentence
  for substantial multi-part fixes.
- Multi-step session work is often summarized as a numbered list inside one
  commit message (see e.g. `cd1e52b`), rather than split into many tiny commits.
- No enforced prefix convention; recent history often uses an area prefix
  (`docs:`, `codegen:`, `proof:`), and plain descriptions are just as common.

Example from recent history:
```
Enhance memory management by introducing _tr_empty_heap_str for safe empty
string handling and updating string-related functions to prevent
use-after-free issues.
```

**Do not commit automatically** — per project convention, the user commits changes
manually unless they explicitly ask you to create a commit.

---

Previous: [How the Compiler Works ←](01_architecture.md) · Next: [Memory Model Internals →](03_memory_model_internals.md)
