/-
  Sanity checks: the error state is reachable by ill-typed programs, the
  judgment rejects them, and a well-typed program runs as expected (with
  and without elision). All checked by evaluation in the kernel (`rfl`).
-/
import Tauraro.Elision
import Tauraro.Leak

namespace Tauraro

open Stmt

/-- Discharge `NoBor Γ x` for a concrete context. -/
macro "nobor" : tactic => `(tactic| (intro y; by_cases y = 0 <;> by_cases y = 1 <;> by_cases y = 2 <;>
  by_cases y = 3 <;> by_cases y = 4 <;> simp_all [upd, Ctx.empty]))

/-- Use after free through a borrow that outlives its lender. -/
def uafProg : List Stmt := [alloc 0 1, borrow 1 0, drop 0, print 1]

example : stepN 4 (Conf.init uafProg) = Conf.err := rfl

/-- The ownership judgment rejects it ([B-1]: lender dropped while lent). -/
example (N : Nat) (Γf : Ctx) : ¬ WT N Ctx.empty uafProg Γf := by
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

example : stepN 4 (Conf.init dfProg) = Conf.err := rfl

example (N : Nat) (Γf : Ctx) : ¬ WT N Ctx.empty dfProg Γf := by
  intro h
  cases h with
  | alloc _ _ h =>
    cases h with
    | borrow _ _ _ h =>
      cases h with
      | drop _ hnb _ => exact hnb 1 (by simp [upd])

/-- The ARC fallback of the rejected program is safe: the borrow becomes a
    retain, so the cell survives the lender's drop. -/
example : (stepN 4 (Conf.init (arcL uafProg))).obs = .trace [1] true := rfl

/-- A well-typed program: borrow, branch, field store/load, drop. -/
def okProg : List Stmt :=
  [ alloc 0 7, borrow 1 0, print 1, alloc 2 0,
    ite 2 [print 0] [print 1],
    drop 2, endb 1,
    alloc 3 1, store 0 3, load 4 0, print 4, drop 4, drop 0 ]

theorem okProg_wt : WT 5 Ctx.empty okProg Ctx.empty := by
  unfold okProg
  refine .alloc (by decide) rfl ?_
  refine .borrow (by decide) rfl rfl ?_
  refine .print (by simp [upd]) ?_
  refine .alloc (by decide) rfl ?_
  refine .ite (Γ1 := upd (upd (upd Ctx.empty 0 (some .own)) 1 (some (.bor 0))) 2 (some .own))
    (by simp [upd]) (.print (by simp [upd]) .nil) (.print (by simp [upd]) .nil) ?_
  refine .drop rfl (by nobor) ?_
  refine .endb (l := 0) rfl ?_
  refine .alloc (by decide) rfl ?_
  refine .store rfl (by nobor) rfl
    (by nobor) ?_
  refine .load (by decide) rfl (by simp [upd]) ?_
  refine .print (by simp [upd]) ?_
  refine .drop rfl (by nobor) ?_
  refine .drop rfl (by nobor) ?_
  have fin : ∀ Γ : Ctx, Γ = Ctx.empty → WT 5 Γ [] Ctx.empty := fun Γ e => e ▸ .nil
  apply fin
  funext y; simp only [upd, Ctx.empty]; repeat' split
  all_goals rfl

/-- Observable result: prints 7, 7, 1 (trace is reversed) and finishes. -/
example : (stepN 20 (Conf.init okProg)).obs = .trace [1, 7, 7] true := rfl

/-- The pure-ARC version behaves identically (instance of `elision_sound`). -/
example : (stepN 20 (Conf.init (arcL okProg))).obs = .trace [1, 7, 7] true := rfl

example : (stepN 20 (Conf.init okProg)).obs = (stepN 20 (Conf.init (arcL okProg))).obs :=
  (elision_sound okProg_wt 20).1

end Tauraro
