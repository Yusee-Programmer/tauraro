# Tauraro memory-safety core: Lean 4 proofs (gap G-50)

This is a machine-checked development of a **small core calculus** for Tauraro's
ARC floor, borrow elision, function calls with per-parameter ownership modes,
early returns with cleanup chains, and drop flags. It is written in plain Lean 4
(core library only, no Mathlib). It models the *paper* semantics in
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

A clean build takes about **40 s wall / 21 s CPU** on this machine (2 cores, shared
with other jobs).

## Files

| file | contents |
|---|---|
| `Tauraro/Core.lean` | syntax (statements, parameter modes, function table), heap / frame / machine state, small-step `step` function (incl. `call`, `ret`, `dropf`), ownership typing `WT`, `FnOK`/`FnsOK`, reference accounting (`owners`, `bors`, `stkOwners`, `fields`, `refs`), invariants `CtxOK`, `ParOK`, `Inv`, frame typing `FramesOK` |
| `Tauraro/Count.lean` | counting lemmas (point updates of `countP` over `List.range`; pending-list and cleanup-list counts) |
| `Tauraro/Base.lean` | context-update lemmas, weakening at joins (`CtxOK.sub`, `Inv.sub`), liveness, `release_ok`, the `Good` predicate |
| `Tauraro/Call.lean` | argument passing: `bind_ok` (binding preserves the accounting and the frame invariants) |
| `Tauraro/Safety.lean` | per-instruction preservation `exec_good` (every statement incl. `call`/`ret`/`dropf`/`nop`), `good_step`; theorems `no_memory_error`, `rc_invariant`, `leak_only_via_fields`, `no_leak_without_fields` |
| `Tauraro/Leak.lean` | store-free fragment: `no_leak_store_free` |
| `Tauraro/Cycle.lean` | INV-2′: `leak_only_cycles` (pigeonhole on the parent chain), `no_leak_acyclic` |
| `Tauraro/Elision.lean` | `arcL`/`arcF` (the `--no-elide` translation), `bind_sim`, lock-step simulation `sim_step`, `elision_sound` |
| `Tauraro/Examples.lean` | non-vacuity checks (see below) |
| `Audit.lean` | `#print axioms` for the main theorems |
| `check.sh` | one-shot check |

## What is modelled

A first-order, MIR-like statement language over a refcounted heap, with a
function table and a call stack (`Core.lean`):

* **Heap cells** `⟨rc, val, fld⟩`: a reference count, an integer payload, and one
  **owning field** (a stand-in for a class field or container slot). The
  allocator is monotone (addresses are never reused), so a stale pointer always
  hits a freed cell.
* **Frames.** Every frame has `N` local slots; a slot is `(addr, owned)`.
  `owned = false` is a non-owning reference (an elided local borrow or a borrowed
  parameter). The state holds the running frame's locals `R` and a stack `stk` of
  suspended callers, each with its locals, its continuation and the local `dst`
  that receives the return value.
* **Statements:** `alloc x n` (rc = 1), `dup y x` (**retain**), `mov y x`
  (**transfer**), `drop x` (**release**), `borrow b x` / `endb b` (a borrow and the
  end of its region), `print x` (the observable read), `write x n`, `store x y`
  (`x.fld := move y`, old field value released), `load y x` (`y := x.fld` with a
  retain; *defined abort* if the field is empty), `ite`, `loop`, and new:
  * `dropf x` — **drop flag**: release `x` if it still holds its value, do nothing
    if it was moved. The runtime flag is the presence of the slot (`R x = none` =
    flag `moved`), exactly the "guarded release" of 12 §2;
  * `call dst f args` — each parameter of `f` has a **mode** (the compiler's
    per-parameter ownership summary): `bor` (borrowed: the callee gets a
    non-owning slot, no count changes), `mov` (consumed: the count is
    transferred, the caller's slot dies), `cpy` (by value under the ARC floor:
    the call retains, both own a count);
  * `ret x` — return the owned value of `x` to the caller's `dst`, from **any
    nesting depth** (inside branches and loops: the rest of the body is
    discarded). Its **cleanup chain** puts every other live slot of the callee
    frame on the pending list: owned slots are released, non-owning slots are
    no-op markers. In the bottom frame `ret` exits the program, releasing every
    owned slot;
  * `nop` — the join point after a branch (inserted by the machine; it is where
    the typing weakens contexts, see `Sub`).
* **Release** decrements the count. At zero it frees the cell and puts the release
  of its owned field on the **pending list** (drop glue / in-flight releases, run
  by later machine steps before the next statement).
* **Memory errors are explicit.** Every heap access, retain or release of a freed
  address steps to `err`. `err` is reached exactly on a use-after-free or a
  retain/release of a freed cell (the double-free class of 12 §1), or on a
  malformed slot/call (`drop`/`mov` of a non-owning slot, `endb` of an owning
  slot, unknown function, arity mismatch, falling off the end of a function body),
  which the typing also excludes.
* **Ownership typing** `WT F N Γ k Γ'` with `Γ x ∈ {own, bor l, par, may}`:
  * aliasing binds retain (`dup` from any *usable* local: `own`, `bor`, `par`);
  * `mov`, `drop`, `store` need an owning, not-lent (`NoBor`) source; `write` an
    owning, not-lent target (`[B-1]`/`[B-3]`);
  * `borrow b x` needs `x` owning; the lender cannot be dropped, moved, written or
    stored from until `endb b`;
  * **branches** may end in different contexts; at the join both are weakened
    (`Sub`) to a common context in which a local that is live on one path and
    moved on the other becomes `may` (maybe-moved). `may` locals cannot be read,
    lent or reassigned; they can only be released with `dropf`. Loops carry an
    explicit invariant context, also reached by `Sub`;
  * **calls** (`ArgsOK`): every argument is usable; a consumed argument is owning
    and not lent; no argument, and no lender of a borrowed argument, is consumed
    by a later argument of the same call (so `f(&x, move x)` is rejected); the
    caller continues with the consumed arguments removed and `dst` owning;
  * **functions** (`FnOK`): distinct parameters, body typed from the parameter
    context (`bor ↦ par`, `cpy`/`mov ↦ own`) with output `Ctx.dead`, i.e. every
    path must end in `ret` (falling off the end is impossible: `Ctx.dead`
    violates `CtxOK.bnd`). A `par` local behaves like a shared borrow: it can be
    read and retained, never dropped, moved, stored or written;
  * `ret x` needs `x` owning and **no live local borrow** (`endb` first); its
    output context is arbitrary (the rest is dead code).

## What is proved (exact statements)

`F : FnTab` is the function table, `N` the frame size, `Conf.init P` the empty
machine running main body `P`, `stepN F N n` is `n` machine steps, `Ctx.empty`
the empty context. `FnsOK F N` says every function in `F` is well-typed (`FnOK`).

```lean
-- INV-1 / THM-1: no use-after-free, no double free
theorem no_memory_error {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) :
    stepN F N n (Conf.init P) ≠ Conf.err

-- reference-count invariant (the `Inv` of the THM-1 proof sketch), in every reachable state
theorem rc_invariant {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) :
    (∀ a c, s.H a = some c → c.rc = refs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧
    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c)
--   refs N s a = #owning locals of the running frame holding a
--              + #owning locals of all suspended frames holding a
--              + #live heap fields holding a + #pending releases (a, true)
--   second/third conjunct: every local of every frame, owning or not, points at a live cell

-- INV-2, general form: after normal completion with every local dropped, any
-- surviving cell is held by a field of another surviving cell
theorem leak_only_via_fields {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c → ∃ p cp, s.H p = some cp ∧ cp.fld = some a

-- INV-2, store-free programs (main body and every function body): the heap is empty
theorem no_leak_store_free {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hFs : SFtab F) (hP : WT F N Ctx.empty P Ctx.empty) (hsf : sfL P = true)
    (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a, s.H a = none

-- INV-2′: only reference cycles leak. fldIter H m r = follow the field m times from r
theorem leak_only_cycles {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c →
      ∃ r m j, 0 < m ∧ fldIter s.H m r = some r ∧ fldIter s.H j r = some a

-- INV-2 under [S-2]: a final heap without field cycles is empty
theorem no_leak_acyclic {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = [])
    (hacyc : ∀ r m, 0 < m → fldIter s.H m r ≠ some r) : ∀ a, s.H a = none

-- THM-ELISION / THM-3: eliding the retain/release of checked borrows and of
-- borrowed parameters is unobservable
theorem elision_sound {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) :
    (stepN F N n (Conf.init P)).obs = (stepN (arcF F) N n (Conf.init (arcL P))).obs ∧
    stepN (arcF F) N n (Conf.init (arcL P)) ≠ Conf.err
--   arcL replaces every `borrow b x … endb b` by `dup b x … drop b`; arcF also turns
--   every `bor` parameter into a `cpy` parameter (the call retains, the callee's
--   cleanup chain releases it at `ret`); obs = (trace so far, finished?) | abort | err
```

Supporting results: `good_step` (preservation of `Good` = "well-typed continuation ∧
`Inv` ∧ well-typed suspended frames", or a defined abort; `err` is never `Good`),
`bind_ok` (argument passing), `exec_good`, `sim_step` (lock-step simulation). The
invariant `Inv` says: the running frame agrees with its context (`CtxOK`), every
borrowed parameter points at a cell owned by a *suspended* frame (`ParOK`), every
count equals `refs`, and every pending no-op marker points at a cell still owned
by some frame. The simulation relation says the ARC machine equals the elided one
except that all slots are owning, pending markers are real releases, and each
cell's count is higher by its number of non-owning references (`exc` = borrows +
borrowed parameters of every frame + pending markers). The key fact is `exc_zero`:
a cell with no owning local in any frame has no non-owning reference either, so
both machines free the same cells at the same steps.

## Non-vacuity checks (`Examples.lean`)

All runs are evaluated in the kernel (`rfl`).

* Ill-typed programs that reach `err`, each proved rejected by `WT`:
  `uafProg` (read through a borrow after the lender's drop), `dfProg` (retain of a
  freed cell), `aliasProg` (`f(&x, move x)`: the callee drops the consumed
  parameter, then reads the borrowed one — rejected by `ArgsOK`), `flagBad` (a
  local moved on one branch, then dropped unconditionally — after the join it is
  `may`, and `drop` needs a definite owner).
* A well-typed program `exProg` with a function `pickFn(p: bor, q: mov)` that
  returns early **from inside a branch** (first call) and **from inside a loop**
  (second call), each time with a live local temporary released by the cleanup
  chain, followed by a local moved on one branch only and released by `dropf`.
  Proved: `pickFn_ok`, `exF_ok : FnsOK exF 6`, `exProg_wt : WT exF 6 Ctx.empty
  exProg Ctx.empty`. Evaluated: it prints 7, 1, 7, 9 and finishes, with the heap
  empty at the end; its pure-ARC version (`arcF`, `arcL`) prints the same and
  finishes; plus the `elision_sound` and `no_memory_error` instances.

## Mapping to the spec

| spec (09_safety_spec.md / 12_formal_core.md) | here | status |
|---|---|---|
| §1 ARC steps `retain`/`release`/`read`, "memory error = enabled-when fails" | `dup`/`load`/`cpy`-call, `release`, `print`/`write`/`ite`/`loop`; failed condition → `Conf.err` | modelled |
| §1 runtime state `⟨H, R, S⟩`, `Cell = (val, owned, flag)` | `St.H`, `St.R`, `St.stk`; `owned` = slot bit; `flag` = slot presence | modelled (no threads `T`) |
| §2 binding table: new / alias-retain / move / borrow (elided) / field store / scope-exit release | `alloc` / `dup` / `mov` / `borrow` / `store`, `load` / explicit `drop`, `dropf` | modelled |
| §2 "scope exit / `return` / `break` / `raise` / `?`: for each local with `owned ∧ flag = live`: release" | `ret` cleanup chain (`slots`, pending list), from any nesting depth; `dropf` | **`return` modelled**; `break`/`raise`/`?` not |
| §2 "last-use transfer to a callee: transfer" | `mov` parameters | modelled |
| compiler summaries `consumes(fn, i)` / borrow params (`src/mir.tr`) | `Mode` per parameter, checked against the callee body by `FnOK` | the *declared* modes are checked; the compiler's fixpoint inference is not modelled |
| §3.2 `[use]`, `[move]`, `[shared]`, `[B-1]`, `[B-3]`, `mv_merge` (maybe-moved) | `WT` side conditions, `ArgsOK`, `Sub`/`may` at joins | shared borrows only |
| THM-1 / **INV-1** | `no_memory_error` | **proved** for the core with calls |
| `Inv(H,R,S)` of the THM-1 sketch: rc = owned cells + counted fields + in-flight transfers; non-owning cells backed by an outliving owner | `Inv.rcEq` (all frames, fields, pending), `CtxOK.ctxBor`, `ParOK`, `Inv.mark`; `rc_invariant` | **proved** (in-flight transfers = pending releases; argument transfer is atomic in one step) |
| THM-2 / **INV-2**, **INV-2′** | `no_leak_store_free`, `leak_only_via_fields`, `leak_only_cycles`, `no_leak_acyclic` | **proved**: store-free ⇒ no leak; in general every survivor is reachable from a field cycle; no field cycle ⇒ no leak |
| `[S-2]` acyclicity check | assumed semantically (`hacyc` on the final heap) | the static check itself is not modelled |
| **INV-3** (retain xor transfer) | `store`/`mov`/`mov`-params transfer, `dup`/`load`/`cpy`-params retain; preservation of `rcEq` is the bookkeeping content | **proved as an accounting fact**; `[E-1]` walker exhaustiveness is not modelled |
| THM-3 / **THM-ELISION**, (E1) lender not released/moved/mutated, (E2) no escape | `elision_sound`; (E1) is `NoBor` on `drop`/`mov`/`write`/`store`/consumed args and suspension of the caller during a call; (E2) holds because non-owning slots cannot be moved, dropped, stored or returned | **proved** for local borrows and borrowed parameters |

## What is NOT covered (gap to the real compiler)

The theorems are about this calculus only. In particular:

1. **Codegen fidelity (12 §8 A1) is still assumed.** Nothing connects `WT` to
   `src/movecheck.tr`, `src/mir.tr` or `src/codegen/c.tr`. Here the RC operations,
   drop flags (`dropf`) and parameter modes are part of the input program and the
   judgment *checks* them; in the compiler they are *inserted/inferred*. Closing this
   needs translation validation (export RC-annotated MIR, check it against a
   decidable version of `WT`) or a proof of the insertion algorithm.
2. **Calls are simplified:** first-order calls to a static table; each frame has
   the same fixed number `N` of slots; argument binding is one atomic step; only
   owned values are returned (no returned borrows, so no `[L-1..5]` region
   checking); no closures, methods, generics, varargs or default arguments; the
   compiler's `consumes`/`returns_owned` *inference* is not modelled (only that
   the declared modes are respected by the callee body).
3. **Early exits:** only `return`. `break`, `continue`, `raise` and `?` are not in
   the calculus. `ret` requires every local borrow to be ended first (`endb`); the
   compiler ends borrows at last use instead. The cleanup chain releases in variable
   order, not reverse declaration order; this is unobservable here because there is
   no `__del__`.
4. **Drop flags:** a maybe-moved (`may`) local can only be released with `dropf`;
   re-initialising or reading it is not modelled. Joins only weaken `own`/moved to
   `may`; borrows must agree on both branches.
5. **Not in the calculus:** multiple fields / collections / enum and tuple payloads
   (one owning field per cell), `__del__`, `Weak`, threads and atomic counts (THM-4
   is not addressed), `unsafe`/`Pointer`/FFI, allocator reuse.
6. **Borrows:** shared only (no `mut ref`), no reborrowing, lexical regions closed by
   `endb`, no region parameters, `from` or `outlives`.
7. **Leaks:** INV-2′ is proved for the final state of a normally completing run; the
   static `[S-2]` check is not modelled (its semantic content is the `hacyc`
   premise of `no_leak_acyclic`).
8. **Partial correctness only:** the theorems quantify over every finite prefix of a
   run (`∀ n`). Termination, deadlock and OOM are out of scope (12 §8 A6). `load`
   of an empty field is a defined abort.
9. `tests/spec/core_model.py` and this development are separate and have not been
   cross-checked against each other or against `tauraroc`.

## How much of G-50 this closes

G-50 says: "INV-1..INV-3 and THM-ELISION are tested … and proven only for a small
mechanized core". With this development the **core** now also covers function calls
with per-argument `bor`/`cpy`/`mov` effects, returned owned values, `return` from any
nesting depth with its cleanup chain, drop flags with maybe-moved joins, and INV-2′.
INV-1, the rc invariant, INV-2/INV-2′ and THM-ELISION are machine-checked for that
calculus. What stays unproven is the link from the calculus to the compiler (A1),
plus the items above. So G-50 is narrowed but **not** closed. A fair row update
would be: "partial: mechanized core (Lean 4, `proof/`): INV-1, rc invariant, INV-2
(store-free) and INV-2′ (only field cycles leak), THM-ELISION for a first-order
calculus with shared borrows, calls with borrow/copy/consume parameters, `return`
cleanup chains and drop flags; compiler link (A1), `break`/`raise`/`?`, `mut ref`,
regions, collections, threads not mechanized".

Suggested next steps, in order of value:

1. **Translation validation**: dump each function's RC-annotated MIR (with its
   parameter modes and drop flags) in this calculus's vocabulary and check it with a
   decidable `WT` proved equivalent to this one.
2. `break`/`continue`/`raise`/`?` as further exits to the same cleanup chain (a
   labelled-exit continuation stack; `ret` already shows the accounting).
3. `mut ref` borrows, region parameters (`from`/`outlives`), returned borrows and
   non-lexical region ends.
4. Multiple fields and collections with recursive drop glue (the pending list
   already generalises to this), and the static `[S-2]` check.
