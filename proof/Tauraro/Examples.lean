/-
  Sanity checks (non-vacuity): the error state is reachable by ill-typed
  programs and the judgment rejects them; a well-typed program with calls
  (borrowed and consumed parameters), early returns from inside a branch and
  from inside a loop, and a drop flag runs as expected, with and without
  elision. Runs are checked by evaluation in the kernel (`rfl`).
-/
import Tauraro.Elision
import Tauraro.Leak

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
    | borrow _ _ _ h =>
      cases h with
      | drop _ hnb _ => exact hnb 1 (by simp [upd])

/-- Retain on a freed cell through a dangling borrow ("retain/release on a
    freed address" = the double-free class of 12_formal_core.md §1). -/
def dfProg : List Stmt := [alloc 0 1, borrow 1 0, drop 0, dup 2 1]

example : stepN noFns 6 4 (Conf.init dfProg) = Conf.err := rfl

example (F : FnTab) (N : Nat) (Γf : Ctx) : ¬ WT F N Ctx.empty dfProg Γf := by
  intro h
  cases h with
  | alloc _ _ h =>
    cases h with
    | borrow _ _ _ h =>
      cases h with
      | drop _ hnb _ => exact hnb 1 (by simp [upd])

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
  refine .print (by simp [Usable, upd, Ctx.empty]) ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .ite (Γj := upd (upd (upd Ctx.empty 0 (some .par)) 1 (some .own)) 2 (some .own))
    (by simp [Usable, upd]) (.ret (by simp [upd]) (by ctxcases) rfl)
    (.write (by simp [upd]) (by ctxcases) .nil) (Sub.refl _) (Sub.refl _)
    (by intro y hy; revert hy; revert y; ctxcases) ?_
  refine .loop (Γi := upd (upd (upd Ctx.empty 0 (some .par)) 1 (some .own)) 2 (some .own))
    (Sub.refl _) (by intro y hy; revert hy; revert y; ctxcases) (by simp [Usable, upd])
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
    (by simp [pickFn, ArgsOK, movArgs, Usable, upd]; ctxcases) (by decide)
    (by simp [pickFn, afterArgs, upd, Ctx.empty]) ?_
  simp only [pickFn, List.zip, List.zipWith, afterArgs, if_neg (show Mode.bor ≠ Mode.mov by decide),
    if_pos rfl]
  refine .print (by simp [Usable, upd]) ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .call pickFn (by simp [exF]) rfl
    (by simp [pickFn, ArgsOK, movArgs, Usable, upd]; ctxcases) (by decide)
    (by simp [pickFn, afterArgs, upd, Ctx.empty]) ?_
  simp only [pickFn, List.zip, List.zipWith, afterArgs, if_neg (show Mode.bor ≠ Mode.mov by decide),
    if_pos rfl]
  refine .print (by simp [Usable, upd]) ?_
  refine .alloc (by decide) (by simp [upd, Ctx.empty]) ?_
  refine .ite
    (Γj := upd (upd (upd (upd Ctx.empty 0 (some .own)) 2 (some .own)) 3 (some .may)) 4 (some .own))
    (by simp [Usable, upd])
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

end Tauraro
