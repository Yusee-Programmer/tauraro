/-
  INV-2 (no leaks of tractable forms), store-free fragment: a well-typed
  program that never stores into a heap field and drops all of its locals
  frees every cell it allocated.
-/
import Tauraro.Safety

namespace Tauraro

mutual
/-- The statement never stores a reference into a heap field. -/
def sfS : Stmt → Bool
  | .store _ _ => false
  | .ite _ s1 s2 => sfL s1 && sfL s2
  | .loop _ body => sfL body
  | _ => true
def sfL : List Stmt → Bool
  | [] => true
  | s :: ss => sfS s && sfL ss
end

theorem sfL_append (a b : List Stmt) : sfL (a ++ b) = (sfL a && sfL b) := by
  induction a with
  | nil => simp [sfL]
  | cons s ss ih => simp [sfL, ih, Bool.and_assoc]

def NoFldH (H : Addr → Option Cell) : Prop := ∀ p c, H p = some c → c.fld = none

theorem NoFldH.upd_some {H : Addr → Option Cell} (h : NoFldH H) {p : Addr} {c : Cell}
    (hc : c.fld = none) : NoFldH (upd H p (some c)) := by
  intro q c' hq
  by_cases e : q = p
  · subst e; simp at hq; subst hq; exact hc
  · rw [upd_other _ _ e] at hq; exact h q c' hq

theorem NoFldH.upd_none {H : Addr → Option Cell} (h : NoFldH H) (p : Addr) :
    NoFldH (upd H p none) := by
  intro q c' hq
  by_cases e : q = p
  · subst e; simp at hq
  · rw [upd_other _ _ e] at hq; exact h q c' hq

def SF : Conf → Prop
  | .run s k => sfL k = true ∧ NoFldH s.H
  | _ => True

theorem release_nofld {s t : St} {a : Addr} (hr : release s a = some t) (h : NoFldH s.H) :
    NoFldH t.H := by
  unfold release at hr
  cases hc : s.H a with
  | none => simp [hc] at hr
  | some c =>
    simp only [hc] at hr
    by_cases hle : c.rc ≤ 1
    · rw [if_pos hle] at hr; cases hr; exact h.upd_none a
    · rw [if_neg hle] at hr; cases hr; exact h.upd_some (h a c hc)

theorem exec_sf {s : St} {i : Stmt} {k : List Stmt} (hi : sfS i = true) (hk : sfL k = true)
    (h : NoFldH s.H) : SF (exec s i k) := by
  cases i with
  | alloc x n => exact ⟨hk, h.upd_some rfl⟩
  | dup y x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    exact ⟨hk, h.upd_some (h _ c hc)⟩
  | mov y x =>
    simp only [exec]
    split <;> try trivial
    all_goals exact ⟨hk, h⟩
  | drop x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i hr
    exact ⟨hk, release_nofld hr h⟩
  | borrow b x =>
    simp only [exec]
    split <;> try trivial
    all_goals exact ⟨hk, h⟩
  | endb b =>
    simp only [exec]
    split <;> try trivial
    all_goals exact ⟨hk, h⟩
  | print x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    all_goals exact ⟨hk, h⟩
  | write x n =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    exact ⟨hk, h.upd_some (h _ c hc)⟩
  | store x y => simp [sfS] at hi
  | load y x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    rw [h _ c hc]
    trivial
  | ite x s1 s2 =>
    simp only [sfS, Bool.and_eq_true] at hi
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    split
    · exact ⟨by rw [sfL_append, hi.1, hk]; rfl, h⟩
    · exact ⟨by rw [sfL_append, hi.2, hk]; rfl, h⟩
  | loop x body =>
    simp only [sfS] at hi
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    split
    · refine ⟨?_, h⟩
      rw [sfL_append, hi]
      simp [sfL, sfS, hi, hk]
    · exact ⟨hk, h⟩

theorem sf_step {c : Conf} (h : SF c) : SF (step c) := by
  cases c with
  | err => trivial
  | abort => trivial
  | run s k =>
    obtain ⟨hk, hH⟩ := h
    simp only [step]
    split
    · split
      · rename_i hr
        exact ⟨hk, release_nofld hr hH⟩
      · trivial
    · split
      · exact ⟨hk, hH⟩
      · rename_i i k' _
        simp only [sfL, Bool.and_eq_true] at hk
        exact exec_sf hk.1 hk.2 hH

theorem sf_stepN : ∀ (n : Nat) {c : Conf}, SF c → SF (stepN n c)
  | 0, _, h => h
  | n + 1, _, h => sf_stepN n (sf_step h)

/-- **INV-2 (no leaks), store-free programs.** A well-typed program with no
    field stores whose final ownership context is empty (every local dropped)
    has freed every cell when it completes normally. -/
theorem no_leak_store_free {N : Nat} {P : List Stmt}
    (hP : WT N Ctx.empty P Ctx.empty) (hsf : sfL P = true) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a, s.H a = none := by
  have hs := sf_stepN n (c := Conf.init P) ⟨hsf, fun _ _ h => by cases h⟩
  rw [h] at hs
  exact no_leak_without_fields hP n h hfin (fun p cp hp => hs.2 p cp hp)

end Tauraro
