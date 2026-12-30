/-
  Sanity checks (non-vacuity): the error state is reachable by ill-typed
  programs and the judgment rejects them; a well-typed program with calls
  (borrowed and consumed parameters), early returns from inside a branch and
  from inside a loop, and a drop flag runs as expected, with and without
  elision; a loop left by `continue` and `break` releasing its scope-local
  temporary; a `break` that leaks is rejected; an error raised from inside a
  loop in a callee and propagated with `?` through a second function. Runs
  are checked by evaluation in the kernel (`rfl`).
-/
import Tauraro.Elision
import Tauraro.Leak
import Tauraro.Validate

namespace Tauraro

open Stmt

/-- Discharge a pointwise goal about concrete contexts over variables `0..5`
    (and every larger variable). -/
macro "ctxcases" : tactic => `(tactic| (intro y; match y with
  | 0 => simp [upd, Ctx.empty]
  | 1 => simp [upd, Ctx.empty]
  | 2 => simp [upd, Ctx.empty]
  | 3 => simp [upd, Ctx.empty]
  | 4 => simp [upd, Ctx.empty]
  | 5 => simp [upd, Ctx.empty]
  | _ + 6 => simp [upd, Ctx.empty]))

/-- No functions. -/
def noFns : FnTab := fun _ => none

theorem noFns_ok (N : Nat) : FnsOK noFns N := by intro f fd h; cases h

/-! ## Ill-typed programs reach `err` and are rejected -/

/-- Use after free through a borrow that outlives its lender. -/
def uafProg : List Stmt := [alloc 0 1, borrow 1 0, drop 0, print 1]

example : stepN noFns 6 4 (Conf.init uafProg) = Conf.err := rfl

/-- The ownership judgment rejects it ([B-1]: lender dropped while lent). -/
example (F : FnTab) (N : Nat) (Γf : Ctx) : ¬ WT F N Ctx.empty uafProg Γf := by
  intro h
  cases h with
  | alloc _ _ h =>
    cases h with
    | borrow _ _ _ _ h =>
      cases h with
      | drop _ hnb _ => exact (hnb 1).1 (by simp [upd])

/-- Retain on a freed cell through a dangling borrow ("retain/release on a
    freed address" = the double-free class of 12_formal_core.md §1). -/
def dfProg : List Stmt := [alloc 0 1, borrow 1 0, drop 0, dup 2 1]

example : stepN noFns 6 4 (Conf.init dfProg) = Conf.err := rfl

example (F : FnTab) (N : Nat) (Γf : Ctx) : ¬ WT F N Ctx.empty dfProg Γf := by
  intro h
  cases h with
  | alloc _ _ h =>
    cases h with
    | borrow _ _ _ _ h =>
      cases h with
      | drop _ hnb _ => exact (hnb 1).1 (by simp [upd])

/-- The ARC fallback of the rejected program is safe: the borrow becomes a
    retain, so the cell survives the lender's drop. -/
example : (stepN noFns 6 4 (Conf.init (arcL uafProg))).obs = .trace [1] true := rfl

/-- A callee that drops its consumed parameter, then reads its borrowed one. -/
def takeFn : FnDef := ⟨[(0, .bor), (1, .mov)], [drop 1, print 0, alloc 2 0, ret 2]⟩

def aliasF : FnTab := fun f => if f = 1 then some takeFn else none

/-- The same local passed as the borrowed AND the consumed argument: the callee
    frees the cell through the consumed one and then reads a dangling borrow. -/
def aliasProg : List Stmt := [alloc 0 7, call 3 1 [0, 0], drop 3]

example : stepN aliasF 6 4 (Conf.init aliasProg) = Conf.err := rfl

/-- The callee itself is fine; the call is rejected (a borrowed argument may
    not be consumed by a later argument, `ArgsOK`). -/
example (N : Nat) (Γf : Ctx) : ¬ WT aliasF N Ctx.empty aliasProg Γf := by
  intro h
  cases h with
  | alloc _ _ h =>
    cases h with
    | call fd hf _ hargs _ _ _ =>
      simp [aliasF] at hf
      subst hf
      simp [takeFn, ArgsOK, movArgs] at hargs

/-- Drop-flag misuse: `x` is moved on one branch only, then dropped
    unconditionally. On the branch that moved it, the drop hits a dead slot. -/
def flagBad : List Stmt := [alloc 0 1, alloc 1 1, ite 1 [mov 2 0, drop 2] [], drop 0, drop 1]

example : stepN noFns 6 7 (Conf.init flagBad) = Conf.err := rfl

/-- After the join `x` is only maybe-live (`may`), so `drop` (which needs a
    definite owner) is rejected; `dropf` would be accepted. -/
example (F : FnTab) (N : Nat) (Γf : Ctx) : ¬ WT F N Ctx.empty flagBad Γf := by
  intro h
  cases h with
  | alloc _ _ h =>
    cases h with
    | alloc _ _ h =>
      cases h with
      | ite _ h1 h2 hs1 hs2 _ hk =>
        cases h1 with
        | mov _ _ _ _ h1 =>
          cases h1 with
          | drop _ _ h1 =>
            cases h1
            cases h2
            cases hk with
            | drop hown _ _ =>
              have e1 := hs1 0
              rw [hown] at e1
              simp [upd] at e1

/-! ## A well-typed program with calls, early returns and a drop flag -/

/-- `pick(p: borrowed, q: consumed)`: reads `p`, allocates a local temporary,
    then returns `q` early from inside a branch (if `q ≠ 0`) or from inside a
    loop. Each early return releases the live temporary `2` exactly once (the
    cleanup chain); the borrowed `p` is not released. -/
def pickFn : FnDef :=
  ⟨[(0, .bor), (1, .mov)],
   [ print 0, alloc 2 5,
     ite 1 [ret 1] [write 1 9],
     loop 1 [ret 1],
     drop 2, ret 1 ]⟩

def exF : FnTab := fun f => if f = 0 then some pickFn else none

/-- `main`: two calls (consuming `1`, borrowing `0`), then a local moved on one
    branch only and released by a drop flag. -/
def exProg : List Stmt :=
  [ alloc 0 7, alloc 1 1, call 3 0 [0, 1], print 3,
    alloc 1 0, call 2 0 [0, 1], print 2,
    alloc 4 0, ite 4 [mov 5 3, drop 5] [], dropf 3,
    drop 2, drop 4, drop 0 ]

theorem pickFn_ok : FnOK exF 6 pickFn := by
  refine ⟨by decide, by decide, ?_⟩
  simp only [pickFn, paramCtx, paramCtxAux, modeTy]
  refine .print (by simp [Usable, NoMutBor, upd, Ctx.empty]; try ctxcases) ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .ite (Γj := upd (upd (upd Ctx.empty 0 (some .par)) 1 (some .own)) 2 (some .own))
    (by simp [Usable, NoMutBor, upd]; try ctxcases) (.ret (by simp [upd]) (by ctxcases) rfl)
    (.write (by simp [upd]) (by ctxcases) .nil) (Sub.refl _) (Sub.refl _)
    (by intro y hy; revert hy; revert y; ctxcases) ?_
  refine .loop (Γi := upd (upd (upd Ctx.empty 0 (some .par)) 1 (some .own)) 2 (some .own))
    (Sub.refl _) (by intro y hy; revert hy; revert y; ctxcases) (by simp [Usable, NoMutBor, upd]; try ctxcases)
    (.ret (by simp [upd]) (by ctxcases) rfl) (Sub.refl _) ?_
  refine .drop (by simp [upd]) (by ctxcases) ?_
  exact .ret (by simp [upd]) (by ctxcases) rfl

theorem exF_ok : FnsOK exF 6 := by
  intro f fd h
  simp only [exF] at h
  split at h
  · cases h; exact pickFn_ok
  · cases h

theorem exProg_wt : WT exF 6 Ctx.empty exProg Ctx.empty := by
  unfold exProg
  refine .alloc (by decide) rfl ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .call pickFn (by simp [exF]) rfl
    (by simp [pickFn, ArgsOK, movArgs, Usable, NoMutBor, NoBor, upd, Ctx.empty]; repeat (first | constructor | ctxcases)) (by decide)
    (by simp [pickFn, afterArgs, upd, Ctx.empty]) ?_
  simp only [pickFn, List.zip, List.zipWith, afterArgs, if_neg (show Mode.bor ≠ Mode.mov by decide),
    if_pos rfl]
  refine .print (by simp [Usable, NoMutBor, upd]; try ctxcases) ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .call pickFn (by simp [exF]) rfl
    (by simp [pickFn, ArgsOK, movArgs, Usable, NoMutBor, NoBor, upd, Ctx.empty]; repeat (first | constructor | ctxcases)) (by decide)
    (by simp [pickFn, afterArgs, upd, Ctx.empty]) ?_
  simp only [pickFn, List.zip, List.zipWith, afterArgs, if_neg (show Mode.bor ≠ Mode.mov by decide),
    if_pos rfl]
  refine .print (by simp [Usable, NoMutBor, upd]; try ctxcases) ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .ite
    (Γj := upd (upd (upd (upd Ctx.empty 0 (some .own)) 2 (some .own)) 3 (some .may)) 4 (some .own))
    (by simp [Usable, NoMutBor, upd]; try ctxcases)
    (.mov (by decide) (by simp [upd, Ctx.empty]) (by simp [upd]) (by ctxcases)
      (.drop (by simp [upd]) (by ctxcases) .nil))
    .nil (by ctxcases) (by ctxcases)
    (by
      intro y hy; revert hy; revert y
      intro y; match y with
      | 3 => intro _; exact ⟨by decide, by ctxcases⟩
      | 0 | 1 | 2 | 4 | 5 => simp [upd, Ctx.empty]
      | _ + 6 => simp [upd, Ctx.empty]) ?_
  refine .dropf (by simp [upd]) (by ctxcases) ?_
  refine .drop (by simp [upd]) (by ctxcases) ?_
  refine .drop (by simp [upd]) (by ctxcases) ?_
  refine .drop (by simp [upd]) (by ctxcases) ?_
  have fin : ∀ Γ : Ctx, Γ = Ctx.empty → WT exF 6 Γ [] Ctx.empty := fun Γ e => e ▸ .nil
  apply fin
  funext y; revert y; ctxcases

/-- Observable result: prints 7, 1, 7, 9 (the trace is reversed) and finishes. -/
example : (stepN exF 6 120 (Conf.init exProg)).obs = .trace [9, 7, 1, 7] true := rfl

/-- The heap is empty at the end (every cell, including the callee temporaries
    released by the early-return cleanup chains, was freed exactly once). -/
example : (match stepN exF 6 120 (Conf.init exProg) with
    | .run s _ => (List.range 12).map s.H
    | _ => []) = List.replicate 12 none := rfl

/-- The pure-ARC version (borrows retained, the borrowed parameter passed as a
    retained by-value parameter and released at `ret`) behaves identically. -/
example : (stepN (arcF exF) 6 120 (Conf.init (arcL exProg))).obs = .trace [9, 7, 1, 7] true := rfl

/-- Instance of `elision_sound`. -/
example : (stepN exF 6 120 (Conf.init exProg)).obs =
    (stepN (arcF exF) 6 120 (Conf.init (arcL exProg))).obs :=
  (elision_sound exF_ok exProg_wt 120).1

example (n : Nat) : stepN exF 6 n (Conf.init exProg) ≠ Conf.err :=
  no_memory_error exF_ok exProg_wt n


/-! ## Non-local exits: `break` / `continue`, `raise` / `?` -/

/-- A loop whose body allocates a scope-local temporary `2`: the first
    iteration `continue`s (releasing `2`), the second prints `2` and `break`s
    (releasing `2`). Locals `0` and `1` outlive the loop. -/
def bcProg : List Stmt :=
  [ alloc 0 1, alloc 1 2,
    loop 0 [ alloc 2 5,
             ite 1 [write 1 0, cont [2]] [],
             print 2,
             brk [2] ],
    drop 1, drop 0 ]

theorem bcProg_wt : WT noFns 6 Ctx.empty bcProg Ctx.empty := by
  unfold bcProg
  refine .alloc (by decide) rfl ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .loop (Γi := upd (upd Ctx.empty 0 (some .own)) 1 (some .own))
    (Γb := upd (upd Ctx.empty 0 (some .own)) 1 (some .own))
    (Sub.refl _) (by intro y hy; revert hy; revert y; ctxcases) (by simp [Usable, NoMutBor, upd]; try ctxcases)
    ?_ (Sub.refl _) ?_
  · refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
    refine .ite (Γj := upd (upd (upd Ctx.empty 0 (some .own)) 1 (some .own)) 2 (some .own))
      (by simp [Usable, NoMutBor, upd]; try ctxcases)
      (.write (by simp [upd]) (by ctxcases)
        (.cont (by intro y l; revert y; ctxcases) (by simp [upd])
          (by intro y; left; revert y; simp only [clr]; ctxcases) rfl))
      .nil (Sub.refl _) (Sub.refl _) (by intro y hy; revert hy; revert y; ctxcases) ?_
    refine .print (by simp [Usable, NoMutBor, upd]; try ctxcases) ?_
    exact .brk (by intro y l; revert y; ctxcases) (by simp [upd])
      (by intro y; left; revert y; simp only [clr]; ctxcases) rfl
  · refine .drop (by simp [upd]) (by ctxcases) ?_
    refine .drop (by simp [upd]) (by ctxcases) ?_
    have fin : ∀ Γ : Ctx, Γ = Ctx.empty → WT noFns 6 Γ [] Ctx.empty := fun Γ e => e ▸ .nil
    apply fin
    funext y; revert y; ctxcases

/-- Prints 5 once and finishes. -/
example : (stepN noFns 6 60 (Conf.init bcProg)).obs = .trace [5] true := rfl

/-- Every cell (both temporaries released by the exits, and the two outer
    locals) is freed. -/
example : (match stepN noFns 6 60 (Conf.init bcProg) with
    | .run s _ => (List.range 5).map s.H
    | _ => []) = List.replicate 5 none := rfl

example : (stepN noFns 6 60 (Conf.init (arcL bcProg))).obs = .trace [5] true := rfl

/-- A `break` that forgets to release the loop body's local `1`: it runs to
    completion but leaks the cell. -/
def leakBrk : List Stmt := [alloc 0 1, loop 0 [alloc 1 5, brk []], drop 0]

example : (match stepN noFns 6 20 (Conf.init leakBrk) with
    | .run s k => (k.isEmpty, (s.H 1).isSome)
    | _ => (false, false)) = (true, true) := rfl

/-- It is rejected: with an empty final context the loop invariant has `1`
    dead, and `break []` would leave `1` owned. (`brk [1]` is accepted.) -/
example (F : FnTab) (N : Nat) : ¬ WT F N Ctx.empty leakBrk Ctx.empty := by
  intro h
  cases h with
  | alloc _ _ h =>
    cases h with
    | loop _ _ _ hb _ hk =>
      cases hk with
      | drop _ _ hk =>
        have e1 := congrFun hk.nil_inv 1
        cases hb with
        | alloc _ _ hb =>
          cases hb with
          | brk _ _ hsub _ =>
            have h1 := hsub 1
            simp only [clr, upd_same] at h1
            simp only [upd, Ctx.empty] at e1
            simp at e1
            rw [← e1] at h1
            simp at h1

/-- `fail(p: borrowed, q: consumed)`: a function temporary `2`, then a loop
    whose body allocates `3` and raises `q` (`raise 4 1` builds the error cell
    `4` holding `q`). The raise leaves from inside the loop: `2` and `3` are
    released by the cleanup chain, `q` is moved into the error. -/
def failFn : FnDef :=
  ⟨[(0, .bor), (1, .mov)],
   [ alloc 2 3,
     loop 1 [alloc 3 4, raise 4 1],
     drop 2, alloc 5 0, ret 5 ]⟩

/-- `mid(p: borrowed)`: calls `fail` and propagates its error with `?`. -/
def midFn : FnDef := ⟨[(0, .bor)], [alloc 1 1, call 2 0 [0, 1], qm 2, ret 2]⟩

def rxF : FnTab := fun f => if f = 0 then some failFn else if f = 1 then some midFn else none

/-- `main`: receives the propagated error, reads its payload, releases all. -/
def rxProg : List Stmt := [alloc 0 7, call 1 1 [0], load 2 1, print 2, drop 2, drop 1, drop 0]

theorem failFn_ok : FnOK rxF 6 failFn := by
  refine ⟨by decide, by decide, ?_⟩
  simp only [failFn, paramCtx, paramCtxAux, modeTy]
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .loop (Γi := upd (upd (upd Ctx.empty 0 (some .par)) 1 (some .own)) 2 (some .own))
    (Γb := upd (upd (upd Ctx.empty 0 (some .par)) 1 (some .own)) 2 (some .own))
    (Sub.refl _) (by intro y hy; revert hy; revert y; ctxcases) (by simp [Usable, NoMutBor, upd]; try ctxcases)
    ?_ (Sub.refl _) ?_
  · refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
    exact .raise (by decide) (by simp [upd, Ctx.empty]) (by simp [upd])
      (by intro y l; revert y; ctxcases) rfl
  · refine .drop (by simp [upd]) (by ctxcases) ?_
    refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
    exact .ret (by simp [upd]) (by ctxcases) rfl

theorem midFn_ok : FnOK rxF 6 midFn := by
  refine ⟨by decide, by decide, ?_⟩
  simp only [midFn, paramCtx, paramCtxAux, modeTy]
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .call failFn (by simp [rxF]) rfl
    (by simp [failFn, ArgsOK, movArgs, Usable, NoMutBor, NoBor, upd, Ctx.empty]; repeat (first | constructor | ctxcases)) (by decide)
    (by simp [failFn, afterArgs, upd, Ctx.empty]) ?_
  simp only [failFn, List.zip, List.zipWith, afterArgs, if_neg (show Mode.bor ≠ Mode.mov by decide),
    if_pos rfl]
  refine .qm (by simp [upd]) (by intro y l; revert y; ctxcases) ?_
  exact .ret (by simp [upd]) (by ctxcases) rfl

theorem rxF_ok : FnsOK rxF 6 := by
  intro f fd h
  simp only [rxF] at h
  split at h
  · cases h; exact failFn_ok
  · split at h
    · cases h; exact midFn_ok
    · cases h

theorem rxProg_wt : WT rxF 6 Ctx.empty rxProg Ctx.empty := by
  unfold rxProg
  refine .alloc (by decide) rfl ?_
  refine .call midFn (by simp [rxF]) rfl
    (by simp [midFn, ArgsOK, movArgs, Usable, NoMutBor, NoBor, upd, Ctx.empty]; repeat (first | constructor | ctxcases)) (by decide)
    (by simp [midFn, afterArgs, upd, Ctx.empty]) ?_
  simp only [midFn, List.zip, List.zipWith, afterArgs, if_neg (show Mode.bor ≠ Mode.mov by decide)]
  refine .load (by decide) (by simp [upd, Ctx.empty]) (by simp [Usable, NoMutBor, upd]; try ctxcases) ?_
  refine .print (by simp [Usable, NoMutBor, upd]; try ctxcases) ?_
  refine .drop (by simp [upd]) (by ctxcases) ?_
  refine .drop (by simp [upd]) (by ctxcases) ?_
  refine .drop (by simp [upd]) (by ctxcases) ?_
  have fin : ∀ Γ : Ctx, Γ = Ctx.empty → WT rxF 6 Γ [] Ctx.empty := fun Γ e => e ▸ .nil
  apply fin
  funext y; revert y; ctxcases

/-- Prints the payload `1` of the propagated error and finishes. -/
example : (stepN rxF 6 100 (Conf.init rxProg)).obs = .trace [1] true := rfl

/-- All five cells (main's local, `q`, both callee temporaries, the error
    cell) are freed: the temporaries by the raise's cleanup chain, the error
    cell and its payload by `main`. -/
example : (match stepN rxF 6 100 (Conf.init rxProg) with
    | .run s _ => (List.range 6).map s.H
    | _ => []) = List.replicate 6 none := rfl

example : (stepN (arcF rxF) 6 100 (Conf.init (arcL rxProg))).obs = .trace [1] true := rfl

example (n : Nat) : stepN rxF 6 n (Conf.init rxProg) ≠ Conf.err :=
  no_memory_error rxF_ok rxProg_wt n

example (n : Nat) : stepN noFns 6 n (Conf.init bcProg) ≠ Conf.err :=
  no_memory_error (noFns_ok 6) bcProg_wt n



/-! ## Translation-validation checks (12_formal_core.md §8 A1) -/

/-- Finite function lists corresponding to `exF` and `rxF`. -/
def exFnList : FnList := [(0, pickFn)]
def rxFnList : FnList := [(0, failFn), (1, midFn)]

macro "valnorm" : tactic => `(tactic| (
  simp only [checkProgEmpty, checkProg, checkFns, checkFnOK, checkWTL, listFuel, checkWTLF,
    findLoopInv, exFnList, rxFnList, exProg, pickFn, bcProg, rxProg, failFn, midFn,
    uafProg, dfProg, aliasProg, takeFn, flagBad, leakBrk,
    FnList.toTab, dEmpty, dParamCtx, dParamCtxAux, modeTy, dGet, dSet, dClr, dAfterArgs,
    dArgsOK, noBorB, noLocalBorB, usableB, subB, subTyB, mayOKB, joinCtx, joinTy,
    checkDropfTy, checkAllNotPar, noLend, Stmt.isLend, movArgs,
    List.range, List.range.loop, List.all, List.zip, List.zipWith, List.replicate,
    List.map, List.contains, List.getD, List.set, List.isEmpty]
  try rfl
  try decide))

theorem exProg_validated : checkProgEmpty exFnList 6 exProg = true := by valnorm
theorem bcProg_validated : checkProgEmpty [] 6 bcProg = true := by valnorm
theorem rxProg_validated : checkProgEmpty rxFnList 6 rxProg = true := by valnorm

-- Ill-typed programs are rejected by the executable validator.
example : checkProg [] 6 uafProg = none := by valnorm
example : checkProg [] 6 dfProg = none := by valnorm
example : checkProg [(1, takeFn)] 6 aliasProg = none := by valnorm
example : checkProg [] 6 flagBad = none := by valnorm
example : checkProgEmpty [] 6 leakBrk = false := by valnorm

-- Safety follows immediately from validator acceptance, without manual typing proofs.
example (n : Nat) : stepN exFnList.toTab 6 n (Conf.init exProg) ≠ Conf.err :=
  no_memory_error (checkProgEmpty_sound exProg_validated).1 (checkProgEmpty_sound exProg_validated).2 n

example (n : Nat) : stepN rxFnList.toTab 6 n (Conf.init rxProg) ≠ Conf.err :=
  no_memory_error (checkProgEmpty_sound rxProg_validated).1 (checkProgEmpty_sound rxProg_validated).2 n


/-! ## Collections: list cell with owned elements, append/get/set/pop, borrow elision, and drop glue -/

/-- Allocates a list `0`, appends two owned cells (`10` and `20`), reads element `0`
    through a **shared borrow** `4` of the list (exercising THM-ELISION on collections),
    overwrites element `0` with `30` (releasing `10`), pops the last element `20`
    (transferring ownership out), drops the list (drop glue releases `30`), and frees
    every remaining cell. -/
def listProg : List Stmt :=
  [ .lnew 0,
    .alloc 1 10, .lpush 0 1,
    .alloc 1 20, .lpush 0 1,
    .alloc 2 0,                         -- index 0
    .borrow 4 0, .lget 3 4 2, .endb 4,  -- read x[0] through a shared borrow of x
    .print 3, .drop 3,                  -- prints 10
    .alloc 1 30, .lset 0 2 1,           -- x[0] := 30 (releases old element 10)
    .lget 3 0 2, .print 3, .drop 3,     -- prints 30
    .lpop 3 0, .print 3, .drop 3,       -- pops 20, prints 20
    .drop 2, .drop 0 ]                  -- drop list 0 -> drop glue releases element 30

/-- `listProg` prints 10, 30, 20 (reversed in `out`) and terminates cleanly. -/
example : (stepN (fun _ => none) 6 60 (Conf.init listProg)).obs = .trace [20, 30, 10] true := rfl

/-- `listProg` leaves the heap completely empty (every list element freed by `lset`/`lpop`/drop glue). -/
example : (match stepN (fun _ => none) 6 60 (Conf.init listProg) with
    | .run s _ => (List.range 8).map s.H
    | _ => []) = List.replicate 8 none := rfl


theorem listProg_validated : checkProgEmpty [] 6 listProg = true := by unfold listProg; valnorm

theorem listProg_no_memory_error (n : Nat) :
    stepN (FnList.toTab []) 6 n (Conf.init listProg) ≠ Conf.err :=
  no_memory_error (checkProgEmpty_sound listProg_validated).1 (checkProgEmpty_sound listProg_validated).2 n

theorem listProg_elision_sound (n : Nat) :
    (stepN (FnList.toTab []) 6 n (Conf.init listProg)).obs =
      (stepN (arcF (FnList.toTab [])) 6 n (Conf.init (arcL listProg))).obs ∧
    stepN (arcF (FnList.toTab [])) 6 n (Conf.init (arcL listProg)) ≠ Conf.err :=
  elision_sound (checkProgEmpty_sound listProg_validated).1 (checkProgEmpty_sound listProg_validated).2 n

/-- Negative test: mutating a list (`lpush`) while a borrow `4` of the list is live is rejected. -/
def listBorMutBad : List Stmt :=
  [.lnew 0, .borrow 4 0, .alloc 1 10, .lpush 0 1, .endb 4, .drop 0]

example : checkProg [] 6 listBorMutBad = none := by unfold listBorMutBad; valnorm


/-! ## Dict & Set collections (dnew / dset / dget / ddel / snew / sadd / sdel / shas + borrows) -/

/-- Dict example: allocate empty dict `d`, insert owned `(k1, v1)`, overwrite same key
    with `(k2, v2)` (triggering replacement drop glue on `k1` and `v1`), borrow `d` and
    a lookup key `kl` for `dget` (exercises THM-ELISION), pop with `ddel` (moves value
    out, drops key), and drop `d` (drop glue on any remaining entries). -/
def dictProg : List Stmt := [
  .dnew 0,            -- d := {}
  .alloc 1 7,         -- k1 := 7
  .alloc 2 100,       -- v1 := 100
  .dset 0 1 2,        -- d[k1] := v1  (k1, v1 moved)
  .alloc 1 7,         -- k2 := 7
  .alloc 2 200,       -- v2 := 200
  .dset 0 1 2,        -- d[k2] := v2  (replaces & drops old k1, v1)
  .alloc 1 7,         -- kl := 7
  .borrow 3 0,        -- bd := &d
  .borrow 4 1,        -- bk := &kl
  .dget 5 3 4,        -- got := bd[bk] (retain)
  .print 5,
  .endb 4,
  .endb 3,
  .drop 5,
  .ddel 5 0 1,        -- popped := d.pop(kl) (value moved, key dropped)
  .print 5,
  .drop 5,
  .drop 1,
  .drop 0
]

-- Observable output: [200, 200] (reversed), and all allocated cells freed at completion
example : (stepN (fun _ => none) 6 80 (Conf.init dictProg)).obs = .trace [200, 200] true := rfl
example : (match stepN (fun _ => none) 6 80 (Conf.init dictProg) with
    | .run s _ => (List.range 8).map s.H
    | _ => []) = List.replicate 8 none := rfl

theorem dictProg_validated : checkProgEmpty [] 6 dictProg = true := by unfold dictProg; valnorm

theorem dictProg_no_memory_error (n : Nat) :
    stepN (FnList.toTab []) 6 n (Conf.init dictProg) ≠ Conf.err :=
  no_memory_error (checkProgEmpty_sound dictProg_validated).1 (checkProgEmpty_sound dictProg_validated).2 n

theorem dictProg_elision_sound (n : Nat) :
    (stepN (FnList.toTab []) 6 n (Conf.init dictProg)).obs =
      (stepN (arcF (FnList.toTab [])) 6 n (Conf.init (arcL dictProg))).obs ∧
    stepN (arcF (FnList.toTab [])) 6 n (Conf.init (arcL dictProg)) ≠ Conf.err :=
  elision_sound (checkProgEmpty_sound dictProg_validated).1 (checkProgEmpty_sound dictProg_validated).2 n

/-- Negative test: mutating a dict (`dset`) while a borrow `3` of the dict is live is rejected. -/
def dictBorMutBad : List Stmt :=
  [.dnew 0, .borrow 3 0, .alloc 1 7, .alloc 2 100, .dset 0 1 2, .endb 3, .drop 0]

example : checkProg [] 6 dictBorMutBad = none := by unfold dictBorMutBad; valnorm

/-- Set example: allocate empty set `s`, add `10`, add duplicate `10` (immediately
    dropped by `sadd`), borrow `s` and key `k` for `shas` (exercises THM-ELISION),
    discard `10` with `sdel`, and drop `s`. -/
def setProg : List Stmt := [
  .snew 0,            -- s := set()
  .alloc 1 10,        -- a := 10
  .sadd 0 1,          -- s.add(a)
  .alloc 1 10,        -- dup_a := 10
  .sadd 0 1,          -- s.add(dup_a) (duplicate dropped!)
  .alloc 1 10,        -- k := 10
  .borrow 2 0,        -- bs := &s
  .borrow 3 1,        -- bk := &k
  .shas 4 2 3,        -- hit := (bk in bs)
  .print 4,
  .endb 3,
  .endb 2,
  .drop 4,
  .sdel 0 1,          -- s.discard(k)
  .drop 1,
  .drop 0
]

-- Observable output: [1] (10 is present), and all allocated cells freed at completion
example : (stepN (fun _ => none) 5 60 (Conf.init setProg)).obs = .trace [1] true := rfl
example : (match stepN (fun _ => none) 5 60 (Conf.init setProg) with
    | .run s _ => (List.range 6).map s.H
    | _ => []) = List.replicate 6 none := rfl

theorem setProg_validated : checkProgEmpty [] 5 setProg = true := by unfold setProg; valnorm

theorem setProg_no_memory_error (n : Nat) :
    stepN (FnList.toTab []) 5 n (Conf.init setProg) ≠ Conf.err :=
  no_memory_error (checkProgEmpty_sound setProg_validated).1 (checkProgEmpty_sound setProg_validated).2 n

theorem setProg_elision_sound (n : Nat) :
    (stepN (FnList.toTab []) 5 n (Conf.init setProg)).obs =
      (stepN (arcF (FnList.toTab [])) 5 n (Conf.init (arcL setProg))).obs ∧
    stepN (arcF (FnList.toTab [])) 5 n (Conf.init (arcL setProg)) ≠ Conf.err :=
  elision_sound (checkProgEmpty_sound setProg_validated).1 (checkProgEmpty_sound setProg_validated).2 n

/-- Negative test: mutating a set (`sadd`) while a borrow `2` of the set is live is rejected. -/
def setBorMutBad : List Stmt :=
  [.snew 0, .borrow 2 0, .alloc 1 10, .sadd 0 1, .endb 2, .drop 0]

example : checkProg [] 5 setBorMutBad = none := by unfold setBorMutBad; valnorm


/-! ## Core-calculus exclusive `mut ref` borrows (`mborrow` / `mwrite` / `endmb`) -/

/-- Exclusive `mut ref` example inside the core calculus: allocate `x := 10`,
    take `m := &mut x`, mutate `*m := 42`, read `*m`, end `m`, then read `x`
    and drop `x`. Proves INV-1, refcount invariance, Aliasing XOR Mutability
    (`core_mut_exclusive`), and THM-ELISION (`mborProg_elision_sound`). -/
def mborProg : List Stmt := [
  .alloc 0 10,        -- x := 10
  .mborrow 1 0,       -- m := &mut x  (x suspended!)
  .mwrite 1 42,       -- *m := 42
  .print 1,           -- prints 42
  .endmb 1,           -- end m        (x restored!)
  .print 0,           -- prints 42
  .drop 0
]

example : (stepN noFns 3 20 (Conf.init mborProg)).obs = .trace [42, 42] true := rfl
example : (match stepN noFns 3 20 (Conf.init mborProg) with
    | .run s _ => (List.range 2).map s.H
    | _ => []) = List.replicate 2 none := rfl

theorem mborProg_validated : checkProgEmpty [] 3 mborProg = true := by unfold mborProg; valnorm

theorem mborProg_no_memory_error (n : Nat) :
    stepN (FnList.toTab []) 3 n (Conf.init mborProg) ≠ Conf.err :=
  no_memory_error (checkProgEmpty_sound mborProg_validated).1 (checkProgEmpty_sound mborProg_validated).2 n

theorem mborProg_elision_sound (n : Nat) :
    (stepN (FnList.toTab []) 3 n (Conf.init mborProg)).obs =
      (stepN (arcF (FnList.toTab [])) 3 n (Conf.init (arcL mborProg))).obs ∧
    stepN (arcF (FnList.toTab [])) 3 n (Conf.init (arcL mborProg)) ≠ Conf.err :=
  elision_sound (checkProgEmpty_sound mborProg_validated).1 (checkProgEmpty_sound mborProg_validated).2 n

/-- Negative test: double `&mut` of the same lender is rejected (Aliasing XOR Mutability). -/
def mborDoubleBad : List Stmt := [.alloc 0 1, .mborrow 1 0, .mborrow 2 0, .endmb 2, .endmb 1, .drop 0]
example : checkProg [] 3 mborDoubleBad = none := by unfold mborDoubleBad; valnorm

/-- Negative test: shared `&x` while `&mut x` is active is rejected. -/
def mborShrAliasBad : List Stmt := [.alloc 0 1, .mborrow 1 0, .borrow 2 0, .endb 2, .endmb 1, .drop 0]
example : checkProg [] 3 mborShrAliasBad = none := by unfold mborShrAliasBad; valnorm

/-- Negative test: reading lender `x` while `&mut x` is active is rejected. -/
def mborReadLenderBad : List Stmt := [.alloc 0 1, .mborrow 1 0, .print 0, .endmb 1, .drop 0]
example : checkProg [] 3 mborReadLenderBad = none := by unfold mborReadLenderBad; valnorm

/-- Negative test: dropping lender `x` while `&mut x` is active is rejected. -/
def mborDropLenderBad : List Stmt := [.alloc 0 1, .mborrow 1 0, .drop 0, .endmb 1]
example : checkProg [] 3 mborDropLenderBad = none := by unfold mborDropLenderBad; valnorm

end Tauraro

