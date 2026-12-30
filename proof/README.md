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
| `Tauraro/MutRef.lean` | standalone exclusive `mut ref` borrow and region/outlives calculus (`mut_no_memory_error`, `mut_rc_invariant`, `mut_exclusive`, `mut_region_outlives`) |
| `Tauraro/Closures.lean` | closures with refcounted environment cells, capture modes (`bor` zero-RC / `cpy` retain / `mov` transfer), `mkClo` / `callClo`, lender liveness, and drop glue (`clo_no_memory_error`, `clo_rc_invariant`, `clo_elision_sound`, plus positive and negative typing tests) |
| `Tauraro/Threads.lean` | multi-threaded ownership, `Send`/`Shareable` (`12 §5`), `Mutex`, `Chan`, `spawn`, and THM-4 data-race freedom (`no_data_race`, `stepN_no_data_race`) |
| `Audit.lean` | `#print axioms` for the main theorems |
| `check.sh` | one-shot check |

## What is modelled

A first-order, MIR-like statement language over a refcounted heap, with a
function table and a call stack (`Core.lean`):

* **Heap cells** `⟨rc, val, fld⟩`: a reference count, an integer payload, one **owning field** (`fld`), and a list of **owned elements** (`elems : List Addr`, modeling `List` collections with multi-element drop glue). The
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