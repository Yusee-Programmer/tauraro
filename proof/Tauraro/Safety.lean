/-
  INV-1 (no use-after-free / no double free) and the reference-count
  invariant, by preservation of `Inv` under every machine step.
-/
import Tauraro.Count

namespace Tauraro

/-! ## Context lemmas -/

theorem noBor_of_not_own {N Γ R} (h : CtxOK N Γ R) {x : Var} (hx : Γ x ≠ some .own) :
    NoBor Γ x := by
  intro y hy
  obtain ⟨_, _, hl, _⟩ := h.ctxBor y x hy
  exact hx hl

theorem CtxOK.lt {N Γ R} (h : CtxOK N Γ R) {x : Var} {p} (hx : R x = some p) : x < N := by
  apply Classical.byContradiction; intro hn
  have := h.ctxNone x (h.bnd x (by omega))
  rw [this] at hx; cases hx

theorem CtxOK.ne_none {N Γ R} (h : CtxOK N Γ R) {x : Var} {p} (hx : R x = some p) :
    Γ x ≠ none := by
  intro hn; rw [h.ctxNone x hn] at hx; cases hx

theorem CtxOK.own_of_owned {N Γ R} (h : CtxOK N Γ R) {x : Var} {a} (hx : R x = some (a, true)) :
    Γ x = some .own := by
  cases hg : Γ x with
  | none => rw [h.ctxNone x hg] at hx; cases hx
  | some t =>
    cases t with
    | own => rfl
    | bor l =>
      obtain ⟨_, hb, _, _⟩ := h.ctxBor x l hg
      rw [hb] at hx; cases hx

theorem CtxOK.upd_none {N Γ R} (h : CtxOK N Γ R) {x : Var} (hnb : NoBor Γ x) :
    CtxOK N (upd Γ x none) (upd R x none) where
  bnd y hy := by
    by_cases e : y = x
    · simp [e]
    · rw [upd_other _ _ e]; exact h.bnd y hy
  ctxNone y hy := by
    by_cases e : y = x
    · simp [e]
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxNone y hy
  ctxOwn y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxOwn y hy
  ctxBor y l hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a, h1, h2, h3⟩ := h.ctxBor y l hy
      have hl : l ≠ x := fun e' => hnb y (e' ▸ hy)
      exact ⟨a, h1, by rw [upd_other _ _ hl]; exact h2, by rw [upd_other _ _ hl]; exact h3⟩

theorem CtxOK.upd_own {N Γ R} (h : CtxOK N Γ R) {x : Var} (hx : x < N) (hnb : NoBor Γ x)
    (a : Addr) : CtxOK N (upd Γ x (some .own)) (upd R x (some (a, true))) where
  bnd y hy := by
    have e : y ≠ x := by omega
    rw [upd_other _ _ e]; exact h.bnd y hy
  ctxNone y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxNone y hy
  ctxOwn y hy := by
    by_cases e : y = x
    · subst e; exact ⟨a, by simp⟩
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxOwn y hy
  ctxBor y l hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a', h1, h2, h3⟩ := h.ctxBor y l hy
      have hl : l ≠ x := fun e' => hnb y (e' ▸ hy)
      exact ⟨a', h1, by rw [upd_other _ _ hl]; exact h2, by rw [upd_other _ _ hl]; exact h3⟩

theorem CtxOK.upd_bor {N Γ R} (h : CtxOK N Γ R) {x l : Var} (hx : x < N) (hnb : NoBor Γ x)
    (hlx : l ≠ x) {a : Addr} (hl : Γ l = some .own) (hla : R l = some (a, true)) :
    CtxOK N (upd Γ x (some (.bor l))) (upd R x (some (a, false))) where
  bnd y hy := by
    have e : y ≠ x := by omega
    rw [upd_other _ _ e]; exact h.bnd y hy
  ctxNone y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxNone y hy
  ctxOwn y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxOwn y hy
  ctxBor y l' hy := by
    by_cases e : y = x
    · subst e
      simp at hy; subst hy
      exact ⟨a, by simp, by rw [upd_other _ _ hlx]; exact hl, by rw [upd_other _ _ hlx]; exact hla⟩
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a', h1, h2, h3⟩ := h.ctxBor y l' hy
      have hl' : l' ≠ x := fun e' => hnb y (e' ▸ hy)
      exact ⟨a', h1, by rw [upd_other _ _ hl']; exact h2, by rw [upd_other _ _ hl']; exact h3⟩

/-! ## Liveness from the count equation -/

theorem Inv.live_of_refs {N Γ s} (h : Inv N Γ s) {a : Addr} (hr : 1 ≤ refs N s a) :
    ∃ c, s.H a = some c := by
  have := h.rcEq a
  unfold rcOf at this
  cases hc : s.H a with
  | none => simp [hc] at this; omega
  | some c => exact ⟨c, rfl⟩

theorem Inv.live_owner {N Γ s} (h : Inv N Γ s) {x : Var} {a : Addr}
    (hx : s.R x = some (a, true)) : ∃ c, s.H a = some c := by
  apply h.live_of_refs
  have := owners_pos (h.ctx.lt hx) hx
  unfold refs; omega

/-- Any bound local (owner or borrow) points at a live cell. -/
theorem Inv.live_slot {N Γ s} (h : Inv N Γ s) {x : Var} {a : Addr} {β : Bool}
    (hx : s.R x = some (a, β)) : ∃ c, s.H a = some c := by
  cases β with
  | true => exact h.live_owner hx
  | false =>
    cases hg : Γ x with
    | none => rw [h.ctx.ctxNone x hg] at hx; cases hx
    | some t =>
      cases t with
      | own =>
        obtain ⟨a', ha'⟩ := h.ctx.ctxOwn x hg
        rw [ha'] at hx; cases hx
      | bor l =>
        obtain ⟨a', h1, _, h3⟩ := h.ctx.ctxBor x l hg
        rw [h1] at hx; cases hx
        exact h.live_owner h3

theorem Inv.lt_next {N Γ s} (h : Inv N Γ s) {a : Addr} {c : Cell} (hc : s.H a = some c) :
    a < s.next := by
  apply Classical.byContradiction; intro hn
  rw [h.heapBnd a (by omega)] at hc; cases hc

theorem Inv.live_fld {N Γ s} (h : Inv N Γ s) {p b : Addr} {c : Cell}
    (hc : s.H p = some c) (hf : c.fld = some b) : ∃ cb, s.H b = some cb := by
  apply h.live_of_refs
  have := fields_pos (h.lt_next hc) (hasFld_iff.mpr ⟨c, hc, hf⟩)
  unfold refs; omega

theorem hasFld_upd_samefld {H : Addr → Option Cell} {p : Addr} {c c' : Cell}
    (hc : H p = some c) (hf : c'.fld = c.fld) (a q : Addr) :
    hasFld (upd H p (some c')) a q = hasFld H a q := by
  by_cases e : q = p
  · subst e; simp [hasFld, hc, hf]
  · simp [hasFld, upd_other _ _ e]

theorem rcOf_upd_none (H : Addr → Option Cell) (p a : Addr) :
    rcOf (upd H p none) a = if a = p then 0 else rcOf H a := by
  by_cases e : a = p
  · subst e; simp [rcOf]
  · simp [rcOf, upd_other _ _ e, e]

theorem rcOf_upd_some (H : Addr → Option Cell) (p a : Addr) (c : Cell) :
    rcOf (upd H p (some c)) a = if a = p then c.rc else rcOf H a := by
  by_cases e : a = p
  · subst e; simp [rcOf]
  · simp [rcOf, upd_other _ _ e, e]

/-! ## Release -/

/-- Releasing a count that the accounting no longer attributes to anyone
    (the caller removed the reference first) re-establishes `Inv`. -/
theorem release_ok {N Γ} {s : St} {a : Addr}
    (hctx : CtxOK N Γ s.R) (hb : ∀ a, s.next ≤ a → s.H a = none)
    (hpos : ∀ a c, s.H a = some c → 1 ≤ c.rc)
    (hrc : ∀ a', rcOf s.H a' = refs N s a' + (if a' = a then 1 else 0)) :
    ∃ s', release s a = some s' ∧ Inv N Γ s' ∧ s'.R = s.R ∧ s'.next = s.next ∧ s'.out = s.out := by
  have hra := hrc a
  rw [if_pos rfl] at hra
  obtain ⟨c, hc⟩ : ∃ c, s.H a = some c := by
    unfold rcOf at hra
    cases e : s.H a with
    | none => simp [e] at hra
    | some c => exact ⟨c, rfl⟩
  have ha : a < s.next := by
    apply Classical.byContradiction; intro hn
    rw [hb a (by omega)] at hc; cases hc
  have hca : c.rc = refs N s a + 1 := by simp [rcOf, hc] at hra; omega
  unfold release
  simp only [hc]
  by_cases hle : c.rc ≤ 1
  · rw [if_pos hle]
    refine ⟨_, rfl, ⟨hctx, ?_, ?_, ?_⟩, rfl, rfl, rfl⟩
    · intro a' h'
      show upd s.H a none a' = none
      by_cases e : a' = a
      · subst e; simp
      · rw [upd_other _ _ e]; exact hb a' h'
    · intro a' c' h'
      change upd s.H a none a' = some c' at h'
      by_cases e : a' = a
      · subst e; simp at h'
      · rw [upd_other _ _ e] at h'; exact hpos a' c' h'
    · intro a'
      show rcOf (upd s.H a none) a' =
        owners N s.R a' + fields (upd s.H a none) s.next a' + (c.fld.toList ++ s.pend).count a'
      have h1 := hrc a'
      have hf := fields_upd ha s.H none a'
      have hcnt := count_toList_append c.fld s.pend a'
      have e1 : hasFld (upd s.H a none) a' a = false := by simp [hasFld]
      have e2 : hasFld s.H a' a = decide (c.fld = some a') := by simp [hasFld, hc]
      rw [e1, e2] at hf
      simp only [decide_eq_true_eq, Bool.false_eq_true, if_false, Nat.add_zero] at hf
      rw [hcnt, rcOf_upd_none]
      unfold refs at h1 hca
      by_cases e : a' = a
      · subst e; rw [if_pos rfl] at h1; rw [if_pos rfl]; omega
      · rw [if_neg e] at h1; rw [if_neg e]; omega
  · rw [if_neg hle]
    refine ⟨_, rfl, ⟨hctx, ?_, ?_, ?_⟩, rfl, rfl, rfl⟩
    · intro a' h'
      change s.next ≤ a' at h'
      show upd s.H a _ a' = none
      have e : a' ≠ a := by omega
      rw [upd_other _ _ e]; exact hb a' h'
    · intro a' c' h'
      change upd s.H a (some { c with rc := c.rc - 1 }) a' = some c' at h'
      by_cases e : a' = a
      · subst e; simp at h'; subst h'; simp; omega
      · rw [upd_other _ _ e] at h'; exact hpos a' c' h'
    · intro a'
      show rcOf (upd s.H a _) a' =
        owners N s.R a' + fields (upd s.H a (some { c with rc := c.rc - 1 })) s.next a' + s.pend.count a'
      have hf : fields (upd s.H a (some { c with rc := c.rc - 1 })) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q _ => hasFld_upd_samefld (c' := { c with rc := c.rc - 1 }) hc rfl a' q)
      have h1 := hrc a'
      rw [hf, rcOf_upd_some]
      unfold refs at h1 hca
      by_cases e : a' = a
      · subst e; simp; omega
      · simp [e] at h1 ⊢; omega

/-! ## Preservation -/

/-- Good configurations: well-typed continuation + ownership invariant, or a
    defined abort. `err` is never good. The final context `Γf` is fixed. -/
def Good (N : Nat) (Γf : Ctx) : Conf → Prop
  | .run s k => ∃ Γ, WT N Γ k Γf ∧ Inv N Γ s
  | .abort => True
  | .err => False

theorem Inv.slot {N Γ s} (h : Inv N Γ s) {x : Var} (hx : Γ x ≠ none) :
    ∃ a β c, s.R x = some (a, β) ∧ s.H a = some c := by
  cases hg : Γ x with
  | none => exact absurd hg hx
  | some t =>
    cases t with
    | own =>
      obtain ⟨a, ha⟩ := h.ctx.ctxOwn x hg
      obtain ⟨c, hc⟩ := h.live_owner ha
      exact ⟨a, true, c, ha, hc⟩
    | bor l =>
      obtain ⟨a, h1, _, h3⟩ := h.ctx.ctxBor x l hg
      obtain ⟨c, hc⟩ := h.live_owner h3
      exact ⟨a, false, c, h1, hc⟩

theorem ind_some_pair (a a' : Addr) (β β' : Bool) :
    (if some (a, β) = some (a', β') then 1 else 0) = (if a = a' ∧ β = β' then 1 else 0) := by
  by_cases h1 : a = a' <;> by_cases h2 : β = β' <;> simp [h1, h2]

theorem upd_none_at {α β : Type} [DecidableEq α] {f : α → Option β} {x y : α} (h : f y = none) :
    upd f x none y = none := by
  unfold upd; split <;> simp_all

/-- Retaining a live cell `a` while binding a fresh owning local `y`. -/
theorem inv_retain {N Γ s} (hI : Inv N Γ s) {y : Var} (hy : y < N) (hΓy : Γ y = none)
    {a : Addr} {c : Cell} (hc : s.H a = some c) :
    Inv N (upd Γ y (some .own))
      { s with H := upd s.H a (some { c with rc := c.rc + 1 }), R := upd s.R y (some (a, true)) } := by
  have hRy := hI.ctx.ctxNone y hΓy
  have ha := hI.lt_next hc
  refine ⟨hI.ctx.upd_own hy (noBor_of_not_own hI.ctx (by simp [hΓy])) a, ?_, ?_, ?_⟩
  · intro a' h'
    change s.next ≤ a' at h'
    show upd s.H a _ a' = none
    rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
  · intro a' c' h'
    change upd s.H a _ a' = some c' at h'
    by_cases e : a' = a
    · subst e; simp at h'; subst h'; simp
    · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
  · intro a'
    show rcOf (upd s.H a (some { c with rc := c.rc + 1 })) a' =
      owners N (upd s.R y (some (a, true))) a' +
        fields (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' + s.pend.count a'
    have hf : fields (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' = fields s.H s.next a' :=
      fields_congr (fun q _ => hasFld_upd_samefld (c' := { c with rc := c.rc + 1 }) hc rfl a' q)
    have ho := owners_upd hy s.R (some (a, true)) a'
    rw [hRy, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    rw [hf, rcOf_upd_some]
    unfold refs at h1
    by_cases e : a' = a
    · subst e; simp [rcOf, hc] at ho h1 ⊢; omega
    · simp [e, Ne.symm e] at ho ⊢; omega

theorem exec_good {N Γ Γf s i k} (hk : WT N Γ (i :: k) Γf) (hI : Inv N Γ s) :
    Good N Γf (exec s i k) := by
  cases hk with
  | alloc hx hΓx hk =>
    rename_i x n
    have hnb := noBor_of_not_own hI.ctx (x := x) (by simp [hΓx])
    have hRx := hI.ctx.ctxNone x hΓx
    refine ⟨_, hk, hI.ctx.upd_own hx hnb s.next, ?_, ?_, ?_⟩
    · intro a h
      change s.next + 1 ≤ a at h
      show upd s.H s.next _ a = none
      rw [upd_other _ _ (by omega)]; exact hI.heapBnd a (by omega)
    · intro a c h
      change upd s.H s.next _ a = some c at h
      by_cases e : a = s.next
      · subst e; simp at h; subst h; simp
      · rw [upd_other _ _ e] at h; exact hI.rcPos a c h
    · intro a'
      show rcOf (upd s.H s.next (some ⟨1, n, none⟩)) a' =
        owners N (upd s.R x (some (s.next, true))) a' +
          fields (upd s.H s.next (some ⟨1, n, none⟩)) (s.next + 1) a' + s.pend.count a'
      have ho := owners_upd hx s.R (some (s.next, true)) a'
      rw [hRx, ind_some_pair] at ho
      have hfs := fields_succ (upd s.H s.next (some ⟨1, n, none⟩)) s.next a'
      have hf0 : hasFld (upd s.H s.next (some ⟨1, n, none⟩)) a' s.next = false := by simp [hasFld]
      have hfc : fields (upd s.H s.next (some ⟨1, n, none⟩)) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q hq => by simp [hasFld, upd_other _ _ (show q ≠ s.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hI.rcEq a'
      rw [rcOf_upd_some, hfs]
      unfold refs at h1
      by_cases e : a' = s.next
      · subst e
        have h0 : rcOf s.H s.next = 0 := by simp [rcOf, hI.heapBnd s.next (Nat.le_refl _)]
        simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
  | dup hy hΓy hΓx hk =>
    rename_i x y
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, hRx, hc]
    exact ⟨_, hk, inv_retain hI hy hΓy hc⟩
  | mov hy hΓy hΓx hnb hk =>
    rename_i x y
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [exec, hRx]
    have hxN := hI.ctx.lt hRx
    have ctx1 := hI.ctx.upd_none hnb
    have hΓ1y : upd Γ x none y = none := upd_none_at hΓy
    have hRy := hI.ctx.ctxNone y hΓy
    have hR1y : upd s.R x none y = none := upd_none_at hRy
    refine ⟨_, hk, ctx1.upd_own hy (noBor_of_not_own ctx1 (by simp [hΓ1y])) a,
      hI.heapBnd, hI.rcPos, ?_⟩
    intro a'
    show rcOf s.H a' = owners N (upd (upd s.R x none) y (some (a, true))) a' +
      fields s.H s.next a' + s.pend.count a'
    have ho1 := owners_upd hxN s.R none a'
    have ho2 := owners_upd hy (upd s.R x none) (some (a, true)) a'
    rw [hRx, ind_some_pair] at ho1
    rw [hR1y, ind_some_pair] at ho2
    have h1 := hI.rcEq a'
    unfold refs at h1
    by_cases e : a = a'
    · subst e; simp at ho1 ho2; omega
    · simp [e] at ho1 ho2; omega
  | drop hΓx hnb hk =>
    rename_i x
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    have hxN := hI.ctx.lt hRx
    have ho := owners_upd hxN s.R none
    obtain ⟨s', hrel, hI', _⟩ := release_ok (N := N) (Γ := upd Γ x none)
      (s := { s with R := upd s.R x none }) (a := a)
      (hI.ctx.upd_none hnb) hI.heapBnd hI.rcPos (by
        intro a'
        have h1 := hI.rcEq a'
        have ho' := ho a'
        rw [hRx, ind_some_pair] at ho'
        show rcOf s.H a' = owners N (upd s.R x none) a' + fields s.H s.next a' + s.pend.count a' +
          (if a' = a then 1 else 0)
        unfold refs at h1
        by_cases e : a' = a
        · subst e; simp at ho' ⊢; omega
        · simp [e, Ne.symm e] at ho' ⊢; omega)
    simp only [exec, hRx, hrel]
    exact ⟨_, hk, hI'⟩
  | borrow hb hΓb hΓx hk =>
    rename_i b x
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [exec, hRx]
    have hRb := hI.ctx.ctxNone b hΓb
    have hxb : x ≠ b := by intro e; subst e; rw [hΓb] at hΓx; cases hΓx
    refine ⟨_, hk, hI.ctx.upd_bor hb (noBor_of_not_own hI.ctx (by simp [hΓb])) hxb hΓx hRx,
      hI.heapBnd, hI.rcPos, ?_⟩
    intro a'
    show rcOf s.H a' = owners N (upd s.R b (some (a, false))) a' + fields s.H s.next a' + s.pend.count a'
    have ho := owners_upd hb s.R (some (a, false)) a'
    rw [hRb, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    unfold refs at h1
    simp at ho; omega
  | endb hΓb hk =>
    rename_i b l
    obtain ⟨a, hRb, _, _⟩ := hI.ctx.ctxBor b l hΓb
    simp only [exec, hRb]
    have hbN := hI.ctx.lt hRb
    refine ⟨_, hk, hI.ctx.upd_none (noBor_of_not_own hI.ctx (by simp [hΓb])),
      hI.heapBnd, hI.rcPos, ?_⟩
    intro a'
    show rcOf s.H a' = owners N (upd s.R b none) a' + fields s.H s.next a' + s.pend.count a'
    have ho := owners_upd hbN s.R none a'
    rw [hRb, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    unfold refs at h1
    simp at ho; omega
  | print hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, hRx, hc]
    exact ⟨_, hk, hI.ctx, hI.heapBnd, hI.rcPos, hI.rcEq⟩
  | @write _ _ x n _ hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    simp only [exec, hRx, hc]
    have ha := hI.lt_next hc
    refine ⟨_, hk, hI.ctx, ?_, ?_, ?_⟩
    · intro a' h'
      change s.next ≤ a' at h'
      show upd s.H a _ a' = none
      rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
    · intro a' c' h'
      change upd s.H a _ a' = some c' at h'
      by_cases e : a' = a
      · subst e; simp at h'; subst h'; simpa using hI.rcPos _ _ hc
      · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
    · intro a'
      show rcOf (upd s.H a (some { c with val := n })) a' =
        owners N s.R a' + fields (upd s.H a (some { c with val := n })) s.next a' + s.pend.count a'
      have hf : fields (upd s.H a (some { c with val := n })) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q _ => hasFld_upd_samefld (c' := { c with val := n }) hc rfl a' q)
      have h1 := hI.rcEq a'
      rw [hf, rcOf_upd_some]
      unfold refs at h1
      by_cases e : a' = a
      · subst e; simp [rcOf, hc] at h1 ⊢; omega
      · simp [e] at h1 ⊢; omega
  | @store _ _ x y _ hΓx _ hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    simp only [exec, hRx, hRy, hc]
    have ha := hI.lt_next hc
    have hyN := hI.ctx.lt hRy
    refine ⟨_, hk, hI.ctx.upd_none hnby, ?_, ?_, ?_⟩
    · intro a' h'
      change s.next ≤ a' at h'
      show upd s.H a _ a' = none
      rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
    · intro a' c' h'
      change upd s.H a _ a' = some c' at h'
      by_cases e : a' = a
      · subst e; simp at h'; subst h'; simpa using hI.rcPos _ _ hc
      · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
    · intro a'
      show rcOf (upd s.H a (some { c with fld := some b })) a' =
        owners N (upd s.R y none) a' + fields (upd s.H a (some { c with fld := some b })) s.next a' +
          (c.fld.toList ++ s.pend).count a'
      have ho := owners_upd hyN s.R none a'
      rw [hRy, ind_some_pair] at ho
      have hf := fields_upd ha s.H (some { c with fld := some b }) a'
      have e1 : hasFld s.H a' a = decide (c.fld = some a') := by simp [hasFld, hc]
      have e2 : hasFld (upd s.H a (some { c with fld := some b })) a' a = decide (b = a') := by
        simp [hasFld]
      rw [e1, e2] at hf
      simp only [decide_eq_true_eq] at hf
      have hcnt := count_toList_append c.fld s.pend a'
      have h1 := hI.rcEq a'
      rw [hcnt, rcOf_upd_some]
      unfold refs at h1
      by_cases e : a' = a
      · subst e
        simp only [if_pos rfl]
        simp [rcOf, hc] at h1
        by_cases eb : b = a' <;> simp [eb] at ho hf ⊢ <;> omega
      · rw [if_neg e]
        by_cases eb : b = a' <;> simp [eb] at ho hf ⊢ <;> omega
  | load hy hΓy hΓx hk =>
    rename_i x y
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    cases hfl : c.fld with
    | none => simp only [exec, hRx, hc, hfl]; trivial
    | some b =>
      obtain ⟨cb, hcb⟩ := hI.live_fld hc hfl
      simp only [exec, hRx, hc, hfl, hcb]
      exact ⟨_, hk, inv_retain hI hy hΓy hcb⟩
  | ite hΓx h1 h2 hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, hRx, hc]
    split
    · exact ⟨_, WT.append h1 hk, hI⟩
    · exact ⟨_, WT.append h2 hk, hI⟩
  | loop hΓx hb hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, hRx, hc]
    split
    · exact ⟨_, WT.append hb (WT.loop hΓx hb hk), hI⟩
    · exact ⟨_, hk, hI⟩

theorem good_step {N Γf c} (h : Good N Γf c) : Good N Γf (step c) := by
  cases c with
  | err => exact h
  | abort => trivial
  | run s k =>
    obtain ⟨Γ, hk, hI⟩ := h
    cases hp : s.pend with
    | cons a ps =>
      obtain ⟨s', hrel, hI', _⟩ := release_ok (N := N) (Γ := Γ)
        (s := { s with pend := ps }) (a := a) hI.ctx hI.heapBnd hI.rcPos (by
          intro a'
          have h1 := hI.rcEq a'
          unfold refs at h1 ⊢
          rw [hp] at h1
          simp only [List.count_cons, beq_iff_eq] at h1
          show rcOf s.H a' = owners N s.R a' + fields s.H s.next a' + ps.count a' +
            (if a' = a then 1 else 0)
          by_cases e : a' = a
          · subst e; simp at h1 ⊢; omega
          · simp [Ne.symm e, e] at h1 ⊢; omega)
      simp only [step, hp, hrel]
      exact ⟨_, hk, hI'⟩
    | nil =>
      cases k with
      | nil => simp only [step, hp]; exact ⟨_, hk, hI⟩
      | cons i k' => simp only [step, hp]; exact exec_good hk hI

/-! ## Main theorems -/

theorem good_init {N Γf P} (hP : WT N Ctx.empty P Γf) : Good N Γf (Conf.init P) := by
  refine ⟨Ctx.empty, hP, ⟨?_, ?_, ?_, ?_⟩, ?_, ?_, ?_⟩
  · intro x _; rfl
  · intro x _; rfl
  · intro x hx; cases hx
  · intro b l hb; cases hb
  · intro a _; rfl
  · intro a c h; cases h
  · intro a
    simp [rcOf, refs, owners, fields, St.init, hasFld]

theorem good_stepN {N Γf} : ∀ (n : Nat) {c : Conf}, Good N Γf c → Good N Γf (stepN n c)
  | 0, _, h => h
  | n + 1, _, h => good_stepN n (good_step h)

/-- **INV-1 / THM-1 (no use-after-free, no double free).** A program accepted
    by the ownership judgment never reaches a memory error, after any number of
    steps. (`err` is exactly a read/write/retain/release of a freed address.) -/
theorem no_memory_error {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hP : WT N Ctx.empty P Γf) (n : Nat) : stepN n (Conf.init P) ≠ Conf.err := by
  intro h
  have := good_stepN n (good_init hP)
  rw [h] at this
  exact this

/-- **Reference-count invariant.** In every reachable state of a well-typed
    program, every live cell's count equals the number of owning references to
    it (owning locals + live heap fields + in-flight drop-glue releases), and
    every local — owning or borrowed — points at a live cell. -/
theorem rc_invariant {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hP : WT N Ctx.empty P Γf) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN n (Conf.init P) = Conf.run s k) :
    (∀ a c, s.H a = some c → c.rc = refs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) := by
  have hg := good_stepN n (good_init hP)
  rw [h] at hg
  obtain ⟨Γ, _, hI⟩ := hg
  refine ⟨fun a c hc => ⟨?_, hI.rcPos a c hc⟩, fun x a β hx => hI.live_slot hx⟩
  have := hI.rcEq a
  simp [rcOf, hc] at this
  exact this

/-- **INV-2 (leaks only through the heap).** If a well-typed program drops all
    its locals (final context empty) and runs to normal completion, every cell
    still allocated is owned by a field of another allocated cell. With no
    heap fields this means the heap is empty (see `no_leak_without_fields`);
    in general the survivors are exactly the cells kept alive by stored
    references, i.e. reference structures with no root (cycles, INV-2′). -/
theorem leak_only_via_fields {N : Nat} {P : List Stmt}
    (hP : WT N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c → ∃ p cp, s.H p = some cp ∧ cp.fld = some a := by
  have hg := good_stepN n (good_init hP)
  rw [h] at hg
  obtain ⟨Γ, hk, hI⟩ := hg
  rw [hfin.1] at hk
  cases hk
  intro a c hc
  have hrc := hI.rcEq a
  have hpos := hI.rcPos a c hc
  have ho : owners N s.R a = 0 := by
    unfold owners
    rw [List.countP_eq_zero]
    intro x _ hx
    simp [hI.ctx.ctxNone x rfl] at hx
  simp [rcOf, hc, refs, ho, hfin.2] at hrc
  have : 0 < fields s.H s.next a := by omega
  obtain ⟨p, _, hp⟩ := List.countP_pos_iff.mp this
  exact hasFld_iff.mp hp |>.elim fun cp h => ⟨p, cp, h.1, h.2⟩

theorem no_leak_without_fields {N : Nat} {P : List Stmt}
    (hP : WT N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = [])
    (hnf : ∀ p cp, s.H p = some cp → cp.fld = none) : ∀ a, s.H a = none := by
  intro a
  cases hc : s.H a with
  | none => rfl
  | some c =>
    obtain ⟨p, cp, hp, hf⟩ := leak_only_via_fields hP n h hfin a c hc
    rw [hnf p cp hp] at hf; cases hf

end Tauraro
