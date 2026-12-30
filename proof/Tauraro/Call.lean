/-
  Argument passing (`bindArgs`) preserves the accounting: consumed arguments
  move a count from the caller frame to the callee frame, copied arguments
  retain, borrowed arguments add a non-owning slot whose cell stays owned by
  the (suspended) caller or a frame below it.
-/
import Tauraro.Base

namespace Tauraro

/-- Callee-frame agreement during argument binding: parameters are owning or
    borrowed; borrowed ones point at cells satisfying `pin`. -/
def CalleeOK (N : Nat) (Δ : Ctx) (Rc : Var → Option Slot) (pin : Addr → Prop) : Prop :=
  (∀ p, N ≤ p → Δ p = none) ∧ (∀ p, Δ p = none → Rc p = none) ∧
  (∀ p, Δ p = some .own → ∃ a, Rc p = some (a, true)) ∧
  (∀ p, Δ p = some .par → ∃ a, Rc p = some (a, false) ∧ pin a) ∧
  (∀ p, Δ p = none ∨ Δ p = some .own ∨ Δ p = some .par)

theorem CalleeOK.mono {N Δ Rc} {P Q : Addr → Prop} (h : CalleeOK N Δ Rc P)
    (hPQ : ∀ a, P a → Q a) : CalleeOK N Δ Rc Q := by
  obtain ⟨h1, h2, h3, h4, h5⟩ := h
  refine ⟨h1, h2, h3, fun p hp => ?_, h5⟩
  obtain ⟨a, ha, hP⟩ := h4 p hp
  exact ⟨a, ha, hPQ a hP⟩

theorem CalleeOK.upd {N Δ Rc P} (h : CalleeOK N Δ Rc P) {p : Var} (hp : p < N) (m : Mode)
    (a : Addr) (hP : m = .bor → P a) :
    CalleeOK N (upd Δ p (some (modeTy m))) (upd Rc p (some (a, decide (m ≠ .bor)))) P := by
  obtain ⟨h1, h2, h3, h4, h5⟩ := h
  refine ⟨fun q hq => ?_, fun q hq => ?_, fun q hq => ?_, fun q hq => ?_, fun q => ?_⟩
  · rw [upd_other _ _ (by omega)]; exact h1 q hq
  · by_cases e : q = p
    · subst e; simp at hq
    · rw [upd_other _ _ e] at hq ⊢; exact h2 q hq
  · by_cases e : q = p
    · subst e; simp at hq ⊢
      cases m <;> simp [modeTy] at hq ⊢
    · rw [upd_other _ _ e] at hq ⊢; exact h3 q hq
  · by_cases e : q = p
    · subst e; simp at hq ⊢
      cases m <;> simp [modeTy] at hq ⊢
      exact hP rfl
    · rw [upd_other _ _ e] at hq ⊢; exact h4 q hq
  · by_cases e : q = p
    · subst e; simp; cases m <;> simp [modeTy]
    · rw [upd_other _ _ e]; exact h5 q

theorem CalleeOK.ctxOK {N Δ Rc P} (h : CalleeOK N Δ Rc P) : CtxOK N Δ Rc where
  bnd := h.1
  ctxNone := h.2.1
  ctxOwn := h.2.2.1
  ctxBor b l hb := by rcases h.2.2.2.2 b with e | e | e <;> rw [hb] at e <;> cases e
  ctxMBor b l hb := by rcases h.2.2.2.2 b with e | e | e <;> rw [hb] at e <;> cases e
  ctxMay x hx := by rcases h.2.2.2.2 x with e | e | e <;> rw [hx] at e <;> cases e

theorem live_of_rcOf {H : Addr → Option Cell} {a : Addr} (h : 1 ≤ rcOf H a) : ∃ c, H a = some c := by
  unfold rcOf at h
  cases e : H a with
  | none => simp [e] at h
  | some c => exact ⟨c, rfl⟩

theorem paramCtxAux_cons (Δ : Ctx) (p : Var) (m : Mode) (ps : List (Var × Mode)) :
    paramCtxAux Δ ((p, m) :: ps) = paramCtxAux (upd Δ p (some (modeTy m))) ps := rfl

/-- The binding lemma, by induction over the (parameter, argument) list. -/
theorem bind_ok {N : Nat} : ∀ (ps : List ((Var × Mode) × Var)) (s : St) (Rc : Var → Option Slot)
    (Γ Δ : Ctx),
    CtxOK N Γ s.R → ParOK N Γ s.R s.stk →
    CalleeOK N Δ Rc (fun a => (∃ y, s.R y = some (a, true) ∧ y ∉ movArgs ps) ∨
                               1 ≤ stkOwners N s.stk a) →
    (∀ q ∈ ps, Δ q.1.1 = none ∧ q.1.1 < N) → (ps.map (·.1.1)).Nodup →
    ArgsOK Γ ps →
    (∀ a, s.next ≤ a → s.H a = none) → (∀ a c, s.H a = some c → 1 ≤ c.rc) →
    (∀ a, rcOf s.H a = owners N s.R a + owners N Rc a + stkOwners N s.stk a +
                        fields s.H s.next a + s.pend.count (a, true)) →
    ∃ s1 Rc1, bindArgs s Rc ps = some (s1, Rc1) ∧ s1.stk = s.stk ∧ s1.next = s.next ∧
      s1.out = s.out ∧ s1.pend = s.pend ∧
      CtxOK N (afterArgs Γ ps) s1.R ∧ ParOK N (afterArgs Γ ps) s1.R s.stk ∧
      CalleeOK N (paramCtxAux Δ (ps.map (·.1))) Rc1
        (fun a => 1 ≤ owners N s1.R a + stkOwners N s.stk a) ∧
      (∀ a, s1.next ≤ a → s1.H a = none) ∧ (∀ a c, s1.H a = some c → 1 ≤ c.rc) ∧
      (∀ a, rcOf s1.H a = owners N s1.R a + owners N Rc1 a + stkOwners N s.stk a +
                          fields s1.H s1.next a + s1.pend.count (a, true))
  | [], s, Rc, Γ, Δ, hctx, hpar, hcal, _, _, _, hb, hpos, hrc => by
    refine ⟨s, Rc, rfl, rfl, rfl, rfl, rfl, hctx, hpar, hcal.mono ?_, hb, hpos, hrc⟩
    intro a h
    rcases h with ⟨y, hy, _⟩ | h
    · have := owners_pos (hctx.lt hy) hy; omega
    · omega
  | ((p, m), x) :: rest, s, Rc, Γ, Δ, hctx, hpar, hcal, hps, hnd, hargs, hb, hpos, hrc => by
    obtain ⟨hU, hmov, hxm, hlm, hrest⟩ := hargs
    obtain ⟨hΔp, hpN⟩ := hps _ (List.Mem.head _)
    have hps' : ∀ q ∈ rest, q.1.1 ≠ p := by
      intro q hq e
      simp only [List.map_cons, List.nodup_cons] at hnd
      exact hnd.1 (List.mem_map.mpr ⟨q, hq, e⟩)
    have hnd' : (rest.map (·.1.1)).Nodup := by
      simp only [List.map_cons, List.nodup_cons] at hnd; exact hnd.2
    have hRcp : Rc p = none := hcal.2.1 p hΔp
    -- liveness of the argument
    have hlive : ∀ {a β}, s.R x = some (a, β) → ∃ c, s.H a = some c := by
      intro a β hx
      apply live_of_rcOf
      rw [hrc a]
      cases hg : Γ x with
      | none => exact absurd hg hU.1
      | some t =>
        cases t with
        | own =>
          obtain ⟨a', ha'⟩ := hctx.ctxOwn x hg
          rw [ha'] at hx; cases hx
          have := owners_pos (hctx.lt ha') ha'; omega
        | bor l =>
          obtain ⟨a', h1, _, h3⟩ := hctx.ctxBor x l hg
          rw [h1] at hx; cases hx
          have := owners_pos (hctx.lt h3) h3; omega
        | mbor l =>
          obtain ⟨a', h1, _, h3, _⟩ := hctx.ctxMBor x l hg
          rw [h1] at hx; cases hx
          have := owners_pos (hctx.lt h3) h3; omega
        | par =>
          obtain ⟨a', h1, h2⟩ := hpar x hg
          rw [h1] at hx; cases hx; omega
        | may => exact absurd hg hU.2.1
    cases m with
    | mov =>
      obtain ⟨hown, hnb⟩ := hmov rfl
      obtain ⟨a, hRx⟩ := hctx.ctxOwn x hown
      have hxN := hctx.lt hRx
      have IH := bind_ok rest { s with R := upd s.R x none } (upd Rc p (some (a, true)))
        (upd Γ x none) (upd Δ p (some .own)) (hctx.upd_none hnb) (hpar.upd (by simp) _)
        (by
          have := hcal.upd hpN .mov a (by intro h; cases h)
          simp only [modeTy, decide_eq_true_eq, ne_eq, reduceCtorEq, not_false_eq_true,
            decide_true] at this
          refine this.mono ?_
          intro a' h
          rcases h with ⟨y, hy, hym⟩ | h
          · have hyx : y ≠ x := by intro e; subst e; simp [movArgs] at hym
            refine Or.inl ⟨y, ?_, ?_⟩
            · show upd s.R x none y = _; rw [upd_other _ _ hyx]; exact hy
            · intro hm; exact hym (by simp [movArgs, hm])
          · exact Or.inr h)
        (by
          intro q hq
          refine ⟨?_, (hps q (List.Mem.tail _ hq)).2⟩
          rw [upd_other _ _ (hps' q hq)]; exact (hps q (List.Mem.tail _ hq)).1)
        hnd' (by simpa using hrest) hb hpos
        (by
          intro a'
          show rcOf s.H a' = owners N (upd s.R x none) a' + owners N (upd Rc p (some (a, true))) a' +
            stkOwners N s.stk a' + fields s.H s.next a' + s.pend.count (a', true)
          have h1 := hrc a'
          have ho1 := owners_upd hxN s.R none a'
          have ho2 := owners_upd hpN Rc (some (a, true)) a'
          rw [hRx, ind_some_pair] at ho1
          rw [hRcp, ind_some_pair] at ho2
          by_cases e : a = a'
          · subst e; simp at ho1 ho2; omega
          · simp [e] at ho1 ho2; omega)
      obtain ⟨s1, Rc1, hbind, h1, h2, h3, h4, h5, h6, h7, h8, h9, h10⟩ := IH
      refine ⟨s1, Rc1, ?_, h1, h2, h3, h4, ?_, ?_, ?_, h8, h9, h10⟩
      · simp only [bindArgs, hRx]; exact hbind
      · simpa [afterArgs] using h5
      · simpa [afterArgs] using h6
      · simpa [paramCtxAux, modeTy] using h7
    | cpy =>
      obtain ⟨a, β, hRx⟩ : ∃ a β, s.R x = some (a, β) := by
        cases hg : Γ x with
        | none => exact absurd hg hU.1
        | some t =>
          cases t with
          | own => obtain ⟨a, ha⟩ := hctx.ctxOwn x hg; exact ⟨a, true, ha⟩
          | bor l => obtain ⟨a, h1, _⟩ := hctx.ctxBor x l hg; exact ⟨a, false, h1⟩
          | mbor l => obtain ⟨a, h1, _⟩ := hctx.ctxMBor x l hg; exact ⟨a, false, h1⟩
          | par => obtain ⟨a, h1, _⟩ := hpar x hg; exact ⟨a, false, h1⟩
          | may => exact absurd hg hU.2.1
      obtain ⟨c, hc⟩ := hlive hRx
      have ha : a < s.next := by
        apply Classical.byContradiction; intro hn
        rw [hb a (by omega)] at hc; cases hc
      have IH := bind_ok rest { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
        (upd Rc p (some (a, true))) Γ (upd Δ p (some .own)) hctx hpar
        (by
          have := hcal.upd hpN .cpy a (by intro h; cases h)
          simp only [modeTy, decide_eq_true_eq, ne_eq, reduceCtorEq, not_false_eq_true,
            decide_true] at this
          refine this.mono ?_
          intro a' h
          rcases h with ⟨y, hy, hym⟩ | h
          · exact Or.inl ⟨y, hy, by simpa [movArgs] using hym⟩
          · exact Or.inr h)
        (by
          intro q hq
          refine ⟨?_, (hps q (List.Mem.tail _ hq)).2⟩
          rw [upd_other _ _ (hps' q hq)]; exact (hps q (List.Mem.tail _ hq)).1)
        hnd' (by simpa using hrest)
        (by
          intro a' h'
          show upd s.H a _ a' = none
          rw [upd_other _ _ (by change s.next ≤ a' at h'; omega)]; exact hb a' h')
        (by
          intro a' c' h'
          change upd s.H a _ a' = some c' at h'
          by_cases e : a' = a
          · subst e; simp at h'; subst h'; simp
          · rw [upd_other _ _ e] at h'; exact hpos a' c' h')
        (by
          intro a'
          show rcOf (upd s.H a (some { c with rc := c.rc + 1 })) a' =
            owners N s.R a' + owners N (upd Rc p (some (a, true))) a' + stkOwners N s.stk a' +
              fields (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' + s.pend.count (a', true)
          have hf : fields (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' =
              fields s.H s.next a' :=
            fields_congr (fun q _ => fldCount_upd_same (c' := { c with rc := c.rc + 1 }) hc rfl rfl rfl rfl a' q)
          have ho := owners_upd hpN Rc (some (a, true)) a'
          rw [hRcp, ind_some_pair] at ho
          have h1 := hrc a'
          rw [hf, rcOf_upd_some]
          by_cases e : a' = a
          · subst e; simp [rcOf, hc] at ho h1 ⊢; omega
          · simp [e, Ne.symm e] at ho ⊢; omega)
      obtain ⟨s1, Rc1, hbind, h1, h2, h3, h4, h5, h6, h7, h8, h9, h10⟩ := IH
      refine ⟨s1, Rc1, ?_, h1, h2, h3, h4, ?_, ?_, ?_, h8, h9, h10⟩
      · simp only [bindArgs, hRx, hc]; exact hbind
      · simpa [afterArgs] using h5
      · simpa [afterArgs] using h6
      · simpa [paramCtxAux, modeTy] using h7
    | bor =>
      obtain ⟨a, β, hRx, hpin⟩ : ∃ a β, s.R x = some (a, β) ∧
          ((∃ y, s.R y = some (a, true) ∧ y ∉ movArgs rest) ∨ 1 ≤ stkOwners N s.stk a) := by
        cases hg : Γ x with
        | none => exact absurd hg hU.1
        | some t =>
          cases t with
          | own =>
            obtain ⟨a, ha⟩ := hctx.ctxOwn x hg
            exact ⟨a, true, ha, Or.inl ⟨x, ha, by simpa [movArgs] using hxm⟩⟩
          | bor l =>
            obtain ⟨a, h1, _, h3⟩ := hctx.ctxBor x l hg
            exact ⟨a, false, h1, Or.inl ⟨l, h3, by simpa [movArgs] using hlm l (Or.inl hg)⟩⟩
          | mbor l =>
            obtain ⟨a, h1, _, h3, _⟩ := hctx.ctxMBor x l hg
            exact ⟨a, false, h1, Or.inl ⟨l, h3, by simpa [movArgs] using hlm l (Or.inr hg)⟩⟩
          | par =>
            obtain ⟨a, h1, h2⟩ := hpar x hg
            exact ⟨a, false, h1, Or.inr h2⟩
          | may => exact absurd hg hU.2.1
      have IH := bind_ok rest s (upd Rc p (some (a, false))) Γ (upd Δ p (some .par)) hctx hpar
        (by
          have := hcal.upd hpN .bor a (fun _ => by
            rcases hpin with ⟨y, hy, hym⟩ | h
            · exact Or.inl ⟨y, hy, by simpa [movArgs] using hym⟩
            · exact Or.inr h)
          simp only [modeTy, decide_eq_true_eq, ne_eq, not_true_eq_false, decide_false] at this
          refine this.mono ?_
          intro a' h
          rcases h with ⟨y, hy, hym⟩ | h
          · exact Or.inl ⟨y, hy, by simpa [movArgs] using hym⟩
          · exact Or.inr h)
        (by
          intro q hq
          refine ⟨?_, (hps q (List.Mem.tail _ hq)).2⟩
          rw [upd_other _ _ (hps' q hq)]; exact (hps q (List.Mem.tail _ hq)).1)
        hnd' (by simpa using hrest) hb hpos
        (by
          intro a'
          have ho := owners_upd hpN Rc (some (a, false)) a'
          rw [hRcp, ind_some_pair] at ho
          have h1 := hrc a'
          simp at ho; omega)
      obtain ⟨s1, Rc1, hbind, h1, h2, h3, h4, h5, h6, h7, h8, h9, h10⟩ := IH
      refine ⟨s1, Rc1, ?_, h1, h2, h3, h4, ?_, ?_, ?_, h8, h9, h10⟩
      · simp only [bindArgs, hRx]; exact hbind
      · simpa [afterArgs] using h5
      · simpa [afterArgs] using h6
      · simpa [paramCtxAux, modeTy] using h7

end Tauraro
