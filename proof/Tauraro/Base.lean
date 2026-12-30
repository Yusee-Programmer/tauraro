/-
  Base lemmas for INV-1 and the reference-count invariant: context updates,
  weakening at joins (drop flags), liveness, `release_ok`, and the `Good`
  predicate (well-typed continuation + `Inv` + well-typed suspended frames).
-/
import Tauraro.Count

namespace Tauraro

/-! ## Context lemmas -/

theorem noBor_of_not_own {N Γ R} (h : CtxOK N Γ R) {x : Var} (hx : Γ x ≠ some .own) :
    NoBor Γ x := by
  intro y; constructor
  · intro hy; obtain ⟨_, _, hl, _⟩ := h.ctxBor y x hy; exact hx hl
  · intro hy; obtain ⟨_, _, hl, _, _⟩ := h.ctxMBor y x hy; exact hx hl

theorem CtxOK.lt {N Γ R} (h : CtxOK N Γ R) {x : Var} {p} (hx : R x = some p) : x < N := by
  apply Classical.byContradiction; intro hn
  have := h.ctxNone x (h.bnd x (by omega))
  rw [this] at hx; cases hx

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
      have hl : l ≠ x := fun e' => (hnb y).1 (e' ▸ hy)
      exact ⟨a, h1, by rw [upd_other _ _ hl]; exact h2, by rw [upd_other _ _ hl]; exact h3⟩
  ctxMBor y l hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a, h1, h2, h3, hex⟩ := h.ctxMBor y l hy
      have hl : l ≠ x := fun e' => (hnb y).2 (e' ▸ hy)
      refine ⟨a, h1, by rw [upd_other _ _ hl]; exact h2, by rw [upd_other _ _ hl]; exact h3, ?_⟩
      intro z hz
      by_cases ez : z = x
      · subst ez; simp
      · rw [upd_other _ _ ez]; exact hex z hz
  ctxMay y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxMay y hy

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
      have hl : l ≠ x := fun e' => (hnb y).1 (e' ▸ hy)
      exact ⟨a', h1, by rw [upd_other _ _ hl]; exact h2, by rw [upd_other _ _ hl]; exact h3⟩
  ctxMBor y l hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a', h1, h2, h3, hex⟩ := h.ctxMBor y l hy
      have hl : l ≠ x := fun e' => (hnb y).2 (e' ▸ hy)
      refine ⟨a', h1, by rw [upd_other _ _ hl]; exact h2, by rw [upd_other _ _ hl]; exact h3, ?_⟩
      intro z hz
      by_cases ez : z = x
      · subst ez; simp
      · rw [upd_other _ _ ez]; exact hex z hz
  ctxMay y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxMay y hy

theorem CtxOK.upd_bor {N Γ R} (h : CtxOK N Γ R) {x l : Var} (hx : x < N) (hnb : NoBor Γ x)
    (hnm : NoMutBor Γ l) (hlx : l ≠ x) {a : Addr} (hl : Γ l = some .own) (hla : R l = some (a, true)) :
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
      have hl' : l' ≠ x := fun e' => (hnb y).1 (e' ▸ hy)
      exact ⟨a', h1, by rw [upd_other _ _ hl']; exact h2, by rw [upd_other _ _ hl']; exact h3⟩
  ctxMBor y l' hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a', h1, h2, h3, hex⟩ := h.ctxMBor y l' hy
      have hl' : l' ≠ x := fun e' => (hnb y).2 (e' ▸ hy)
      refine ⟨a', h1, by rw [upd_other _ _ hl']; exact h2, by rw [upd_other _ _ hl']; exact h3, ?_⟩
      intro z hz
      by_cases ez : z = x
      · subst ez; simp
        intro heq; subst heq; exact hnm y hy
      · rw [upd_other _ _ ez]; exact hex z hz
  ctxMay y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxMay y hy

theorem CtxOK.upd_mbor {N Γ R} (h : CtxOK N Γ R) {x l : Var} (hx : x < N) (hnb : NoBor Γ x)
    (hnbl : NoBor Γ l) (hlx : l ≠ x) {a : Addr} (hl : Γ l = some .own) (hla : R l = some (a, true)) :
    CtxOK N (upd Γ x (some (.mbor l))) (upd R x (some (a, false))) where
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
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a', h1, h2, h3⟩ := h.ctxBor y l' hy
      have hl' : l' ≠ x := fun e' => (hnb y).1 (e' ▸ hy)
      exact ⟨a', h1, by rw [upd_other _ _ hl']; exact h2, by rw [upd_other _ _ hl']; exact h3⟩
  ctxMBor y l' hy := by
    by_cases e : y = x
    · subst e
      simp at hy; subst hy
      refine ⟨a, by simp, by rw [upd_other _ _ hlx]; exact hl, by rw [upd_other _ _ hlx]; exact hla, ?_⟩
      intro z hz; rw [upd_other _ _ hz]; exact hnbl z
    · rw [upd_other _ _ e] at hy ⊢
      obtain ⟨a', h1, h2, h3, hex⟩ := h.ctxMBor y l' hy
      have hl' : l' ≠ x := fun e' => (hnb y).2 (e' ▸ hy)
      refine ⟨a', h1, by rw [upd_other _ _ hl']; exact h2, by rw [upd_other _ _ hl']; exact h3, ?_⟩
      intro z hz
      by_cases ez : z = x
      · subst ez; simp
        intro heq; subst heq; exact (hnbl y).2 hy
      · rw [upd_other _ _ ez]; exact hex z hz
  ctxMay y hy := by
    by_cases e : y = x
    · simp [e] at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxMay y hy

theorem ParOK.upd {N Γ R stk} (h : ParOK N Γ R stk) {x : Var} {v : Option Ty}
    (hv : v ≠ some .par) (w : Option Slot) : ParOK N (upd Γ x v) (upd R x w) stk := by
  intro y hy
  by_cases e : y = x
  · subst e; simp at hy; exact absurd hy hv
  · rw [upd_other _ _ e] at hy ⊢; exact h y hy

/-- Weakening at a join (drop flags): definite facts may become `may`. -/
theorem CtxOK.sub {N Γ Γ2 R} (h : CtxOK N Γ R) (hs : Sub Γ Γ2) (hm : MayOK N Γ2) :
    CtxOK N Γ2 R where
  bnd x hx := by
    rcases hs x with e | ⟨e, _⟩
    · rw [← e]; exact h.bnd x hx
    · have := (hm x e).1; omega
  ctxNone x hx := by
    rcases hs x with e | ⟨e, _⟩
    · exact h.ctxNone x (e.trans hx)
    · rw [hx] at e; cases e
  ctxOwn x hx := by
    rcases hs x with e | ⟨e, _⟩
    · exact h.ctxOwn x (e.trans hx)
    · rw [hx] at e; cases e
  ctxBor b l hb := by
    rcases hs b with e | ⟨e, _⟩
    · obtain ⟨a, h1, h2, h3⟩ := h.ctxBor b l (e.trans hb)
      refine ⟨a, h1, ?_, h3⟩
      rcases hs l with e' | ⟨e', _⟩
      · rw [← e']; exact h2
      · exact absurd hb ((hm l e').2 b).1
    · rw [hb] at e; cases e
  ctxMBor b l hb := by
    rcases hs b with e | ⟨e, _⟩
    · obtain ⟨a, h1, h2, h3, hex⟩ := h.ctxMBor b l (e.trans hb)
      refine ⟨a, h1, ?_, h3, ?_⟩
      · rcases hs l with e' | ⟨e', _⟩
        · rw [← e']; exact h2
        · exact absurd hb ((hm l e').2 b).2
      · intro z hz
        rcases hs z with ez | ⟨ez, _⟩
        · rw [← ez]; exact hex z hz
        · rw [ez]; simp
    · rw [hb] at e; cases e
  ctxMay x hx := by
    rcases hs x with e | ⟨_, e | e⟩
    · exact h.ctxMay x (e.trans hx)
    · exact Or.inl (h.ctxNone x e)
    · exact Or.inr (h.ctxOwn x e)

theorem ParOK.sub {N Γ Γ2 R stk} (h : ParOK N Γ R stk) (hs : Sub Γ Γ2) : ParOK N Γ2 R stk := by
  intro x hx
  rcases hs x with e | ⟨e, _⟩
  · exact h x (e.trans hx)
  · rw [hx] at e; cases e

theorem Sub.refl (Γ : Ctx) : Sub Γ Γ := fun _ => Or.inl rfl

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

theorem Inv.live_stk {N Γ s} (h : Inv N Γ s) {a : Addr} (hs : 1 ≤ stkOwners N s.stk a) :
    ∃ c, s.H a = some c := by
  apply h.live_of_refs
  unfold refs; omega

/-- Any bound local (owner or borrow) of the running frame points at a live cell. -/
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
      | mbor l =>
        obtain ⟨a', h1, _, h3, _⟩ := h.ctx.ctxMBor x l hg
        rw [h1] at hx; cases hx
        exact h.live_owner h3
      | par =>
        obtain ⟨a', h1, h2⟩ := h.par x hg
        rw [h1] at hx; cases hx
        exact h.live_stk h2
      | may =>
        rcases h.ctx.ctxMay x hg with h1 | ⟨a', h1⟩ <;> rw [h1] at hx <;> cases hx

theorem Inv.lt_next {N Γ s} (h : Inv N Γ s) {a : Addr} {c : Cell} (hc : s.H a = some c) :
    a < s.next := by
  apply Classical.byContradiction; intro hn
  rw [h.heapBnd a (by omega)] at hc; cases hc

theorem Inv.live_fld {N Γ s} (h : Inv N Γ s) {p b : Addr} {c : Cell}
    (hc : s.H p = some c) (hf : c.fld = some b) : ∃ cb, s.H b = some cb := by
  apply h.live_of_refs
  have hcr := cellRefs_pos_of_fld hf
  have := fields_pos (H := s.H) (a := b) (h.lt_next hc) (by simp [fldCount, hc]; exact hcr)
  unfold refs; omega

theorem Inv.live_elem {N Γ s} (h : Inv N Γ s) {p b : Addr} {c : Cell}
    (hc : s.H p = some c) (hm : b ∈ c.elems) : ∃ cb, s.H b = some cb := by
  apply h.live_of_refs
  have hcr := cellRefs_pos_of_mem hm
  have := fields_pos (H := s.H) (a := b) (h.lt_next hc) (by simp [fldCount, hc]; exact hcr)
  unfold refs; omega

theorem Inv.live_entry {N Γ s} (h : Inv N Γ s) {p b : Addr} {c : Cell}
    (hc : s.H p = some c) (hm : b ∈ entryAddrs c.entries) : ∃ cb, s.H b = some cb := by
  apply h.live_of_refs
  have hcr := cellRefs_pos_of_entry hm
  have := fields_pos (H := s.H) (a := b) (h.lt_next hc) (by simp [fldCount, hc]; exact hcr)
  unfold refs; omega

theorem Inv.live_set {N Γ s} (h : Inv N Γ s) {p b : Addr} {c : Cell}
    (hc : s.H p = some c) (hm : b ∈ setAddrs c.setElems) : ∃ cb, s.H b = some cb := by
  apply h.live_of_refs
  have hcr := cellRefs_pos_of_set hm
  have := fields_pos (H := s.H) (a := b) (h.lt_next hc) (by simp [fldCount, hc]; exact hcr)
  unfold refs; omega

theorem fldCount_upd_same {H : Addr → Option Cell} {p : Addr} {c c' : Cell}
    (hc : H p = some c) (hf : c'.fld = c.fld) (he : c'.elems = c.elems)
    (hde : c'.entries = c.entries) (hse : c'.setElems = c.setElems) (a q : Addr) :
    fldCount (upd H p (some c')) a q = fldCount H a q := by
  by_cases e : q = p
  · subst e; simp [fldCount, hc, cellRefs, hf, he, hde, hse]
  · simp [fldCount, upd_other _ _ e]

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

theorem nomark {s : St} (hp : s.pend = []) {a : Addr} (h : (a, false) ∈ s.pend) : False := by
  rw [hp] at h; cases h

/-! ## Release -/

/-- Releasing a count that the accounting no longer attributes to anyone
    (the caller removed the reference first) re-establishes `Inv`. -/
theorem release_ok {N Γ} {s : St} {a : Addr}
    (hctx : CtxOK N Γ s.R) (hpar : ParOK N Γ s.R s.stk) (hb : ∀ a, s.next ≤ a → s.H a = none)
    (hpos : ∀ a c, s.H a = some c → 1 ≤ c.rc)
    (hrc : ∀ a', rcOf s.H a' = refs N s a' + (if a' = a then 1 else 0))
    (hmark : ∀ a, (a, false) ∈ s.pend → 1 ≤ owners N s.R a + stkOwners N s.stk a) :
    ∃ s', release s a = some s' ∧ Inv N Γ s' ∧ s'.R = s.R ∧ s'.stk = s.stk ∧
      s'.next = s.next ∧ s'.out = s.out := by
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
    refine ⟨_, rfl, ⟨hctx, hpar, ?_, ?_, ?_, ?_⟩, rfl, rfl, rfl, rfl⟩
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
        owners N s.R a' + stkOwners N s.stk a' + fields (upd s.H a none) s.next a' +
          (gluePend c ++ s.pend).count (a', true)
      have h1 := hrc a'
      have hf := fields_upd ha s.H none a'
      have hcnt := count_gluePend_true c s.pend a'
      have e1 : fldCount (upd s.H a none) a' a = 0 := by simp [fldCount]
      have e2 : fldCount s.H a' a = cellRefs c a' := by simp [fldCount, hc]
      rw [e1, e2] at hf
      rw [hcnt, rcOf_upd_none]
      unfold refs at h1 hca
      by_cases e : a' = a
      · subst e; rw [if_pos rfl] at h1; rw [if_pos rfl]; omega
      · rw [if_neg e] at h1; rw [if_neg e]; omega
    · intro a' h'
      exact hmark a' (mem_gluePend_false.mp h')
  · rw [if_neg hle]
    refine ⟨_, rfl, ⟨hctx, hpar, ?_, ?_, ?_, hmark⟩, rfl, rfl, rfl, rfl⟩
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
        owners N s.R a' + stkOwners N s.stk a' +
          fields (upd s.H a (some { c with rc := c.rc - 1 })) s.next a' + s.pend.count (a', true)
      have hf : fields (upd s.H a (some { c with rc := c.rc - 1 })) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q _ => fldCount_upd_same (c' := { c with rc := c.rc - 1 }) hc rfl rfl rfl rfl a' q)
      have h1 := hrc a'
      rw [hf, rcOf_upd_some]
      unfold refs at h1 hca
      by_cases e : a' = a
      · subst e; simp; omega
      · simp [e] at h1 ⊢; omega

/-! ## Good configurations -/

/-- Good configurations: well-typed continuation (under the stack `L` of the
    enclosing loops of the running frame) + ownership invariant + well-typed
    suspended frames, or a defined abort. `err` is never good. The final
    context `Γf` of the program is fixed. -/
def Good (F : FnTab) (N : Nat) (Γf : Ctx) : Conf → Prop
  | .run s k => ∃ L Γ Γe, KT F N L Γ k Γe ∧ tgt Γf s.stk Γe ∧ Inv N Γ s ∧ FramesOK F N Γf s.stk
  | .abort => True
  | .err => False

theorem Inv.slot {N Γ s} (h : Inv N Γ s) {x : Var} (hx : Usable Γ x) :
    ∃ a β c, s.R x = some (a, β) ∧ s.H a = some c := by
  cases hg : Γ x with
  | none => exact absurd hg hx.1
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
    | mbor l =>
      obtain ⟨a, h1, _, h3, _⟩ := h.ctx.ctxMBor x l hg
      obtain ⟨c, hc⟩ := h.live_owner h3
      exact ⟨a, false, c, h1, hc⟩
    | par =>
      obtain ⟨a, h1, h2⟩ := h.par x hg
      obtain ⟨c, hc⟩ := h.live_stk h2
      exact ⟨a, false, c, h1, hc⟩
    | may => exact absurd hg hx.2.1

theorem Inv.sub {N Γ Γ2 s} (h : Inv N Γ s) (hs : Sub Γ Γ2) (hm : MayOK N Γ2) : Inv N Γ2 s :=
  ⟨h.ctx.sub hs hm, h.par.sub hs, h.heapBnd, h.rcPos, h.rcEq, h.mark⟩

theorem ind_some_pair (a a' : Addr) (β β' : Bool) :
    (if some (a, β) = some (a', β') then 1 else 0) = (if a = a' ∧ β = β' then 1 else 0) := by
  by_cases h1 : a = a' <;> by_cases h2 : β = β' <;> simp [h1, h2]

theorem upd_none_at {α β : Type} [DecidableEq α] {f : α → Option β} {x y : α} (h : f y = none) :
    upd f x none y = none := by
  unfold upd; split <;> simp_all

theorem upd_none_self {α β : Type} [DecidableEq α] {f : α → Option β} {x : α} (h : f x = none) :
    upd f x none = f := by
  funext y; unfold upd; split <;> simp_all

/-- Retaining a live cell `a` while binding a fresh owning local `y`. -/
theorem inv_retain {N Γ s} (hI : Inv N Γ s) (hp : s.pend = []) {y : Var} (hy : y < N)
    (hΓy : Γ y = none) {a : Addr} {c : Cell} (hc : s.H a = some c) :
    Inv N (upd Γ y (some .own))
      { s with H := upd s.H a (some { c with rc := c.rc + 1 }), R := upd s.R y (some (a, true)) } := by
  have hRy := hI.ctx.ctxNone y hΓy
  have ha := hI.lt_next hc
  refine ⟨hI.ctx.upd_own hy (noBor_of_not_own hI.ctx (by simp [hΓy])) a,
    hI.par.upd (by simp) _, ?_, ?_, ?_, fun _ h => (nomark hp h).elim⟩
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
      owners N (upd s.R y (some (a, true))) a' + stkOwners N s.stk a' +
        fields (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' + s.pend.count (a', true)
    have hf : fields (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' = fields s.H s.next a' :=
      fields_congr (fun q _ => fldCount_upd_same (c' := { c with rc := c.rc + 1 }) hc rfl rfl rfl rfl a' q)
    have ho := owners_upd hy s.R (some (a, true)) a'
    rw [hRy, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    rw [hf, rcOf_upd_some]
    unfold refs at h1
    by_cases e : a' = a
    · subst e; simp [rcOf, hc] at ho h1 ⊢; omega
    · simp [e, Ne.symm e] at ho ⊢; omega

/-- Clearing locals of a frame (the frame after their flag-guarded releases). -/
def clrR (R : Var → Option Slot) : List Var → Var → Option Slot
  | [] => R
  | d :: ds => clrR (upd R d none) ds

theorem clr_noBorrows {Γ : Ctx} (h : ∀ y l, Γ y ≠ some (.bor l)) :
    ∀ (ds : List Var) y l, clr Γ ds y ≠ some (.bor l) := by
  intro ds
  induction ds generalizing Γ with
  | nil => exact h
  | cons d ds ih =>
    apply ih
    intro y l; unfold upd; split
    · simp
    · exact h y l

/-- The context and the frame after clearing `ds` (no live local borrow) agree. -/
theorem CtxOK.clr {N Γ R} (h : CtxOK N Γ R) (hnb : NoLocalBor Γ) :
    ∀ ds : List Var, CtxOK N (_root_.Tauraro.clr Γ ds) (clrR R ds) := by
  intro ds
  induction ds generalizing Γ R with
  | nil => exact h
  | cons d ds ih =>
    exact ih (h.upd_none (fun y => hnb y d)) (fun y l => by
      unfold upd; split
      · simp
      · exact hnb y l)

/-- A typed segment followed by its tail is a good run-time continuation. -/
theorem good_of {F N Γf L Γ Γb Γe} {s : St} {k tl : List Stmt} (hk : WTL F N L Γ k Γb)
    (htl : Tl F N L Γb tl Γe) (ht : tgt Γf s.stk Γe) (hI : Inv N Γ s)
    (hfr : FramesOK F N Γf s.stk) : Good F N Γf (.run s (k ++ tl)) :=
  ⟨L, Γ, Γe, KT_of hk htl, ht, hI, hfr⟩

end Tauraro
