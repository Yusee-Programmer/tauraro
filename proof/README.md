# Tauraro memory-safety core: Lean 4 proofs (gap G-50, first step)

This is a machine-checked development of a **small core calculus** for Tauraro's
ARC floor and borrow elision. It is written in plain Lean 4 (core library only, no
Mathlib). It is a model of the *paper* semantics in
`docs/lang/advanced/12_formal_core.md` §1-§4. It is **not** a model of `tauraroc`.
The gap between the two is described below.

Checked with **Lean 4.15.0** (`x86_64-unknown-linux-gnu`, commit `11651562caae`).
The sources contain no `sorry`, `admit` or `axiom`. The main theorems depend only on
Lean's three standard axioms (`propext`, `Classical.choice`, `Quot.sound`), as
`#print axioms` in `Audit.lean` reports.

## How to check

```sh
# toolchain (what was used here: the GitHub release tarball, because
# release.lean-lang.org is not reachable through this machine's proxy)
curl -sSfL -o lean.tar.zst \
  https://github.com/leanprover/lean4/releases/download/v4.15.0/lean-4.15.0-linux.tar.zst
pip install zstandard   # no zstd binary on this machine
python3 -c "import zstandard,tarfile; tarfile.open(fileobj=zstandard.ZstdDecompressor().stream_reader(open('lean.tar.zst','rb')),mode='r|').extractall('/opt/lean')"
export PATH=/opt/lean/lean-4.15.0-linux/bin:$PATH
# (with a normal network, `elan toolchain install leanprover/lean4:v4.15.0` works too;
#  `lean-toolchain` pins that version)

cd proof            # from the repository root
./check.sh          # clean `lake build` + `#print axioms` + grep for sorry/admit/axiom
```

A clean build takes about **35 s wall / 16 s CPU** on this machine (2 cores, shared
with other jobs). Every module checks in under 10 s.

## Files

| file | contents |
|---|---|
| `Tauraro/Core.lean` | syntax, heap/machine state, small-step `step` function, ownership typing `WT`, reference accounting (`owners`, `bors`, `fields`, `refs`), invariant `Inv` |
| `Tauraro/Count.lean` | counting lemmas (point updates of `countP` over `List.range`) |
| `Tauraro/Safety.lean` | `release_ok`, per-instruction preservation `exec_good`, `good_step`; theorems `no_memory_error`, `rc_invariant`, `leak_only_via_fields`, `no_leak_without_fields` |
| `Tauraro/Leak.lean` | store-free fragment: `no_leak_store_free` |
| `Tauraro/Elision.lean` | `arcL` (the `--no-elide` translation), lock-step simulation, `elision_sound` |
| `Tauraro/Examples.lean` | non-vacuity checks: two ill-typed programs reach `err` (a read and a retain of a freed cell through a dangling borrow) and are proved to be rejected by `WT`; their ARC fallback runs safely; a well-typed program with a borrow, a branch and field store/load runs to the expected trace with and without elision, and is proved well-typed |
| `Audit.lean` | `#print axioms` for the main theorems |
| `check.sh` | one-shot check |

## What is modelled

A first-order, MIR-like statement language over a refcounted heap
(`Core.lean`):

* **Heap cells** `⟨rc, val, fld⟩`: a reference count, an integer payload, and one
  **owning field** (a stand-in for a class field or container slot).
* **Locals** hold a slot `(addr, owned)`. `owned = false` is an **elided borrow**,
  which holds no count.
* **Statements:** `alloc x n` (rc = 1), `dup y x` (**retain**: an ARC aliasing
  bind), `mov y x` (**transfer**), `drop x` (**release**), `borrow b x` / `endb b`
  (a borrow and the end of its region), `print x` (the observable read),
  `write x n`, `store x y` (`x.fld := move y`, which releases the old field
  value: transfer into the heap), `load y x` (`y := x.fld` with a retain; a
  *defined abort* if the field is empty), `ite`, and `loop` (a while loop).
* **Release** decrements the count. At zero it frees the cell and puts the
  release of its owned field on a **pending list**. These are drop glue / in-flight
  releases, run by later machine steps.
* **Memory errors are explicit.** Every heap access, retain or release of a freed
  address steps to the distinguished configuration `err`. The allocator is monotone
  (addresses are never reused), so a stale pointer always hits a freed cell. `err`
  is reached exactly on a use-after-free or a retain/release of a freed cell (the
  double-free class of 12 §1), or on a malformed slot (`drop`/`mov` of a borrow
  slot, `endb` of an owning slot), which the typing also excludes.
* **Ownership typing** `WT N Γ k Γ'` (context in, context out), with `Γ x ∈ {own,
  bor l}`:
  * aliasing binds retain (`dup` is always allowed from a live local);
  * `mov`, `drop` and `store` need an *owning*, *not currently lent* (`NoBor`)
    source;
  * `write` needs an owning, not-lent target (aliasing-xor-mutability `[B-1]` /
    `[B-3]` on the lender);
  * `borrow b x` needs `x` owning. The borrow's region lasts until `endb b`, and
    the lender cannot be dropped, moved, written or stored from in that region;
  * both branches of `ite` must end in the same context (drops are elaborated into
    the branches), and a `loop` body must preserve its context.

## What is proved (exact statements)

`Conf.init P` is the empty machine running `P`, `stepN n` is `n` machine steps,
and `Ctx.empty` is the empty context.

```lean
-- INV-1 / THM-1: no use-after-free, no double free
theorem no_memory_error {N Γf P} (hP : WT N Ctx.empty P Γf) (n : Nat) :
    stepN n (Conf.init P) ≠ Conf.err

-- reference-count invariant (the `Inv` of the THM-1 proof sketch), in every reachable state
theorem rc_invariant {N Γf P} (hP : WT N Ctx.empty P Γf) (n : Nat) {s k}
    (h : stepN n (Conf.init P) = Conf.run s k) :
    (∀ a c, s.H a = some c → c.rc = refs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c)
--   refs N s a = #owning locals holding a + #live heap fields holding a
--               + #pending (drop-glue) releases of a
--   second conjunct: every local, owning or borrowed, points at a live cell

-- INV-2, general form: after normal completion with every local dropped, any
-- surviving cell is held by a field of another surviving cell
theorem leak_only_via_fields {N P} (hP : WT N Ctx.empty P Ctx.empty) (n : Nat) {s k}
    (h : stepN n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c → ∃ p cp, s.H p = some cp ∧ cp.fld = some a

-- INV-2, store-free programs: the heap is empty at normal completion
theorem no_leak_store_free {N P} (hP : WT N Ctx.empty P Ctx.empty) (hsf : sfL P = true)
    (n : Nat) {s k} (h : stepN n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a, s.H a = none

-- THM-ELISION / THM-3: eliding the retain/release of checked borrows is unobservable
theorem elision_sound {N Γf P} (hP : WT N Ctx.empty P Γf) (n : Nat) :
    (stepN n (Conf.init P)).obs = (stepN n (Conf.init (arcL P))).obs ∧
    stepN n (Conf.init (arcL P)) ≠ Conf.err
--   arcL P replaces every `borrow b x … endb b` by `dup b x … drop b` (the pure-ARC,
--   --no-elide program); obs = (trace so far, finished?) | abort | err
```

The supporting results are `good_step` (preservation: `Good` is "well-typed
continuation ∧ `Inv`", or a defined abort, and `err` is never `Good`) and
`sim_step` (lock-step simulation). The simulation relation says the ARC machine
equals the elided machine except that borrow slots are owning, and each cell's
count is higher by exactly its number of live borrows. The proof shows that a
borrowed cell is never freed in the elided machine, because its lender is a
distinct live owner (`CtxOK.bors_zero`). So both machines free the same cells at
the same steps.

## Mapping to the spec

| spec (09_safety_spec.md / 12_formal_core.md) | here | status |
|---|---|---|
| §1 ARC steps `retain`/`release`/`read`, and "memory error = enabled-when fails" | `dup`/`load`, `release`, `print`/`write`/`ite`; failed condition → `Conf.err` | modelled |
| §2 binding table: `let y = new` / alias-retain / move / borrow (elided, `owned = 0`) / field store (retain-or-transfer, old value released) / scope-exit release | `alloc` / `dup` / `mov` / `borrow` / `store` (transfer) and `load` (retain) / explicit `drop` | modelled; scope exit and drop flags appear as explicit `drop`s that the typing checks |
| §3.2 `[use]`, `[move]`, `[shared]`, `[B-1]`, `[B-3]` | `WT` side conditions (`Γ x ≠ none`, `NoBor`, `own`) | shared borrows only |
| THM-1 / **INV-1** | `no_memory_error` | **proved** for the core |
| `Inv(H,R,S)` in the THM-1 sketch: rc = owned cells + counted fields + in-flight transfers, and non-owning cells are backed by an outliving owner | `Inv.rcEq` + `CtxOK.ctxBor`; `rc_invariant` | **proved** (in-flight transfers = pending drop glue only; no calls or threads) |
| THM-2 / **INV-2** (no leaks of tractable forms) | `no_leak_store_free` (heap empty); `leak_only_via_fields` (otherwise only field-held cells survive) | **proved** for store-free programs; with stores, only the weaker statement (INV-2′'s "only cycles" is not derived, see below) |
| **INV-3** (retain xor transfer, never both, never neither) | built into the rules: `store`/`mov` transfer (the source slot dies), `dup`/`load` retain; `rcEq` being preserved by each is the bookkeeping content of INV-3 | **proved as an accounting fact**; the `[E-1]` exhaustiveness of the compiler's escape walkers is a property of the implementation and is not modelled |
| THM-3 / **THM-ELISION**, premises (E1) lender not released, moved or mutated while the borrow lives, and (E2) the borrow does not escape | `elision_sound`; (E1) is `NoBor` on `drop`/`mov`/`write`/`store`; (E2) holds because borrow slots cannot be moved, dropped or stored | **proved** for the core: lock-step equality of observable traces, and the ARC version is also error-free |

## What is NOT covered (gap to the real compiler)

The theorems are about this calculus only. In particular:

1. **Codegen fidelity (12 §8 A1) is still assumed.** Nothing connects `WT` to
   `src/movecheck.tr`, `src/mir.tr` or `src/codegen/c.tr`. In this model the
   retain/release/drop instructions are part of the input program and the judgment
   *checks* them. In the compiler they are *inserted*, and the compiler's own
   checker is a different program. Closing this needs translation validation:
   export the compiler's MIR with its RC operations and check it against (an
   extension of) `WT`. Alternatively, prove the insertion algorithm correct.
2. **Not in the calculus:** function calls and frames (so no argument transfer and no
   interprocedural `consumes` summaries), `return`/`break`/`raise`/`?` cleanup chains,
   runtime **drop flags** (branches must agree statically instead), multiple fields /
   collections / enum and tuple payloads, closures, generics, `__del__`, `Weak`,
   threads and atomic counts (THM-4 is not addressed), `unsafe`/`Pointer`/FFI, and
   allocator reuse (the monotone allocator is a standard modelling choice).
3. **Borrows are simplified:** shared borrows only (no `mut ref`), no reborrowing,
   lexical regions closed by an explicit `endb` (the compiler computes non-lexical
   last use on the MIR CFG), and no region parameters, `from` or `outlives`
   (`[L-1]`..`[L-5]`). A borrow's region is tied to a single lender local.
4. **Leaks:** INV-2′ ("only reference cycles leak") is not derived. The general
   theorem shows that every survivor has a live field pointing at it. The
   pigeonhole step from there to "there is a cycle", and the `[S-2]` acyclicity
   check, are not mechanized.
5. **Partial correctness only:** the theorems quantify over every finite prefix of a
   run (`∀ n`). Termination, deadlock and OOM are out of scope (12 §8 A6).
   `load` of an empty field is a defined abort, not an error.
6. The executable model `tests/spec/core_model.py` and this development are
   separate. They have not been cross-checked against each other or against
   `tauraroc`.

## How much of G-50 this closes

G-50 says: "Nothing is formally proven: INV-1..INV-3 and THM-ELISION are tested,
not mechanized." After this development, the **core** of INV-1, the rc invariant,
INV-2 for the store-free fragment, the INV-3 accounting, and THM-ELISION are
machine-checked for a small first-order calculus. What stays unproven is the link
from that calculus to the compiler (A1), plus everything in the list above. So
G-50 is narrowed but **not** closed. A fair row update would be: "partial:
mechanized core (Lean 4, `proof/`): INV-1, rc invariant, INV-2 (store-free),
THM-ELISION for a first-order calculus with shared borrows; compiler link (A1),
calls, drop flags, mut borrows, regions, threads not mechanized".

Suggested next steps, in order of value:

1. **Translation validation**: have `tauraroc --emit-mir` (or an equivalent dump)
   print each function's RC-annotated MIR in this calculus's vocabulary. Run a
   checker extracted from, or mirroring, `WT` over the accept corpus. A
   *decidable* version of `WT` with a proof that it agrees with `WT` would make
   this checker itself verified.
2. Add **function calls** with per-argument effects (`consumes(fn, i)`) and
   `return`, together with a cleanup-chain epilogue for `break`/`raise`/`?`.
3. Add **drop flags** (maybe-moved locals and conditional release) in place of the
   branch-agreement rule.
4. Add **`mut ref` borrows and region parameters** (`from`/`outlives`), and
   non-lexical ends of regions.
5. Derive **INV-2′** (the cycle lemma) and model `[S-2]`.
6. Add **multiple fields and collections** with recursive drop glue; the pending
   list already generalises to this.
