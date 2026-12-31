# Tauraro memory-safety core: Lean 4 proofs (gap G-50)

This is a machine-checked development of a **small core calculus** for Tauraro's
ARC floor, borrow elision, function calls with per-parameter ownership modes,
drop flags, and **non-local exits**: `return` from any depth, `break` /
`continue` out of loops, and the error exits `raise` and `?`, each with the
release of the locals it leaves. It is written in plain Lean 4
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

A clean build takes about **35 s wall / 22 s CPU** on this machine (2 cores, shared
with other jobs).

## Files

| file | contents |
|---|---|
| `Tauraro/Core.lean` | syntax (statements, parameter modes, function table), heap / frame / machine state, small-step `step` function (incl. `call`, `ret`, `dropf`, `brk`, `cont`, the loop-end marker `lend`, `raise`, `qm`), ownership typing `WTL` (indexed by the stack of enclosing loop invariants; `WT` = `WTL` outside loops), `FnOK`/`FnsOK`, reference accounting (`owners`, `bors`, `stkOwners`, `fields`, `refs`), invariants `CtxOK`, `ParOK`, `Inv`, run-time continuation typing `KT` / `Tl` / `LoopOK`, frame typing `FramesOK` |
| `Tauraro/Count.lean` | counting lemmas (point updates of `countP` over `List.range`; pending-list and cleanup-list counts) |
| `Tauraro/Base.lean` | context-update lemmas, weakening at joins (`CtxOK.sub`, `Inv.sub`), liveness, `release_ok`, clearing the locals of an exit (`clr`, `clrR`, `CtxOK.clr`), the `Good` predicate |
| `Tauraro/Call.lean` | argument passing: `bind_ok` (binding preserves the accounting and the frame invariants) |
| `Tauraro/Safety.lean` | typing of an exit's releases (`wt_dropfs`), per-instruction preservation `exec_good` (every statement incl. `call`/`ret`/`dropf`/`nop`/`brk`/`cont`/`raise`/`qm`), `lend_good` (the loop-end marker), `good_step`; theorems `no_memory_error`, `rc_invariant`, `leak_only_via_fields`, `no_leak_without_fields` |
| `Tauraro/Exit.lean` | exit-specific theorems `break_exit`, `continue_exit`, `raise_exit`, `qm_exit` |
| `Tauraro/Leak.lean` | store-free fragment: `no_leak_store_free` |
| `Tauraro/Cycle.lean` | INV-2′: `leak_only_cycles` (pigeonhole on the parent chain), `no_leak_acyclic` |
| `Tauraro/Elision.lean` | `arcL`/`arcF` (the `--no-elide` translation), `bind_sim`, lock-step simulation `sim_exec` / `sim_lend` / `sim_step`, `elision_sound` |
| `Tauraro/Examples.lean` | non-vacuity checks (see below) |
| `Tauraro/Validate.lean` | decidable translation validator for `12 §8 A1` (`checkWTL`, `checkFnOK`, `checkFns`, `checkProg`, `checkProgEmpty`) with `joinCtx` LUB joins and bounded fixed-point `findLoopInv`; soundness theorems and end-to-end corollaries |
| `Tauraro/MirValidate.lean` | mechanized live OC-MIR/Perceus CFG ownership validator mirroring `src/mir.tr` (`PerceusFunction`, `MirStmt`, `MirTerm`, `PerceusEdgeDrop`); proves `checkMirFn_no_error`, `checkMirFn_no_leak`, `checkMirFn_balanced_join`, and `checkMirProg_sound` using only `[propext, Quot.sound]` |
| `Tauraro/TryFinally.lean` | verified lowering for `try`/`except`/`finally` (incl. handler local cleanup and re-raise) and `with` resource-scope blocks into the core calculus (`lowerFin`, `tryFin`, `lowerExcept`, `tryExceptFin`, `withBlock`, `lowerExcept_wt`, `tryExceptFin_wt`, `tryExceptFin_no_memory_error`, `tryExceptFin_rc_invariant`, `tryExceptFin_elision_sound`) |
| `Tauraro/MutRef.lean` | standalone multi-level `mut ref` reborrowing and lexical region/outlives calculus (`mut_no_memory_error`, `mut_rc_invariant`, `mut_exclusive`, `mut_region_outlives`); single-level exclusive `mut ref` (`mborrow`/`mwrite`/`endmb`, `core_mut_exclusive`, THM-ELISION) is also folded directly into `Core.lean` |
| `Tauraro/Closures.lean` | closures with refcounted environment cells, capture modes (`bor` zero-RC / `cpy` retain / `mov` transfer), `mkClo` / `callClo`, lender liveness, and drop glue (`clo_no_memory_error`, `clo_rc_invariant`, `clo_elision_sound`, plus positive and negative typing tests) |
| `Tauraro/Threads.lean` | multi-threaded ownership, `Send`/`Shareable` (`12 §5`), `Mutex`, `Chan`, detached `spawn`, structured-concurrency scoped task groups (`scopeOpen`/`scopeSpawnBor`/`scopeSpawnMut`/`scopeJoin`), and THM-4 data-race freedom (`no_data_race`, `stepN_no_data_race`, `ex_scoped_task_group_race_free`) |
| `Audit.lean` | `#print axioms` for the main theorems |
| `check.sh` | one-shot check |

## What is modelled

A first-order, MIR-like statement language over a refcounted heap, with a
function table and a call stack (`Core.lean`):

* **Heap cells** `⟨rc, val, fld⟩`: a reference count, an integer payload, one **owning field** (`fld`), a list of **owned elements** (`elems : List Addr`, `List` collections), **owned dict entries** (`entries : List (Nat × Addr × Addr)`, `Dict` keys and values with collision replacement drop glue), and **owned set elements** (`setElems : List (Nat × Addr)`, `Set` collections with duplicate-drop and discard), all released by multi-element drop glue (`gluePend`). The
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
    the typing weakens contexts, see `Sub`);
  * **non-local exits** (see the next section): `brk ds` (`break`), `cont ds`
    (`continue`), `raise e x`, `qm r` (`r?`), and the machine-inserted loop-end
    marker `lend x body`.
* **Loops and their exits.** Entering `loop x body` (test true) runs
  `body ++ lend x body :: k`: the marker `lend x body` is the back edge (it
  re-tests `x` like the loop itself) and marks where the loop ends in the flat
  continuation. `brk ds` runs `dropf d` for every `d ∈ ds` (the
  flag-guarded release of the exited scope's locals: owned slots are
  released, already-moved ones skipped), a join `nop`, and then continues
  **after** the innermost marker (`atLend` finds it); `cont ds` does the same
  but continues **at** the marker (the loop test). The rest of the loop body
  is discarded. Like the other RC operations of the calculus, the release
  list `ds` is part of the program and is *checked* by the typing (below),
  not computed by the machine.
* **Error exits.** `raise e x` is the error exit of a `throws` function:
  `e := Err(move x)` -- a fresh cell with tag (`val`) `1` whose owning field
  receives `x`'s reference -- then `ret e` (cleanup chain, the caller's
  receiving local owns `e`). It is executed as the three statements
  `alloc e 1; store e x; ret e`. `qm r` is `r?`: if `r`'s tag is non-zero
  (an error) it continues as `ret r` (the error value is passed on as-is,
  owned by the receiver), otherwise it does nothing. Several frames
  propagate an error by `qm` after each call; at the bottom frame `ret`
  ends the program and releases everything.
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
    output context is arbitrary (the rest is dead code, which must not contain
    a loop-end marker at its top level: markers are never typed in source);
  * **loops** are typed under a stack `L` of the enclosing loops' invariant
    contexts: `WTL F N L Γ k Γ'`, and the body of `loop x body` with invariant
    `Γi` is typed under `Γi :: L`. `WT F N = WTL F N []` (function bodies and the
    main program), so the main theorems below have the same statements as
    before;
  * `brk ds` / `cont ds` (innermost loop invariant `Γi`, the head of `L`): no
    live local borrow, no `d ∈ ds` is a borrowed parameter, and after
    clearing `ds` the context weakens to `Γi` (`Sub (clr Γ ds) Γi`). So every
    owning local that is dead after the loop *must* be in `ds`, and nothing
    live after the loop may be in it (it would be dead, but `Γi` says it is
    owned). The output context is arbitrary (dead code);
  * `raise e x`: `e` a fresh local, `x` owned, no live local borrow (as for
    `ret`); `qm r`: `r` owned and no live local borrow (the error path is a
    `ret r`), and the Ok path continues in the same context.

**Run-time continuations** are flat lists in which the markers of the
enclosing loops are interleaved with the rest of their bodies. They are typed
segment by segment (`KT`, Core.lean): a typed segment up to the innermost
marker `lend x body`, whose loop facts hold (`LoopOK`: the invariant `Γi`
admits drop flags, the body is typed from `Γi` back to `Γi`), then the
continuation of the enclosing loops, typed from `Γi`. The dead rest of a
segment after `ret`/`brk`/`cont`/`raise` is not typed, but the continuation
past each marker is: that is where `brk` and `cont` jump. Suspended frames'
continuations (a call from inside a loop) are typed the same way.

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

-- INV-2′: only reference cycles leak. HeapPath H m r a = m-step heap-reference path (fld or elems)
theorem leak_only_cycles {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c →
      ∃ r m j, 0 < m ∧ HeapPath s.H m r r ∧ HeapPath s.H j r a

-- INV-2 under [S-2]: a final heap without field cycles is empty
theorem no_leak_acyclic {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = [])
    (hacyc : ∀ r m, 0 < m → ¬ HeapPath s.H m r r) : ∀ a, s.H a = none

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

All of the above quantify over programs of the extended language: `break`,
`continue`, `raise` and `?` are statements of the calculus, every one of them
is a case of the preservation proof (`exec_good`), of the store-free proof
(`exec_sf`) and of the elision simulation (`sim_exec`, with `sim_lend` for the
loop-end marker). So no use-after-free and no double free, exact counts in every
state, and the leak theorems hold for programs that leave loops by
`break`/`continue` and functions by `return`/`raise`/`?` from any nesting depth.
(`raise` is not store-free: its error cell's field owns the payload; programs
that raise get `leak_only_cycles` / `no_leak_acyclic`, not `no_leak_store_free`.)

Exit-specific theorems (`Exit.lean`), for every reachable state of a
well-typed program (`h : stepN F N n (Conf.init P) = Conf.run s …`):

```lean
-- break: jump past the innermost marker after the flag-guarded releases of ds;
-- after them the frame (clrR s.R ds: every local of ds gone) agrees with the loop
-- invariant Γi, from which the code after the loop is typed; every owning local
-- not in ds is live after the loop. (No leak of the exited scope; each released
-- local is cleared, so it is released once.)
theorem break_exit {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {ds : List Var}
    {k : List Stmt} (h : stepN F N n (Conf.init P) = Conf.run s (.brk ds :: k))
    (hp : s.pend = []) :
    ∃ L0 Γi Γe x body k', atLend k = .lend x body :: k' ∧
      step F N (.run s (.brk ds :: k)) = .run s (ds.map .dropf ++ .nop :: k') ∧
      KT F N L0 Γi k' Γe ∧ CtxOK N Γi (clrR s.R ds) ∧
      (∀ d ∈ ds, clrR s.R ds d = none) ∧
      (∀ y a, s.R y = some (a, true) → y ∉ ds → Γi y ≠ none)

-- continue: the same, but the step continues at the marker (the loop test):
--   step F N (.run s (.cont ds :: k)) = .run s (ds.map .dropf ++ .nop :: .lend x body :: k')
--   and additionally LoopOK F N L0 Γi x body
theorem continue_exit … 

-- raise in a callee (caller frame f): after 4 steps the caller runs with its
-- receiving local owning a fresh error cell (rc 1, tag 1) whose field holds the
-- payload a; the rest of the heap is unchanged; the pending list is the callee's
-- cleanup chain WITHOUT x (the payload's reference is moved, not released)
theorem raise_exit {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {e x : Var}
    {k : List Stmt} {f : Frame} {fs : List Frame}
    (h : stepN F N n (Conf.init P) = Conf.run s (.raise e x :: k))
    (hp : s.pend = []) (hst : s.stk = f :: fs) :
    ∃ a s', s.R x = some (a, true) ∧
      stepN F N 4 (.run s (.raise e x :: k)) = .run s' f.k ∧
      s'.R = upd f.R f.dst (some (s.next, true)) ∧ s'.stk = fs ∧
      s'.H s.next = some ⟨1, 1, some a⟩ ∧ (∀ b, b ≠ s.next → s'.H b = s.H b) ∧
      s'.pend = slots N (upd s.R x none) ∧ s'.next = s.next + 1 ∧ s'.out = s.out

-- ?: on an error (tag ≠ 0) the step continues as `ret r`, else with the rest
theorem qm_exit {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {r : Var}
    {k : List Stmt} (h : stepN F N n (Conf.init P) = Conf.run s (.qm r :: k))
    (hp : s.pend = []) :
    ∃ a c, s.R r = some (a, true) ∧ s.H a = some c ∧
      step F N (.run s (.qm r :: k)) = .run s (if c.val ≠ 0 then .ret r :: k else k)
```

What "released exactly once" means here: an exit's releases are `dropf`s, so a
local is released only if it still holds its value, and its slot is cleared by
the release (`clrR`); `rc_invariant` holds in every state reached during and after
the exit, so no count is ever decremented without a matching owning reference
disappearing (no double release, `no_memory_error`) and none is left behind;
`break_exit` / `continue_exit` say that the frame after the releases is exactly
the loop's invariant frame (nothing of the exited scope survives); for `ret` /
`raise` / `?` the cleanup chain puts every live slot of the frame except the
returned one on the pending list, which later steps run before the next
statement. The leak theorems (`leak_only_via_fields`, `leak_only_cycles`,
`no_leak_acyclic`, `no_leak_store_free`) say that at normal completion of a
program that drops its locals, every surviving cell is held only through heap
fields (only cycles of field references survive; with no field cycle nothing
does) -- including cells that were owned only by frames left by an exit.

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
* **Exits.** `bcProg` (`bcProg_wt`): a loop whose body allocates a temporary;
  the first iteration `continue`s releasing it, the second prints it and
  `break`s releasing it. It prints 5 and finishes with the heap empty; its ARC
  version prints the same. `leakBrk`, a `break []` that forgets the body's
  local, runs to completion with the cell still allocated, and is rejected by
  `WT … Ctx.empty`. `rxProg` (`rxF_ok`, `rxProg_wt`): `fail(p: bor, q: mov)`
  raises `q` from inside a loop with a function temporary and a loop
  temporary live; `mid(p: bor)` calls it and propagates the error with `?`;
  `main` reads the payload of the error it receives (prints 1) and releases
  everything: the heap is empty at the end (the temporaries were released by
  the raise's cleanup chain, the error cell and its payload by `main`); its ARC
  version prints the same.

## Mapping to the spec

| spec (09_safety_spec.md / 12_formal_core.md) | here | status |
|---|---|---|
| §1 ARC steps `retain`/`release`/`read`, "memory error = enabled-when fails" | `dup`/`load`/`cpy`-call, `release`, `print`/`write`/`ite`/`loop`; failed condition → `Conf.err` | modelled |
| §1 runtime state `⟨H, R, S⟩`, `Cell = (val, owned, flag)` | `St.H`, `St.R`, `St.stk`; `owned` = slot bit; `flag` = slot presence | modelled (no threads `T`) |
| §2 binding table: new / alias-retain / move / borrow (elided) / field store / scope-exit release | `alloc` / `dup` / `mov` / `borrow` / `store`, `load` / explicit `drop`, `dropf` | modelled |
| §2 "scope exit / `return` / `break` / `raise` / `?`: for each local with `owned ∧ flag = live`: release" | `ret` cleanup chain (`slots`, pending list), from any nesting depth; `brk ds` / `cont ds` = `dropf` of the exited scope's locals + jump to the innermost loop-end marker; `raise e x` = error cell owning the payload + `ret`; `qm r` = `ret r` on error; `dropf` | **modelled**: `return`, `break`, `continue`, `raise` (as the error return of a `throws` function) and `?`; `try`/`except` handlers, `finally`/`defer` and `break value` are not |
| §2 "last-use transfer to a callee: transfer" | `mov` parameters | modelled |
| compiler summaries `consumes(fn, i)` / borrow params (`src/mir.tr`) | `Mode` per parameter, checked against the callee body by `FnOK` | the *declared* modes are checked; the compiler's fixpoint inference is not modelled |
| §3.2 `[use]`, `[move]`, `[shared]`, `[B-1]`, `[B-3]`, `mv_merge` (maybe-moved) | `WT` side conditions, `ArgsOK`, `Sub`/`may` at joins | shared borrows only |
| THM-1 / **INV-1** | `no_memory_error` | **proved** for the core with calls |
| `Inv(H,R,S)` of the THM-1 sketch: rc = owned cells + counted fields + in-flight transfers; non-owning cells backed by an outliving owner | `Inv.rcEq` (all frames, fields, pending), `CtxOK.ctxBor`, `ParOK`, `Inv.mark`; `rc_invariant` | **proved** (in-flight transfers = pending releases; argument transfer is atomic in one step) |
| THM-2 / **INV-2**, **INV-2′** | `no_leak_store_free`, `leak_only_via_fields`, `leak_only_cycles`, `no_leak_acyclic` | **proved**: store-free ⇒ no leak; in general every survivor is reachable from a field cycle; no field cycle ⇒ no leak |
| `[S-2]` acyclicity check | assumed semantically (`hacyc` on the final heap) | the static check itself is not modelled |
| **INV-3** (retain xor transfer) | `store`/`mov`/`mov`-params transfer, `dup`/`load`/`cpy`-params retain; preservation of `rcEq` is the bookkeeping content | **proved as an accounting fact**; `[E-1]` walker exhaustiveness is not modelled |
| THM-3 / **THM-ELISION**, (E1) lender not released/moved/mutated, (E2) no escape | `elision_sound`; (E1) is `NoBor` on `drop`/`mov`/`write`/`store`/consumed args and suspension of the caller during a call; (E2) holds because non-owning slots cannot be moved, dropped, stored or returned | **proved** for local borrows and borrowed parameters |

## How the exits map to the compiler (informal)

This correspondence is argued by reading the compiler, not proved; the model is
a model of the calculus, not of the C that `tauraroc` emits.

* **`break` / `continue`.** On the default (HIR) path, `src/sema.tr` lowers
  `break` and `continue` by first appending `SAutoDrop` statements for every
  droppable local of the scopes opened since the innermost loop
  (`append_drops_from(hb, loop_scope_base[top])`, plus `append_while_exit_drops`
  for locals re-declared in the loop body) and then the jump. `src/codegen/c.tr`
  emits those drops and then a plain C `break;` / `continue;` (`gen_stmt`,
  `SBreak` / `SContinue`), and `gen_block` does not emit the scope-end drops of
  a block that ends in `return`/`break`/`continue`/`raise` (`_gb_jumps`), since
  the exit already released them. That is `brk ds` / `cont ds`: `ds` is the
  list sema computes, and the typing condition `Sub (clr Γ ds) Γi` is what that
  list must satisfy. On the MIR path (`src/mir.tr`), `break`/`continue` are
  `TGoto` edges to the loop's exit/header blocks and Perceus places drops on
  CFG edges (`_perceus_add_edge_drop`), which is the same shape (releases on
  the exit edge, then the jump).
* **`return`.** `p_emit_return_with_drops` (`src/codegen/c.tr`) saves the
  return value, releases every live, not-yet-dropped tracked local that the
  return expression does not move (walking the live list in reverse), then
  returns the saved value: the `ret x` cleanup chain (every live slot but the
  returned one).
* **`raise`.** `p_emit_raise_with_drops` builds the `Err` result first (the
  payload may read the locals), then releases every live owned local the
  payload does not move, then returns it: `raise e x` = `alloc e 1; store e x;
  ret e`. In C the `Result` is a by-value struct; the model boxes it in a heap
  cell whose tag is `val` and whose field owns the payload.
* **`?`.** The `ETryExpr` case of `gen_expr` tests the tag and takes the error
  exit `p_qr_expr_err_exit`, which releases the live owned locals and returns
  the error: `qm r`. The compiler's choice of *which* locals to release there is
  fail-closed (`_qr_scan`: when unsure it keeps a local, i.e. leaks rather than
  double-frees); the model requires the exact set.

The model checks a given release list; it does not verify that sema / MIR
compute it (that is the same "codegen fidelity" assumption A1 as for every
other RC operation; see item 1 below).

## What is NOT covered (gap to the real compiler)

The theorems are about this calculus only. In particular:

1. **Codegen fidelity (12 §8 A1) is narrowed on the front end; C/LLVM checking remains open.**
   `tauraroc --emit-proof <out.lean>` (`src/proof_emit.tr`) exports live programs
   in the core subset (from `HirProgram`, `MirSummary`, and `proven_borrows`)
   into self-contained Lean 4.15.0 files importing `Tauraro.Validate`, proving
   `emitted_valid`, `emitted_no_memory_error`, `emitted_rc_invariant`,
   `emitted_leak_only_cycles`, `emitted_elision_sound`, and (when store/raise-free)
   `emitted_no_leak_store_free` by pure kernel reduction (no `sorry`, `admit`,
   custom axioms, or `native_decide`). Constructs outside `Tauraro.Core` are
   rejected explicitly with `[PROOF-UNSUPPORTED]`. Run
   `scripts/check_translation_validation.sh` to verify positive programs
   (`tests/proof_validate/`), unsupported rejections, and corrupted-proof
   rejections. **The MIR -> C step is checked at testing level only, not proved**
   (see "C-step trace validation" below): `scripts/check_c_validation.sh` runs
   the emitted C of the validated programs under a recording build and checks
   each run's refcount events against the object-level consequences of the
   exported, Lean-validated model. No proof covers the emitted C/LLVM text,
   and the C is *not* an operation-by-operation implementation of the exported
   OC-MIR (the C backend has its own parameter convention; details below).
2. **Calls are simplified:** first-order calls to a static table; each frame has
   the same fixed number `N` of slots; argument binding is one atomic step; only
   owned values are returned (no returned borrows, so no `[L-1..5]` region
   checking); no methods, generics, varargs or default arguments in `Core.lean`
   (closures are covered separately in `Closures.lean`: env cells, `bor`/`cpy`/`mov`
   captures, `clo_no_memory_error`, `clo_rc_invariant`, `clo_elision_sound`); the
   compiler's `consumes`/`returns_owned` *inference* is not modelled (only that
   the declared modes are respected by the callee body).
3. **Early exits:** `return`, `break`, `continue`, `raise` and `?` are in the core
   calculus. `try`/`except`/`finally` and `with` are covered in `TryFinally.lean` as
   *verified lowerings* into the core (`tryFin`, `tryExceptFin`, `withBlock`; theorems
   `tryExceptFin_wt`, `tryExceptFin_no_memory_error`, and `lowerFin_no_raw_raise_or_qm`:
   every exit path runs the `finally` body), not as new primitive statements, so the
   theorem is about the lowering the proof defines, not the one `src/` performs (that
   link is the A1 validator's job). Not modelled: `defer`, labelled breaks and
   `break value` (loop expressions). `raise` is modelled only as the error *return* of
   a `throws` function (which is how the compiler implements it: no unwinding);
   propagation through several frames is one `?` per frame. Every exit requires every
   local borrow to be ended first (`endb`); the compiler ends borrows at last use
   instead. An exit's release list is explicit and checked, not computed. Releases run
   in list / variable order, not reverse declaration order; this is unobservable here
   because there is no `__del__`. The exit theorems describe one step
   (`break`/`continue`/`?`) or four (`raise`); the releases themselves and their drop
   glue then run in later steps, covered by the invariant, not by a closed-form
   statement.
4. **Drop flags:** a maybe-moved (`may`) local can only be released with `dropf`;
   re-initialising or reading it is not modelled. Joins only weaken `own`/moved to
   `may`; borrows must agree on both branches.
5. **Not in the core calculus:** multi-field structs / enum and tuple payloads (one owning field `fld` per cell, alongside owned `List`/`Dict`/`Set` collections), `__del__`, `Weak`, atomic refcounts (`Arc` cross-thread `dup`/`drop`; multi-threaded THM-4 data-race freedom and scoped task groups stay standalone in `Threads.lean` because `Core.lean` is deterministic single-threaded), `unsafe`/`Pointer`/FFI, allocator reuse, and emitted C/LLVM text fidelity.
6. **Borrows:** `Core.lean` models both shared borrows (`borrow`/`endb`) and single-level exclusive `mut ref` borrows (`mborrow`/`mwrite`/`endmb`, Aliasing XOR Mutability `core_mut_exclusive`, and THM-ELISION `elision_sound`). Multi-level reborrowing chains and explicit lexical region `Outlives` stay in `MutRef.lean`.
7. **Leaks:** INV-2′ is proved for the final state of a normally completing run; the
   static `[S-2]` check is not modelled (its semantic content is the `hacyc`
   premise of `no_leak_acyclic`).
8. **Partial correctness only:** the theorems quantify over every finite prefix of a
   run (`∀ n`). Termination, deadlock and OOM are out of scope (12 §8 A6). `load`
   of an empty field is a defined abort.
9. `tests/spec/core_model.py` and this development are separate and have not been
   cross-checked against each other or against `tauraroc`.

## C-step trace validation (testing level, not proof)

`scripts/check_c_validation.sh` (CI step next to the translation-validation
step in `.github/workflows/verify.yml`) checks the step from the exported core
program / live OC-MIR to the emitted C. What it is, exactly:

* **Recorder.** A block at the very end of `runtime/tauraro_rt.h`, compiled
  only with `-DTAURARO_OWN_TRACE` (and only in the `_TR_MAIN` unit), wraps the
  class-object primitives `_tr_obj_alloc` / `_tr_obj_retain` /
  `_tr_obj_release` as used by the emitted `main.c` and the generated drop glue
  in `tauraro_types.h`, and writes one line per event: object serial, count
  before the operation, the C function (`__func__`) and the source line (from
  the emitted `#line`s), plus `F` when a release frees. gcc's
  `-finstrument-functions` (runtime headers excluded, names by `dladdr`)
  records function entries/exits. A retain/release of a freed or never-traced
  pointer is recorded and the program stops before touching the memory. The
  emitted C is compiled **unchanged** (`tauraroc --emit c`), at `-O0`.
  Without the macro the block preprocesses to nothing: the preprocessed
  program, the emitted C, the executables of all 16 `tests/proof_validate/`
  programs, and a self-rebuilt `tauraroc` are byte-identical to before.
* **Checker** (`scripts/cval_check.py`, reads the trace and the Lean file
  emitted by `--emit-proof`; it does not parse C):
  * V1, refcount automaton per object: retain/release only on live traced
    objects; the runtime's count before each operation equals the count
    rebuilt from that object's events (so no count change bypasses the
    primitives); free exactly when the count reaches 0. (C-level counterpart
    of `emitted_no_memory_error` / `emitted_mir_no_error`.)
  * V2, normal termination and every object freed at exit (`emitted_no_leak_*`,
    `emitted_leak_only_cycles` for these acyclic programs, `emitted_mir_no_leak`).
  * V3, frame-exit leak freedom: for every activation of a function to which
    the exported model gives no escape route (no OC-MIR `tReturn`/`tRaise`
    consumes an owned RC place, and no core function reachable from it stores
    into an object derived from its own parameters), every object allocated
    while the activation is on the stack is freed before it returns (the
    C-level counterpart of `emitted_mir_no_leak`, `own p = 0` at every exit).
    The escape analysis only selects where V3 applies: a wrong "escape-free"
    verdict can only make the checker reject a correct run (fail-closed).
  * V4, only functions exported and validated as both a core `FnDef` and an
    OC-MIR `MirFn` run, with properly nested entries/exits.
  * The gate also requires the recording build's stdout to equal the default
    build's.
* **Results** (re-run with `bash scripts/check_c_validation.sh ./tauraroc`):
  12 of the 13 positive translation-validation programs are accepted (07, 09
  and 11 allocate no class objects, so only V4 and the stdout comparison say
  anything for them). Seven corrupted variants of the emitted C are rejected:
  a missing release (V3), a duplicated release (V1), a missing retain on a
  field store and on an owned return (V1), an extra retain (V3), a retain done
  by a raw count increment that bypasses the primitives (V1), and a release
  missing on one path only (`12`, `flag == 0`, V3).
* **Divergence found and fixed.** `13_with_defer` was rejected (V3): for
  `with make_res(5) as r:` the exported core program (`drop 0`) and OC-MIR
  (`mDrop 0`) release the resource at the end of the block, but the emitted C
  never did (`__auto_type r = make_res(5LL);`, no release). The compiler now
  lowers that `with` (a class with no `__enter__`/`__exit__`) as a scoped owned
  local, and `13_with_defer` is an accepted program of the gate.

Why this is not a refinement proof, and not even an operation-level
refinement test: the C backend (`src/codegen/c.tr`) is not generated from the
exported OC-MIR. It is HIR-driven (sema's `SAutoDrop` releases) with its own
parameter convention, and consults Perceus only for early-exit tracking. In
`01_alloc_move_drop` the core program and the OC-MIR say `take_node`
consumes `n` and releases it; the C callee releases nothing and the caller
releases `b` after the call. In `04_branch_dropflag` the model has a drop flag
and a callee release on one path; the C releases unconditionally in
`run_branch` after the call. Both plans are safe, but checking the C against
the OC-MIR operation by operation would reject correct C. The checker
therefore checks the object-level consequences listed above.

What it does not cover: only the executed paths of these fixed runs; only
class objects (`_tr_obj_*`; strings, collections and `Result`/`Option`
payload boxes are not traced); a use-after-free through a plain field read
(no refcount operation; ASan/UBSan gates cover that), and *when* within its
allowed window an object is released; observable behaviour beyond stdout
equality between the two builds. The model's `print`s are not compared with
the C's. They disagreed on one accepted program, `12_try_except_finally`,
which printed `7 1 7 99 0`: the C skipped the `finally` body on the early
`return`, while the exported core program runs it (`print` of 99) before `ret`
(and `docs/lang/12_error_handling.md` says `finally` always runs). That
codegen bug, outside what an ownership check sees, is fixed: the program now
prints `7 99 1 7 99 0`. The recorder (macro layer, `-finstrument-functions`, `dladdr`), gcc
(A2), the runtime (A3) and the default `-O2` build, which is not the traced
binary, are trusted.

## How much of G-50 this closes

G-50 says: "INV-1..INV-3 and THM-ELISION are tested … and proven only for a small
mechanized core". G-50 is narrowed a long way but **not** closed. What is machine-checked
(Lean 4.15.0, no `sorry`/`admit`/custom axioms, `sh proof/check.sh`):

- **Core calculus** (`Core`/`Safety`/`Leak`/`Cycle`/`Elision`/`Exit`): INV-1 (no memory
  error), the rc invariant, INV-2 (store-free) and INV-2′ (only field cycles leak),
  THM-ELISION, for calls with `bor`/`cpy`/`mov` parameters, returned owned values, drop
  flags, shared borrows, single-level exclusive `mut ref`, owned `List`/`Dict`/`Set`
  cells, and the exits `return`/`break`/`continue`/`raise`/`?`.
- **Separate developments** (own calculi, not yet merged into `Core`): closures
  (`Closures.lean`), `try`/`except`/`finally`/`with` as verified lowerings
  (`TryFinally.lean`), multi-level `mut ref` reborrowing and region outlives
  (`MutRef.lean`), threads, `Mutex`, `Chan`, scoped task groups and THM-4 data-race
  freedom (`Threads.lean`).
- **Front-end link (A1, partial):** `tauraroc --emit-proof` exports live programs in the
  core subset and their OC-MIR/Perceus CFGs, checked in the kernel by `Tauraro.Validate`
  and `Tauraro.MirValidate` (`scripts/check_translation_validation.sh`, gated in CI).

Still open: that the emitted C (and gcc/clang) implements the validated OC-MIR (see the
C-level check, if present, in the gap list above for what is and is not covered);
constructs outside the subset (methods, generics, multi-field structs and enum/tuple
payloads, `__del__`, `Weak`, atomic refcounts in `Core`, `unsafe`, `defer`); the
compiler's `consumes`/`returns_owned` inference and computed release lists; the static
`[S-2]` check; termination, deadlock and OOM (partial correctness only).

Suggested next steps, in order of value:

1. **C-level validation**: check that the C emitted for the validated subset performs
   the same retain/release sequence as the exported OC-MIR.
2. Merge the separate developments (closures, `try`/`finally`, threads) into `Core` so one
   theorem covers programs that mix them.
3. Multiple fields, enum/tuple payloads with recursive drop glue, `Weak`, and `__del__`.
4. Model the compiler's ownership *inference* (not only check its output), and the
   static `[S-2]` check.
