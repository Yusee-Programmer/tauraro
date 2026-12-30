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
  | .store _ _ | .lpush _ _ | .lset _ _ _ | .dset _ _ _ | .sadd _ _ => false
  | .ite _ s1 s2 => sfL s1 && sfL s2
  | .loop _ body => sfL body
  | .lend _ body => sfL body
  | .raise _ _ => false   -- stores the payload into the error cell's field
  | _ => true
def sfL : List Stmt → Bool
  | [] => true
  | s :: ss => sfS s && sfL ss
end

theorem sfL_append (a b : List Stmt) : sfL (a ++ b) = (sfL a && sfL b) := by
  induction a with
  | nil => simp [sfL]
  | cons s ss ih => simp [sfL, ih, Bool.and_assoc]

theorem sfL_atLend : ∀ {k : List Stmt}, sfL k = true → sfL (atLend k) = true
  | [], _ => rfl
  | s :: k, h => by
    simp only [sfL, Bool.and_eq_true] at h
    simp only [atLend]
    split
    · simp [sfL, h.1, h.2]
    · exact sfL_atLend h.2

theorem sfL_dropfs (ds : List Var) (k : List Stmt) (h : sfL k = true) :
    sfL (ds.map .dropf ++ k) = true := by
  induction ds with
  | nil => exact h
  | cons d ds ih => simp [sfL, sfS, ih]

def NoFldH (H : Addr → Option Cell) : Prop := ∀ p c, H p = some c → c.fld = none ∧ c.elems = [] ∧ c.entries = [] ∧ c.setElems = []

theorem NoFldH.upd_some {H : Addr → Option Cell} (h : NoFldH H) {p : Addr} {c : Cell}
    (hc : c.fld = none ∧ c.elems = [] ∧ c.entries = [] ∧ c.setElems = []) : NoFldH (upd H p (some c)) := by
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

/-- Every function body in the table is store-free. -/
def SFtab (F : FnTab) : Prop := ∀ f fd, F f = some fd → sfL fd.body = true

def SF : Conf → Prop
  | .run s k => sfL k = true ∧ (∀ fr ∈ s.stk, sfL fr.k = true) ∧ NoFldH s.H
  | _ => True

theorem release_stk {s t : St} {a : Addr} (hr : release s a = some t) : t.stk = s.stk := by
  unfold release at hr
  cases hc : s.H a with
  | none => simp [hc] at hr
  | some c =>
    simp only [hc] at hr
    by_cases hle : c.rc ≤ 1
    · rw [if_pos hle] at hr; cases hr; rfl
    · rw [if_neg hle] at hr; cases hr; rfl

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

theorem bindArgs_nofld : ∀ (ps : List ((Var × Mode) × Var)) (s : St) {Rc s1 Rc1},
    bindArgs s Rc ps = some (s1, Rc1) → NoFldH s.H → NoFldH s1.H ∧ s1.stk = s.stk
  | [], s, Rc, s1, Rc1, h, hH => by
    simp only [bindArgs, Option.some.injEq, Prod.mk.injEq] at h
    obtain ⟨rfl, rfl, rfl, rfl⟩ := h; exact ⟨hH, rfl⟩
  | ((p, m), x) :: rest, s, Rc, s1, Rc1, h, hH => by
    simp only [bindArgs] at h
    split at h
    · have hh := bindArgs_nofld rest _ h hH; exact hh
    · split at h
      · rename_i c hc
        have hh := bindArgs_nofld rest _ h (hH.upd_some (hH _ c hc)); exact hh
      · cases h
    · have hh := bindArgs_nofld rest _ h hH; exact hh
    · cases h

theorem exec_sf {F N} (hF : SFtab F) {s : St} {i : Stmt} {k : List Stmt} (hi : sfS i = true)
    (hk : sfL k = true) (hs : ∀ fr ∈ s.stk, sfL fr.k = true) (h : NoFldH s.H) :
    SF (exec F N s i k) := by
  cases i with
  | alloc x n => exact ⟨hk, hs, h.upd_some ⟨rfl, rfl, rfl, rfl⟩⟩
  | dup y x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    exact ⟨hk, hs, h.upd_some (h _ c hc)⟩
  | mov y x =>
    simp only [exec]
    split <;> try trivial
    all_goals exact ⟨hk, hs, h⟩
  | drop x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i hr
    have := release_stk hr
    exact ⟨hk, by rw [this]; exact hs, release_nofld hr h⟩
  | borrow b x =>
    simp only [exec]
    split <;> try trivial
    all_goals exact ⟨hk, hs, h⟩
  | endb b =>
    simp only [exec]
    split <;> try trivial
    all_goals exact ⟨hk, hs, h⟩
  | print x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    all_goals exact ⟨hk, hs, h⟩
  | write x n =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    exact ⟨hk, hs, h.upd_some (h _ c hc)⟩
  | store x y => simp [sfS] at hi
  | load y x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    rw [(h _ c hc).1]
    trivial
  | ite x s1 s2 =>
    simp only [sfS, Bool.and_eq_true] at hi
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    split
    · exact ⟨by rw [sfL_append, hi.1]; simp [sfL, sfS, hk], hs, h⟩
    · exact ⟨by rw [sfL_append, hi.2]; simp [sfL, sfS, hk], hs, h⟩
  | loop x body =>
    simp only [sfS] at hi
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    split
    · refine ⟨?_, hs, h⟩
      rw [sfL_append, hi]
      simp [sfL, sfS, hi, hk]
    · exact ⟨hk, hs, h⟩
  | lend x body =>
    simp only [sfS] at hi
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    split
    · refine ⟨?_, hs, h⟩
      rw [sfL_append, hi]
      simp [sfL, sfS, hi, hk]
    · exact ⟨hk, hs, h⟩
  | brk ds =>
    simp only [exec]
    have hat := sfL_atLend hk
    split
    · rename_i m k' he
      rw [he] at hat
      simp only [sfL, Bool.and_eq_true] at hat
      exact ⟨sfL_dropfs ds _ (by simp [sfL, sfS, hat.2]), hs, h⟩
    · trivial
  | cont ds =>
    simp only [exec]
    have hat := sfL_atLend hk
    split
    · rename_i m k' he
      rw [he] at hat
      simp only [sfL, Bool.and_eq_true] at hat
      exact ⟨sfL_dropfs ds _ (by simp [sfL, sfS, hat.1, hat.2]), hs, h⟩
    · trivial
  | raise e x => simp [sfS] at hi
  | qm r =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    split
    · exact ⟨by simp [sfL, sfS, hk], hs, h⟩
    · exact ⟨hk, hs, h⟩
  | lnew x => exact ⟨hk, hs, h.upd_some ⟨rfl, rfl, rfl, rfl⟩⟩
  | lpush x y => simp [sfS] at hi
  | lget y x i =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c ci hc hci
    rw [(h _ c hc).2.1]
    trivial
  | lset x i y => simp [sfS] at hi
  | lpop y x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    rw [(h _ c hc).2.1]
    trivial
  | dnew x => exact ⟨hk, hs, h.upd_some ⟨rfl, rfl, rfl, rfl⟩⟩
  | dset d kv vv => simp [sfS] at hi
  | dget y d kv =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i cd ck hcd hck
    rw [(h _ cd hcd).2.2.1]
    trivial
  | ddel y d kv =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i cd ck hcd hck
    rw [(h _ cd hcd).2.2.1]
    trivial
  | snew x => exact ⟨hk, hs, h.upd_some ⟨rfl, rfl, rfl, rfl⟩⟩
  | sadd x y => simp [sfS] at hi
  | sdel x kv =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i cx ck hcx hck
    rw [(h _ cx hcx).2.2.2]
    exact ⟨hk, hs, h⟩
  | shas y x kv =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    exact ⟨hk, hs, h.upd_some ⟨rfl, rfl, rfl, rfl⟩⟩
  | mborrow b x =>
    simp only [exec]
    split <;> try trivial
    split <;> first | exact ⟨hk, hs, h⟩ | trivial
  | mwrite b n =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i c hc
    exact ⟨hk, hs, h.upd_some (h _ c hc)⟩
  | endmb b =>
    simp only [exec]
    split <;> first | exact ⟨hk, hs, h⟩ | trivial
  | dropf x =>
    simp only [exec]
    split <;> try trivial
    split <;> try trivial
    rename_i hr
    have := release_stk hr
    exact ⟨hk, by rw [this]; exact hs, release_nofld hr h⟩
  | nop => exact ⟨hk, hs, h⟩
  | call dst f args =>
    simp only [exec]
    split <;> try trivial
    rename_i fd hf
    split <;> try trivial
    split <;> try trivial
    rename_i s1 Rc hb
    obtain ⟨hH1, hst⟩ := bindArgs_nofld _ _ hb h
    refine ⟨hF f fd hf, ?_, hH1⟩
    intro fr hfr
    cases hfr with
    | head => exact hk
    | tail _ hm => rw [hst] at hm; exact hs fr hm
  | ret x =>
    simp only [exec]
    split <;> try trivial
    split
    · rename_i f fs hst
      exact ⟨hs f (by rw [hst]; exact List.Mem.head _),
        fun fr hfr => hs fr (by rw [hst]; exact List.Mem.tail _ hfr), h⟩
    · exact ⟨rfl, by assumption, h⟩

theorem sf_step {F N} (hF : SFtab F) {c : Conf} (h : SF c) : SF (step F N c) := by
  cases c with
  | err => trivial
  | abort => trivial
  | run s k =>
    obtain ⟨hk, hs, hH⟩ := h
    simp only [step]
    split
    · split
      · rename_i hr
        have := release_stk hr
        exact ⟨hk, by rw [this]; exact hs, release_nofld hr hH⟩
      · trivial
    · exact ⟨hk, hs, hH⟩
    · split
      · split
        · exact ⟨hk, hs, hH⟩
        · trivial
      · rename_i i k' _
        simp only [sfL, Bool.and_eq_true] at hk
        exact exec_sf hF hk.1 hk.2 hs hH

theorem sf_stepN {F N} (hF : SFtab F) : ∀ (n : Nat) {c : Conf}, SF c → SF (stepN F N n c)
  | 0, _, h => h
  | n + 1, _, h => sf_stepN hF n (sf_step hF h)

/-- **INV-2 (no leaks), store-free programs.** A well-typed program with no
    field stores (in its main body and in every function body) whose final
    ownership context is empty (every local dropped) has freed every cell when
    it completes normally. -/
theorem no_leak_store_free {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hFs : SFtab F) (hP : WT F N Ctx.empty P Ctx.empty) (hsf : sfL P = true)
    (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a, s.H a = none := by
  have hs := sf_stepN (N := N) hFs n (c := Conf.init P)
    ⟨hsf, (by intro _ h; cases h), (by intro _ _ h; cases h)⟩
  rw [h] at hs
  exact no_leak_without_fields hF hP n h hfin (fun p cp hp => hs.2.2 p cp hp)

end Tauraro
