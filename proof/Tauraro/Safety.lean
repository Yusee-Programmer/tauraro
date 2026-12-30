/-
  INV-1 (no use-after-free / no double free) and the reference-count
  invariant, by preservation of `Good` under every machine step: the
  straight-line statements, branches and loops with drop-flag joins,
  conditional drops, calls with per-argument modes, returns (from any
  nesting depth) with their cleanup chains, and the non-local exits
  `break` / `continue` (to the innermost loop-end marker), `raise` and `?`.
  The running continuation is typed segment-wise (`KT`): the dead rest of a
  segment after an exit is untyped, the continuation past each loop-end
  marker is typed from that loop's invariant.
-/
import Tauraro.Call

namespace Tauraro

/-- A non-owning slot of the running frame, when no local borrow is live, is a
    borrowed parameter: its cell is owned by a suspended frame. -/
theorem Inv.nonowning_par {N Γ s} (hI : Inv N Γ s) (hnb : NoLocalBor Γ)
    {y : Var} {a : Addr} (h : s.R y = some (a, false)) : 1 ≤ stkOwners N s.stk a := by
  cases hg : Γ y with
  | none => rw [hI.ctx.ctxNone y hg] at h; cases h
  | some t =>
    cases t with
    | own => obtain ⟨a', h'⟩ := hI.ctx.ctxOwn y hg; rw [h'] at h; cases h
    | bor l => exact absurd hg (hnb y l).1
    | mbor l => exact absurd hg (hnb y l).2
    | par => obtain ⟨a', h1, h2⟩ := hI.par y hg; rw [h1] at h; cases h; exact h2
    | may => rcases hI.ctx.ctxMay y hg with h' | ⟨a', h'⟩ <;> rw [h'] at h <;> cases h

/-- Dropping an owning, not-lent local of the running frame. -/
theorem drop_ok {N Γ s} (hI : Inv N Γ s) (hp : s.pend = []) {x : Var} {a : Addr}
    (hRx : s.R x = some (a, true)) (hnb : NoBor Γ x) :
    ∃ s', release { s with R := upd s.R x none } a = some s' ∧ Inv N (upd Γ x none) s' ∧
      s'.stk = s.stk := by
  have hxN := hI.ctx.lt hRx
  have ho := owners_upd hxN s.R none
  obtain ⟨s', hrel, hI', _, hst, _⟩ := release_ok (N := N) (Γ := upd Γ x none)
    (s := { s with R := upd s.R x none }) (a := a)
    (hI.ctx.upd_none hnb) (hI.par.upd (by simp) _) hI.heapBnd hI.rcPos (by
      intro a'
      have h1 := hI.rcEq a'
      have ho' := ho a'
      rw [hRx, ind_some_pair] at ho'
      show rcOf s.H a' = owners N (upd s.R x none) a' + stkOwners N s.stk a' +
        fields s.H s.next a' + s.pend.count (a', true) + (if a' = a then 1 else 0)
      unfold refs at h1
      by_cases e : a' = a
      · subst e; simp at ho' ⊢; omega
      · simp [e, Ne.symm e] at ho' ⊢; omega)
    (fun _ h => (nomark hp h).elim)
  exact ⟨s', hrel, hI', hst⟩

/-- The flag-guarded releases of an exit (`dropf d` for every `d ∈ ds`) are
    typed when no local borrow is live and no `d` is a borrowed parameter. -/
theorem wt_dropfs {F N L} : ∀ (ds : List Var) {Γ Γ' : Ctx} {k : List Stmt},
    NoLocalBor Γ → (∀ d ∈ ds, Γ d ≠ some .par) →
    WTL F N L (clr Γ ds) k Γ' → WTL F N L Γ (ds.map .dropf ++ k) Γ'
  | [], _, _, _, _, _, h => h
  | d :: ds, Γ, Γ', k, hnb, hpar, h => by
    refine .dropf ?_ (fun y => hnb y d) (wt_dropfs ds (fun y l => ?_) (fun d' hd' => ?_) h)
    · cases hg : Γ d with
      | none => exact Or.inl rfl
      | some t =>
        cases t with
        | own => exact Or.inr (Or.inl rfl)
        | may => exact Or.inr (Or.inr rfl)
        | bor l => exact absurd hg (hnb d l).1
        | mbor l => exact absurd hg (hnb d l).2
        | par => exact absurd hg (hpar d (List.mem_cons_self _ _))
    · unfold upd; split
      · simp
      · exact hnb y l
    · unfold upd; split
      · simp
      · exact hpar d' (List.mem_cons_of_mem _ hd')

theorem atLend_skip : ∀ {k0 : List Stmt}, noLend k0 = true → ∀ k, atLend (k0 ++ k) = atLend k
  | [], _, _ => rfl
  | s :: k0, h, k => by
    simp only [noLend, Bool.and_eq_true, Bool.not_eq_true'] at h
    simp only [List.cons_append, atLend, h.1]
    exact atLend_skip h.2 k

theorem atLend_lend (x : Var) (body k : List Stmt) :
    atLend (.lend x body :: k) = .lend x body :: k := by simp [atLend, Stmt.isLend]

/-- Entering / re-testing a loop at its loop-end marker. -/
theorem lend_good {F N Γf L Γi Γ Γe s x body k} (hl : LoopOK F N L Γi x body) (hs : Sub Γ Γi)
    (hK : KT F N L Γi k Γe) (ht : tgt Γf s.stk Γe) (hI : Inv N Γ s)
    (hfr : FramesOK F N Γf s.stk) : Good F N Γf (exec F N s (.lend x body) k) := by
  obtain ⟨hm, hΓx, Γb, hb, hsb⟩ := hl
  have hI2 := hI.sub hs hm
  obtain ⟨a, β, c, hRx, hc⟩ := hI2.slot hΓx
  simp only [exec, hRx, hc]
  split
  · exact good_of hb ⟨x, body, k, rfl, hsb, ⟨hm, hΓx, Γb, hb, hsb⟩, hK⟩ ht hI2 hfr
  · exact ⟨L, Γi, Γe, hK, ht, hI2, hfr⟩

/-- Preservation for one statement `i` at the head of a typed segment `i :: k`
    followed by the tail `tl` (the enclosing loops' markers and continuations). -/
theorem exec_good {F N Γf L Γ Γb Γe s i k tl} (hF : FnsOK F N) (hk : WTL F N L Γ (i :: k) Γb)
    (htl : Tl F N L Γb tl Γe) (ht : tgt Γf s.stk Γe) (hI : Inv N Γ s)
    (hfr : FramesOK F N Γf s.stk) (hp : s.pend = []) :
    Good F N Γf (exec F N s i (k ++ tl)) := by
  cases hk with
  | @alloc _ _ _ x n _ hx hΓx hk =>
    have hnb := noBor_of_not_own hI.ctx (x := x) (by simp [hΓx])
    have hRx := hI.ctx.ctxNone x hΓx
    refine good_of hk htl ht ⟨hI.ctx.upd_own hx hnb s.next, hI.par.upd (by simp) _, ?_, ?_, ?_,
      fun _ h => (nomark hp h).elim⟩ hfr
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
      show rcOf (upd s.H s.next (some ⟨1, n, none, [], [], []⟩)) a' =
        owners N (upd s.R x (some (s.next, true))) a' + stkOwners N s.stk a' +
          fields (upd s.H s.next (some ⟨1, n, none, [], [], []⟩)) (s.next + 1) a' + s.pend.count (a', true)
      have ho := owners_upd hx s.R (some (s.next, true)) a'
      rw [hRx, ind_some_pair] at ho
      have hfs := fields_succ (upd s.H s.next (some ⟨1, n, none, [], [], []⟩)) s.next a'
      have hf0 : fldCount (upd s.H s.next (some ⟨1, n, none, [], [], []⟩)) a' s.next = 0 := by simp [fldCount, cellRefs, entryAddrs, setAddrs]
      have hfc : fields (upd s.H s.next (some ⟨1, n, none, [], [], []⟩)) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q hq => by simp [fldCount, upd_other _ _ (show q ≠ s.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hI.rcEq a'
      rw [rcOf_upd_some, hfs]
      unfold refs at h1
      by_cases e : a' = s.next
      · subst e
        have h0 : rcOf s.H s.next = 0 := by simp [rcOf, hI.heapBnd s.next (Nat.le_refl _)]
        simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
  | @dup _ _ _ x y _ hy hΓy hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, hRx, hc]
    exact good_of hk htl ht (inv_retain hI hp hy hΓy hc) hfr
  | @mov _ _ _ x y _ hy hΓy hΓx hnb hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [exec, hRx]
    have hxN := hI.ctx.lt hRx
    have ctx1 := hI.ctx.upd_none hnb
    have hΓ1y : upd Γ x none y = none := upd_none_at hΓy
    have hRy := hI.ctx.ctxNone y hΓy
    have hR1y : upd s.R x none y = none := upd_none_at hRy
    refine good_of hk htl ht ⟨ctx1.upd_own hy (noBor_of_not_own ctx1 (by simp [hΓ1y])) a,
      (hI.par.upd (by simp) _).upd (by simp) _, hI.heapBnd, hI.rcPos, ?_,
      fun _ h => (nomark hp h).elim⟩ hfr
    intro a'
    show rcOf s.H a' = owners N (upd (upd s.R x none) y (some (a, true))) a' +
      stkOwners N s.stk a' + fields s.H s.next a' + s.pend.count (a', true)
    have ho1 := owners_upd hxN s.R none a'
    have ho2 := owners_upd hy (upd s.R x none) (some (a, true)) a'
    rw [hRx, ind_some_pair] at ho1
    rw [hR1y, ind_some_pair] at ho2
    have h1 := hI.rcEq a'
    unfold refs at h1
    by_cases e : a = a'
    · subst e; simp at ho1 ho2; omega
    · simp [e] at ho1 ho2; omega
  | @drop _ _ _ x _ hΓx hnb hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨s', hrel, hI', hst⟩ := drop_ok hI hp hRx hnb
    simp only [exec, hRx, hrel]
    exact good_of hk htl (hst ▸ ht) hI' (hst ▸ hfr)
  | @borrow _ _ _ b x _ hb hΓb hΓx hnm hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [exec, hRx]
    have hRb := hI.ctx.ctxNone b hΓb
    have hxb : x ≠ b := by intro e; subst e; rw [hΓb] at hΓx; cases hΓx
    refine good_of hk htl ht ⟨hI.ctx.upd_bor hb (noBor_of_not_own hI.ctx (by simp [hΓb])) hnm hxb hΓx hRx,
       hI.par.upd (by simp) _, hI.heapBnd, hI.rcPos, ?_, fun _ h => (nomark hp h).elim⟩ hfr
    intro a'
    show rcOf s.H a' = owners N (upd s.R b (some (a, false))) a' + stkOwners N s.stk a' +
      fields s.H s.next a' + s.pend.count (a', true)
    have ho := owners_upd hb s.R (some (a, false)) a'
    rw [hRb, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    unfold refs at h1
    simp at ho; omega
  | @endb _ _ _ b l _ hΓb hk =>
    obtain ⟨a, hRb, _, _⟩ := hI.ctx.ctxBor b l hΓb
    simp only [exec, hRb]
    have hbN := hI.ctx.lt hRb
    refine good_of hk htl ht ⟨hI.ctx.upd_none (noBor_of_not_own hI.ctx (by simp [hΓb])),
      hI.par.upd (by simp) _, hI.heapBnd, hI.rcPos, ?_, fun _ h => (nomark hp h).elim⟩ hfr
    intro a'
    show rcOf s.H a' = owners N (upd s.R b none) a' + stkOwners N s.stk a' +
      fields s.H s.next a' + s.pend.count (a', true)
    have ho := owners_upd hbN s.R none a'
    rw [hRb, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    unfold refs at h1
    simp at ho; omega
  | print hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, hRx, hc]
    exact good_of hk htl ht ⟨hI.ctx, hI.par, hI.heapBnd, hI.rcPos, hI.rcEq, hI.mark⟩ hfr
  | @write _ _ _ x n _ hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    simp only [exec, hRx, hc]
    have ha := hI.lt_next hc
    refine good_of hk htl ht ⟨hI.ctx, hI.par, ?_, ?_, ?_, hI.mark⟩ hfr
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
        owners N s.R a' + stkOwners N s.stk a' +
          fields (upd s.H a (some { c with val := n })) s.next a' + s.pend.count (a', true)
      have hf : fields (upd s.H a (some { c with val := n })) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q _ => fldCount_upd_same (c' := { c with val := n }) hc rfl rfl rfl rfl a' q)
      have h1 := hI.rcEq a'
      rw [hf, rcOf_upd_some]
      unfold refs at h1
      by_cases e : a' = a
      · subst e; simp [rcOf, hc] at h1 ⊢; omega
      · simp [e] at h1 ⊢; omega
  | @store _ _ _ x y _ hΓx _ hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    simp only [exec, hRx, hRy, hc]
    have ha := hI.lt_next hc
    have hyN := hI.ctx.lt hRy
    refine good_of hk htl ht ⟨hI.ctx.upd_none hnby, hI.par.upd (by simp) _, ?_, ?_, ?_, ?_⟩ hfr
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
        owners N (upd s.R y none) a' + stkOwners N s.stk a' +
          fields (upd s.H a (some { c with fld := some b })) s.next a' +
          (fldPend c ++ s.pend).count (a', true)
      have ho := owners_upd hyN s.R none a'
      rw [hRy, ind_some_pair] at ho
      have hf := fields_upd ha s.H (some { c with fld := some b }) a'
      have e1 : fldCount s.H a' a = cellRefs c a' := by simp [fldCount, hc]
      have e2 : fldCount (upd s.H a (some { c with fld := some b })) a' a =
          (if b = a' then 1 else 0) + c.elems.count a' +
            (entryAddrs c.entries).count a' + (setAddrs c.setElems).count a' := by
        simp [fldCount, cellRefs]
      rw [e1, e2] at hf
      unfold cellRefs at hf
      have hcnt := count_fldPend_true c s.pend a'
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
    · intro a' h'
      exact (nomark hp (mem_fldPend_false.mp h')).elim
  | @load _ _ _ x y _ hy hΓy hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    cases hfl : c.fld with
    | none => simp only [exec, hRx, hc, hfl]; trivial
    | some b =>
      obtain ⟨cb, hcb⟩ := hI.live_fld hc hfl
      simp only [exec, hRx, hc, hfl, hcb]
      exact good_of hk htl ht (inv_retain hI hp hy hΓy hcb) hfr
  | @ite _ _ _ _ _ _ x s1 s2 _ hΓx h1 h2 hs1 hs2 hm hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, hRx, hc]
    split
    · simpa using good_of (WTL.append h1 (WTL.nop hs1 hm hk)) htl ht hI hfr
    · simpa using good_of (WTL.append h2 (WTL.nop hs2 hm hk)) htl ht hI hfr
  | @loop _ _ Γi _ _ x body _ hs hm hΓx hb hsb hk =>
    -- entering the loop pushes its loop-end marker (and its invariant on `L`)
    have hI2 := hI.sub hs hm
    obtain ⟨a, β, c, hRx, hc⟩ := hI2.slot hΓx
    simp only [exec, hRx, hc]
    split
    · exact good_of hb ⟨x, body, k ++ tl, rfl, hsb, ⟨hm, hΓx, _, hb, hsb⟩, KT_of hk htl⟩ ht hI2 hfr
    · exact good_of hk htl ht hI2 hfr
  | @dropf _ _ _ x _ hcase hnb hk =>
    cases hRx : s.R x with
    | none =>
      simp only [exec, hRx]
      have hc := hI.ctx.upd_none hnb
      have hpar := hI.par.upd (x := x) (v := none) (by simp) none
      rw [upd_none_self hRx] at hc hpar
      exact good_of hk htl ht ⟨hc, hpar, hI.heapBnd, hI.rcPos, hI.rcEq, hI.mark⟩ hfr
    | some sl =>
      obtain ⟨a, β⟩ := sl
      cases β with
      | false =>
        exfalso
        rcases hcase with h | h | h
        · rw [hI.ctx.ctxNone x h] at hRx; cases hRx
        · obtain ⟨a', h'⟩ := hI.ctx.ctxOwn x h; rw [h'] at hRx; cases hRx
        · rcases hI.ctx.ctxMay x h with h' | ⟨a', h'⟩ <;> rw [h'] at hRx <;> cases hRx
      | true =>
        obtain ⟨s', hrel, hI', hst⟩ := drop_ok hI hp hRx hnb
        simp only [exec, hRx, hrel]
        exact good_of hk htl (hst ▸ ht) hI' (hst ▸ hfr)
  | @nop _ _ _ _ _ hs hm hk =>
    exact good_of hk htl ht (hI.sub hs hm) hfr
  | @call _ _ _ dst f args _ fd hf hlen hargs hdst hΓd hk =>
    obtain ⟨hnd, hpN, hbody⟩ := hF f fd hf
    have hmap : (fd.params.zip args).map (·.1) = fd.params :=
      List.map_fst_zip _ _ (by omega)
    have hmap1 : (fd.params.zip args).map (·.1.1) = fd.params.map Prod.fst := by
      calc (fd.params.zip args).map (·.1.1) = ((fd.params.zip args).map (·.1)).map Prod.fst := by
            rw [List.map_map]; rfl
        _ = _ := by rw [hmap]
    obtain ⟨s1, Rc1, hbind, h1, h2, h3, h4, h5, h6, h7, h8, h9, h10⟩ :=
      bind_ok (N := N) (fd.params.zip args) s (fun _ => none) Γ Ctx.empty hI.ctx hI.par
        (by
          unfold CalleeOK
          refine ⟨fun _ _ => rfl, fun _ _ => rfl, fun _ h => ?_, fun _ h => ?_,
            fun _ => Or.inl rfl⟩ <;> simp [Ctx.empty] at h)
        (fun q hq => ⟨rfl, hpN q.1 (List.of_mem_zip hq).1⟩)
        (by rw [hmap1]; exact hnd) hargs hI.heapBnd hI.rcPos
        (by
          intro a
          have := hI.rcEq a
          unfold refs at this
          have h0 : owners N (fun _ => none) a = 0 := by simp [owners]
          omega)
    rw [hmap] at h7
    simp only [exec, hf, hlen, if_true, hbind]
    refine ⟨[], paramCtx fd.params, Ctx.dead, hbody, rfl,
      ⟨h7.ctxOK, ?_, h8, h9, ?_, ?_⟩, ?_⟩
    · intro p hp'
      obtain ⟨a, ha, hpin⟩ := h7.2.2.2.1 p hp'
      refine ⟨a, ha, ?_⟩
      show 1 ≤ owners N s1.R a + stkOwners N s1.stk a
      rw [h1]; exact hpin
    · intro a
      have := h10 a
      show rcOf s1.H a = owners N Rc1 a + (owners N s1.R a + stkOwners N s1.stk a) +
        fields s1.H s1.next a + s1.pend.count (a, true)
      rw [h1]; omega
    · intro a h
      change (a, false) ∈ s1.pend at h
      rw [h4] at h; exact (nomark hp h).elim
    · show FramesOK F N Γf (⟨s1.R, k ++ tl, dst⟩ :: s1.stk)
      rw [h1]
      exact ⟨⟨L, afterArgs Γ (fd.params.zip args), _, hdst, hΓd, KT_of hk htl, ht, h5, h6⟩, hfr⟩
  | @ret _ _ _ x _ hown hnb _ =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hown
    have hxN := hI.ctx.lt hRx
    have hpar : ∀ {y a}, s.R y = some (a, false) → 1 ≤ stkOwners N s.stk a :=
      fun h => hI.nonowning_par hnb h
    cases hst : s.stk with
    | cons f fs =>
      rw [hst] at hfr
      obtain ⟨⟨Lc, Γc, Γe', hdN, hΓcd, hkf, htf, hctxf, hparf⟩, hfr'⟩ := hfr
      simp only [exec, hRx, hst]
      have hRd := hctxf.ctxNone _ hΓcd
      have ho1 := owners_upd hdN f.R (some (a, true))
      refine ⟨Lc, upd Γc f.dst (some .own), Γe', hkf, htf,
        ⟨hctxf.upd_own hdN (noBor_of_not_own hctxf (by simp [hΓcd])) a,
         hparf.upd (by simp) _, hI.heapBnd, hI.rcPos, ?_, ?_⟩, hfr'⟩
      · intro a'
        show rcOf s.H a' = owners N (upd f.R f.dst (some (a, true))) a' + stkOwners N fs a' +
          fields s.H s.next a' + (slots N (upd s.R x none) ++ s.pend).count (a', true)
        rw [hp, List.append_nil, count_slots_true]
        have h1 := hI.rcEq a'
        unfold refs at h1
        rw [hst, hp] at h1
        simp only [stkOwners, List.count_nil] at h1
        have ho1' := ho1 a'
        rw [hRd, ind_some_pair] at ho1'
        have ho2 := owners_upd hxN s.R none a'
        rw [hRx, ind_some_pair] at ho2
        by_cases e : a = a'
        · subst e; simp at ho1' ho2; omega
        · simp [e] at ho1' ho2; omega
      · intro a' h
        change (a', false) ∈ slots N (upd s.R x none) ++ s.pend at h
        rw [hp, List.append_nil, mem_slots] at h
        obtain ⟨y, _, hy⟩ := h
        have hyx : y ≠ x := by intro e; subst e; simp at hy
        rw [upd_other _ _ hyx] at hy
        have h2 := hpar hy
        rw [hst] at h2
        simp only [stkOwners] at h2
        have ho1' := ho1 a'
        rw [hRd] at ho1'
        have hz : (if (none : Option Slot) = some (a', true) then 1 else 0) = 0 := by simp
        show 1 ≤ owners N (upd f.R f.dst (some (a, true))) a' + stkOwners N fs a'
        omega
    | nil =>
      simp only [exec, hRx, hst]
      refine ⟨[], Ctx.empty, Ctx.empty, .nil, Or.inr rfl, ?_, trivial⟩
      have hctx : CtxOK N Ctx.empty (fun _ => none) :=
        ⟨fun _ _ => rfl, fun _ _ => rfl, (by intro _ h; cases h), (by intro _ _ h; cases h),
          (by intro _ _ h; cases h), (by intro _ h; cases h)⟩
      refine ⟨hctx, (by intro _ h; cases h), hI.heapBnd, hI.rcPos, ?_, ?_⟩
      · intro a'
        show rcOf s.H a' = owners N (fun _ => none) a' + stkOwners N [] a' +
          fields s.H s.next a' + (slots N s.R ++ s.pend).count (a', true)
        rw [hp, List.append_nil, count_slots_true]
        have h1 := hI.rcEq a'
        unfold refs at h1
        rw [hst, hp] at h1
        have h0 : owners N (fun _ => none) a' = 0 := by simp [owners]
        simp only [stkOwners, List.count_nil] at h1 ⊢
        omega
      · intro a' h
        change (a', false) ∈ slots N s.R ++ s.pend at h
        rw [hp, List.append_nil, mem_slots] at h
        obtain ⟨y, _, hy⟩ := h
        have h2 := hpar hy
        rw [hst] at h2
        simp [stkOwners] at h2
  | @brk L0 Γi _ _ ds _ hnb hpar hsub hnl =>
    -- jump past the innermost loop-end marker, after the flag-guarded releases
    obtain ⟨x, body, k', rfl, _, hl, hK⟩ := htl
    obtain ⟨k0, tl', Γb', rfl, hk0, htl'⟩ := KT_split hK
    simp only [exec, atLend_skip hnl, atLend_lend]
    simpa using good_of (wt_dropfs ds hnb hpar (WTL.nop hsub hl.1 hk0)) htl' ht hI hfr
  | @cont L0 Γi _ _ ds _ hnb hpar hsub hnl =>
    -- jump to the innermost loop-end marker (the loop test), after the releases
    obtain ⟨x, body, k', rfl, _, hl, hK⟩ := htl
    simp only [exec, atLend_skip hnl, atLend_lend]
    simpa using good_of (L := Γi :: L0)
      (wt_dropfs ds hnb hpar (WTL.nop hsub hl.1 (WTL.nil (Γ := Γi))))
      ⟨x, body, k', rfl, Sub.refl _, hl, hK⟩ ht hI hfr
  | @raise _ _ _ e x _ he hΓe hΓx hnb hnl =>
    -- `raise e x` = `alloc e 1; store e x; ret e`: the payload moves into the error cell
    have hxe : x ≠ e := by intro h; subst h; rw [hΓe] at hΓx; cases hΓx
    have hnb1 : NoLocalBor (upd Γ e (some .own)) := by
      intro y l; unfold upd; split
      · simp
      · exact hnb y l
    have hnb2 : NoLocalBor (upd (upd Γ e (some .own)) x none) := by
      intro y l; unfold upd; split
      · simp
      · exact hnb1 y l
    simp only [exec]
    exact good_of (k := .alloc e 1 :: .store e x :: .ret e :: k)
      (.alloc he hΓe (.store (by simp) (fun y => hnb1 y e) (by rw [upd_other _ _ hxe]; exact hΓx)
        (fun y => hnb1 y x)
        (.ret (by rw [upd_other _ _ (Ne.symm hxe)]; simp) hnb2 hnl))) htl ht hI hfr
  | @qm _ _ _ r _ hown hnb hk =>
    obtain ⟨a, hRr⟩ := hI.ctx.ctxOwn r hown
    obtain ⟨c, hc⟩ := hI.live_owner hRr
    simp only [exec, hRr, hc]
    split
    · exact good_of (k := .ret r :: k) (.ret hown hnb hk.noLend) htl ht hI hfr
    · exact good_of hk htl ht hI hfr
  | @lnew _ _ _ x _ hx hΓx hk =>
    have hnb := noBor_of_not_own hI.ctx (x := x) (by simp [hΓx])
    have hRx := hI.ctx.ctxNone x hΓx
    refine good_of hk htl ht ⟨hI.ctx.upd_own hx hnb s.next, hI.par.upd (by simp) _, ?_, ?_, ?_,
      fun _ h => (nomark hp h).elim⟩ hfr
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
      show rcOf (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) a' =
        owners N (upd s.R x (some (s.next, true))) a' + stkOwners N s.stk a' +
          fields (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) (s.next + 1) a' + s.pend.count (a', true)
      have ho := owners_upd hx s.R (some (s.next, true)) a'
      rw [hRx, ind_some_pair] at ho
      have hfs := fields_succ (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) s.next a'
      have hf0 : fldCount (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) a' s.next = 0 := by simp [fldCount, cellRefs, entryAddrs, setAddrs]
      have hfc : fields (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q hq => by simp [fldCount, upd_other _ _ (show q ≠ s.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hI.rcEq a'
      rw [rcOf_upd_some, hfs]
      unfold refs at h1
      by_cases e : a' = s.next
      · subst e
        have h0 : rcOf s.H s.next = 0 := by simp [rcOf, hI.heapBnd s.next (Nat.le_refl _)]
        simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
  | @lpush _ _ _ x y _ hΓx _ hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    simp only [exec, hRx, hRy, hc]
    have ha := hI.lt_next hc
    have hyN := hI.ctx.lt hRy
    refine good_of hk htl ht ⟨hI.ctx.upd_none hnby, hI.par.upd (by simp) _, ?_, ?_, ?_,
      fun _ h => (nomark hp h).elim⟩ hfr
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
      show rcOf (upd s.H a (some { c with elems := c.elems ++ [b] })) a' =
        owners N (upd s.R y none) a' + stkOwners N s.stk a' +
          fields (upd s.H a (some { c with elems := c.elems ++ [b] })) s.next a' + s.pend.count (a', true)
      have ho := owners_upd hyN s.R none a'
      rw [hRy, ind_some_pair] at ho
      have hf := fields_upd ha s.H (some { c with elems := c.elems ++ [b] }) a'
      have e1 : fldCount s.H a' a = cellRefs c a' := by simp [fldCount, hc]
      have e2 : fldCount (upd s.H a (some { c with elems := c.elems ++ [b] })) a' a =
          (if c.fld = some a' then 1 else 0) + (c.elems ++ [b]).count a' +
            (entryAddrs c.entries).count a' + (setAddrs c.setElems).count a' := by
        simp [fldCount, cellRefs]
      have hcnt : (c.elems ++ [b]).count a' = c.elems.count a' + (if b = a' then 1 else 0) := by
        rw [List.count_append, List.count_cons, List.count_nil]; by_cases eb : b = a' <;> simp [eb]
      rw [e1, e2, hcnt] at hf
      unfold cellRefs at hf
      have h1 := hI.rcEq a'
      rw [rcOf_upd_some]
      unfold refs at h1
      by_cases e : a' = a
      · subst e
        simp only [if_pos rfl]
        simp [rcOf, hc] at h1
        by_cases eb : b = a' <;> simp [eb] at ho hf ⊢ <;> omega
      · rw [if_neg e]
        by_cases eb : b = a' <;> simp [eb] at ho hf ⊢ <;> omega
  | @lget _ _ _ y x i _ hy hΓy hΓx hΓi hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    obtain ⟨ai, βi, ci, hRi, hci⟩ := hI.slot hΓi
    cases hget : c.elems[ci.val]? with
    | none => simp only [exec, hRx, hRi, hc, hci, hget]; trivial
    | some b =>
      have hmem : b ∈ c.elems := List.mem_of_getElem? hget
      obtain ⟨cb, hcb⟩ := hI.live_elem hc hmem
      simp only [exec, hRx, hRi, hc, hci, hget, hcb]
      exact good_of hk htl ht (inv_retain hI hp hy hΓy hcb) hfr
  | @lset _ _ _ x i y _ hΓx _ hΓi hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨ai, βi, ci, hRi, hci⟩ := hI.slot hΓi
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    cases hget : c.elems[ci.val]? with
    | none => simp only [exec, hRx, hRi, hRy, hc, hci, hget]; trivial
    | some old =>
      simp only [exec, hRx, hRi, hRy, hc, hci, hget]
      have ha := hI.lt_next hc
      have hyN := hI.ctx.lt hRy
      refine good_of hk htl ht ⟨hI.ctx.upd_none hnby, hI.par.upd (by simp) _, ?_, ?_, ?_, ?_⟩ hfr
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
        show rcOf (upd s.H a (some { c with elems := c.elems.set ci.val b })) a' =
          owners N (upd s.R y none) a' + stkOwners N s.stk a' +
            fields (upd s.H a (some { c with elems := c.elems.set ci.val b })) s.next a' +
            ((old, true) :: s.pend).count (a', true)
        have ho := owners_upd hyN s.R none a'
        rw [hRy, ind_some_pair] at ho
        have hf := fields_upd ha s.H (some { c with elems := c.elems.set ci.val b }) a'
        have e1 : fldCount s.H a' a = cellRefs c a' := by simp [fldCount, hc]
        have e2 : fldCount (upd s.H a (some { c with elems := c.elems.set ci.val b })) a' a =
            (if c.fld = some a' then 1 else 0) + (c.elems.set ci.val b).count a' +
              (entryAddrs c.entries).count a' + (setAddrs c.setElems).count a' := by
          simp [fldCount, cellRefs]
        have hset := list_count_set c.elems ci.val old b a' hget
        rw [e1, e2] at hf
        unfold cellRefs at hf
        have hpc : ((old, true) :: s.pend).count (a', true) =
            s.pend.count (a', true) + (if old = a' then 1 else 0) := by
          rw [List.count_cons]; by_cases eo : old = a' <;> simp [eo] <;> omega
        have h1 := hI.rcEq a'
        rw [hpc, rcOf_upd_some]
        unfold refs at h1
        by_cases e : a' = a
        · subst e
          simp only [if_pos rfl]
          simp [rcOf, hc] at h1
          by_cases eb : b = a' <;> by_cases eo : old = a' <;> simp [eb, eo] at ho hf hset ⊢ <;> omega
        · rw [if_neg e]
          by_cases eb : b = a' <;> by_cases eo : old = a' <;> simp [eb, eo] at ho hf hset ⊢ <;> omega
      · intro a' h'
        simp at h'
        exact (nomark hp h').elim
  | @lpop _ _ _ y x _ hy hΓy hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    cases hlast : c.elems.getLast? with
    | none => simp only [exec, hRx, hc, hlast]; trivial
    | some b =>
      simp only [exec, hRx, hc, hlast]
      have ha := hI.lt_next hc
      have hRy := hI.ctx.ctxNone y hΓy
      have hnb := noBor_of_not_own hI.ctx (x := y) (by simp [hΓy])
      refine good_of hk htl ht ⟨hI.ctx.upd_own hy hnb b, hI.par.upd (by simp) _, ?_, ?_, ?_,
        fun _ h => (nomark hp h).elim⟩ hfr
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
        show rcOf (upd s.H a (some { c with elems := c.elems.dropLast })) a' =
          owners N (upd s.R y (some (b, true))) a' + stkOwners N s.stk a' +
            fields (upd s.H a (some { c with elems := c.elems.dropLast })) s.next a' + s.pend.count (a', true)
        have ho := owners_upd hy s.R (some (b, true)) a'
        rw [hRy, ind_some_pair] at ho
        have hf := fields_upd ha s.H (some { c with elems := c.elems.dropLast }) a'
        have e1 : fldCount s.H a' a = cellRefs c a' := by simp [fldCount, hc]
        have e2 : fldCount (upd s.H a (some { c with elems := c.elems.dropLast })) a' a =
            (if c.fld = some a' then 1 else 0) + c.elems.dropLast.count a' +
              (entryAddrs c.entries).count a' + (setAddrs c.setElems).count a' := by
          simp [fldCount, cellRefs]
        have hpop := list_count_dropLast_getLast c.elems b a' hlast
        rw [e1, e2] at hf
        unfold cellRefs at hf
        have h1 := hI.rcEq a'
        rw [rcOf_upd_some]
        unfold refs at h1
        by_cases e : a' = a
        · subst e
          simp only [if_pos rfl]
          simp [rcOf, hc] at h1
          by_cases eb : b = a' <;> simp [eb] at ho hf hpop ⊢ <;> omega
        · rw [if_neg e]
          by_cases eb : b = a' <;> simp [eb] at ho hf hpop ⊢ <;> omega

  | @dnew _ _ _ x _ hx hΓx hk =>
    have hnb := noBor_of_not_own hI.ctx (x := x) (by simp [hΓx])
    have hRx := hI.ctx.ctxNone x hΓx
    refine good_of hk htl ht ⟨hI.ctx.upd_own hx hnb s.next, hI.par.upd (by simp) _, ?_, ?_, ?_,
      fun _ h => (nomark hp h).elim⟩ hfr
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
      show rcOf (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) a' =
        owners N (upd s.R x (some (s.next, true))) a' + stkOwners N s.stk a' +
          fields (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) (s.next + 1) a' + s.pend.count (a', true)
      have ho := owners_upd hx s.R (some (s.next, true)) a'
      rw [hRx, ind_some_pair] at ho
      have hfs := fields_succ (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) s.next a'
      have hf0 : fldCount (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) a' s.next = 0 := by
        simp [fldCount, cellRefs, entryAddrs, setAddrs]
      have hfc : fields (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q hq => by simp [fldCount, upd_other _ _ (show q ≠ s.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hI.rcEq a'
      rw [rcOf_upd_some, hfs]
      unfold refs at h1
      by_cases e : a' = s.next
      · subst e
        have h0 : rcOf s.H s.next = 0 := by simp [rcOf, hI.heapBnd s.next (Nat.le_refl _)]
        simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
  | @dset _ _ _ d kv vv _ hΓd _ hΓk hnbk hΓv hnbv _ _ hkv hk =>
    obtain ⟨ad, hRd⟩ := hI.ctx.ctxOwn d hΓd
    obtain ⟨ak, hRk⟩ := hI.ctx.ctxOwn kv hΓk
    obtain ⟨av, hRv⟩ := hI.ctx.ctxOwn vv hΓv
    obtain ⟨cd, hcd⟩ := hI.live_owner hRd
    obtain ⟨ck, hck⟩ := hI.live_owner hRk
    have had := hI.lt_next hcd
    have hkN := hI.ctx.lt hRk
    have hvN := hI.ctx.lt hRv
    have hnbv' : NoBor (upd Γ kv none) vv := by
      intro b
      by_cases e : b = kv
      · subst e; simp
      · rw [upd_other _ _ e]; exact hnbv b
    have hctx1 := hI.ctx.upd_none hnbk
    have hctx2 := hctx1.upd_none hnbv'
    have hpar1 : ParOK N (upd Γ kv none) (upd s.R kv none) s.stk := hI.par.upd (by simp) none
    have hpar2 : ParOK N (upd (upd Γ kv none) vv none) (upd (upd s.R kv none) vv none) s.stk := hpar1.upd (by simp) none
    cases hrem : dictRemove ck.val cd.entries with
    | mk old? es' =>
      cases old? with
      | none =>
        have hes' := dictRemove_count_none hrem
        subst hes'
        simp only [exec, hRd, hRk, hRv, hcd, hck, hrem, List.nil_append]
        refine good_of hk htl ht ⟨hctx2, hpar2, ?_, ?_, ?_, fun _ h => (nomark hp h).elim⟩ hfr
        · intro a' h'
          change s.next ≤ a' at h'
          show upd s.H ad _ a' = none
          rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
        · intro a' c' h'
          change upd s.H ad _ a' = some c' at h'
          by_cases e : a' = ad
          · subst e; simp at h'; subst h'; simpa using hI.rcPos _ _ hcd
          · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
        · intro a'
          show rcOf (upd s.H ad (some { cd with entries := (ck.val, ak, av) :: cd.entries })) a' =
            owners N (upd (upd s.R kv none) vv none) a' + stkOwners N s.stk a' +
              fields (upd s.H ad (some { cd with entries := (ck.val, ak, av) :: cd.entries })) s.next a' +
              s.pend.count (a', true)
          have ho1 := owners_upd hkN s.R none a'
          rw [hRk, ind_some_pair] at ho1
          have ho2 := owners_upd hvN (upd s.R kv none) none a'
          rw [upd_other _ _ (Ne.symm hkv), hRv, ind_some_pair] at ho2
          have hf := fields_upd had s.H (some { cd with entries := (ck.val, ak, av) :: cd.entries }) a'
          have e1 : fldCount s.H a' ad = cellRefs cd a' := by simp [fldCount, hcd]
          have e2 : fldCount (upd s.H ad (some { cd with entries := (ck.val, ak, av) :: cd.entries })) a' ad =
              (if cd.fld = some a' then 1 else 0) + cd.elems.count a' +
                (entryAddrs ((ck.val, ak, av) :: cd.entries)).count a' + (setAddrs cd.setElems).count a' := by
            simp [fldCount, cellRefs]
          rw [e1, e2, entryAddrs_cons_count] at hf
          unfold cellRefs at hf
          have h1 := hI.rcEq a'
          rw [rcOf_upd_some]
          unfold refs at h1
          by_cases e : a' = ad
          · subst e; simp only [if_pos rfl]; simp [rcOf, hcd] at h1
            by_cases ek : ak = a' <;> by_cases ev : av = a' <;> simp [ek, ev] at ho1 ho2 hf ⊢ <;> omega
          · rw [if_neg e]
            by_cases ek : ak = a' <;> by_cases ev : av = a' <;> simp [ek, ev] at ho1 ho2 hf ⊢ <;> omega
      | some p =>
        rcases p with ⟨ok, ov⟩
        simp only [exec, hRd, hRk, hRv, hcd, hck, hrem, List.cons_append, List.nil_append]
        refine good_of hk htl ht ⟨hctx2, hpar2, ?_, ?_, ?_, ?_⟩ hfr
        · intro a' h'
          change s.next ≤ a' at h'
          show upd s.H ad _ a' = none
          rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
        · intro a' c' h'
          change upd s.H ad _ a' = some c' at h'
          by_cases e : a' = ad
          · subst e; simp at h'; subst h'; simpa using hI.rcPos _ _ hcd
          · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
        · intro a'
          show rcOf (upd s.H ad (some { cd with entries := (ck.val, ak, av) :: es' })) a' =
            owners N (upd (upd s.R kv none) vv none) a' + stkOwners N s.stk a' +
              fields (upd s.H ad (some { cd with entries := (ck.val, ak, av) :: es' })) s.next a' +
              ((ok, true) :: (ov, true) :: s.pend).count (a', true)
          have ho1 := owners_upd hkN s.R none a'
          rw [hRk, ind_some_pair] at ho1
          have ho2 := owners_upd hvN (upd s.R kv none) none a'
          rw [upd_other _ _ (Ne.symm hkv), hRv, ind_some_pair] at ho2
          have hf := fields_upd had s.H (some { cd with entries := (ck.val, ak, av) :: es' }) a'
          have e1 : fldCount s.H a' ad = cellRefs cd a' := by simp [fldCount, hcd]
          have e2 : fldCount (upd s.H ad (some { cd with entries := (ck.val, ak, av) :: es' })) a' ad =
              (if cd.fld = some a' then 1 else 0) + cd.elems.count a' +
                (entryAddrs ((ck.val, ak, av) :: es')).count a' + (setAddrs cd.setElems).count a' := by
            simp [fldCount, cellRefs]
          have hrm := dictRemove_count_some hrem a'
          rw [e1, e2, entryAddrs_cons_count] at hf
          unfold cellRefs at hf
          have hpc : ((ok, true) :: (ov, true) :: s.pend).count (a', true) =
              s.pend.count (a', true) + (if ok = a' then 1 else 0) + (if ov = a' then 1 else 0) := by
            rw [List.count_cons, List.count_cons]
            by_cases eok : ok = a' <;> by_cases eov : ov = a' <;> simp [eok, eov] <;> omega
          have h1 := hI.rcEq a'
          rw [hpc, rcOf_upd_some]
          unfold refs at h1
          by_cases e : a' = ad
          · subst e; simp only [if_pos rfl]; simp [rcOf, hcd] at h1
            by_cases ek : ak = a' <;> by_cases ev : av = a' <;> by_cases eok : ok = a' <;> by_cases eov : ov = a' <;>
              simp [ek, ev, eok, eov] at ho1 ho2 hf hrm ⊢ <;> omega
          · rw [if_neg e]
            by_cases ek : ak = a' <;> by_cases ev : av = a' <;> by_cases eok : ok = a' <;> by_cases eov : ov = a' <;>
              simp [ek, ev, eok, eov] at ho1 ho2 hf hrm ⊢ <;> omega
        · intro a' h'
          simp at h'
          exact (nomark hp h').elim
  | @dget _ _ _ y d kv _ hy hΓy hΓd hΓk hk =>
    obtain ⟨ad, βd, cd, hRd, hcd⟩ := hI.slot hΓd
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    cases hfind : dictFind ck.val cd.entries with
    | none => simp only [exec, hRd, hRk, hcd, hck, hfind]; trivial
    | some p =>
      rcases p with ⟨ka, av⟩
      have hmem : av ∈ entryAddrs cd.entries := dictFind_val_mem hfind
      obtain ⟨cv, hcv⟩ := hI.live_entry hcd hmem
      simp only [exec, hRd, hRk, hcd, hck, hfind, hcv]
      exact good_of hk htl ht (inv_retain hI hp hy hΓy hcv) hfr
  | @ddel _ _ _ y d kv _ hy hΓy hΓd _ hΓk hk =>
    obtain ⟨ad, hRd⟩ := hI.ctx.ctxOwn d hΓd
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    obtain ⟨cd, hcd⟩ := hI.live_owner hRd
    cases hrem : dictRemove ck.val cd.entries with
    | mk old? es' =>
      cases old? with
      | none => simp only [exec, hRd, hRk, hcd, hck, hrem]; trivial
      | some p =>
        rcases p with ⟨ok, ov⟩
        simp only [exec, hRd, hRk, hcd, hck, hrem]
        have had := hI.lt_next hcd
        have hRy := hI.ctx.ctxNone y hΓy
        have hnb := noBor_of_not_own hI.ctx (x := y) (by simp [hΓy])
        refine good_of hk htl ht ⟨hI.ctx.upd_own hy hnb ov, hI.par.upd (by simp) _, ?_, ?_, ?_, ?_⟩ hfr
        · intro a' h'
          change s.next ≤ a' at h'
          show upd s.H ad _ a' = none
          rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
        · intro a' c' h'
          change upd s.H ad _ a' = some c' at h'
          by_cases e : a' = ad
          · subst e; simp at h'; subst h'; simpa using hI.rcPos _ _ hcd
          · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
        · intro a'
          show rcOf (upd s.H ad (some { cd with entries := es' })) a' =
            owners N (upd s.R y (some (ov, true))) a' + stkOwners N s.stk a' +
              fields (upd s.H ad (some { cd with entries := es' })) s.next a' +
              ((ok, true) :: s.pend).count (a', true)
          have ho := owners_upd hy s.R (some (ov, true)) a'
          rw [hRy, ind_some_pair] at ho
          have hf := fields_upd had s.H (some { cd with entries := es' }) a'
          have e1 : fldCount s.H a' ad = cellRefs cd a' := by simp [fldCount, hcd]
          have e2 : fldCount (upd s.H ad (some { cd with entries := es' })) a' ad =
              (if cd.fld = some a' then 1 else 0) + cd.elems.count a' +
                (entryAddrs es').count a' + (setAddrs cd.setElems).count a' := by
            simp [fldCount, cellRefs]
          have hrm := dictRemove_count_some hrem a'
          rw [e1, e2] at hf
          unfold cellRefs at hf
          have hpc : ((ok, true) :: s.pend).count (a', true) =
              s.pend.count (a', true) + (if ok = a' then 1 else 0) := by
            rw [List.count_cons]; by_cases eok : ok = a' <;> simp [eok] <;> omega
          have h1 := hI.rcEq a'
          rw [hpc, rcOf_upd_some]
          unfold refs at h1
          by_cases e : a' = ad
          · subst e; simp only [if_pos rfl]; simp [rcOf, hcd] at h1
            by_cases eok : ok = a' <;> by_cases eov : ov = a' <;> simp [eok, eov] at ho hf hrm ⊢ <;> omega
          · rw [if_neg e]
            by_cases eok : ok = a' <;> by_cases eov : ov = a' <;> simp [eok, eov] at ho hf hrm ⊢ <;> omega
        · intro a' h'
          simp at h'
          exact (nomark hp h').elim
  | @snew _ _ _ x _ hx hΓx hk =>
    have hnb := noBor_of_not_own hI.ctx (x := x) (by simp [hΓx])
    have hRx := hI.ctx.ctxNone x hΓx
    refine good_of hk htl ht ⟨hI.ctx.upd_own hx hnb s.next, hI.par.upd (by simp) _, ?_, ?_, ?_,
      fun _ h => (nomark hp h).elim⟩ hfr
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
      show rcOf (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) a' =
        owners N (upd s.R x (some (s.next, true))) a' + stkOwners N s.stk a' +
          fields (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) (s.next + 1) a' + s.pend.count (a', true)
      have ho := owners_upd hx s.R (some (s.next, true)) a'
      rw [hRx, ind_some_pair] at ho
      have hfs := fields_succ (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) s.next a'
      have hf0 : fldCount (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) a' s.next = 0 := by
        simp [fldCount, cellRefs, entryAddrs, setAddrs]
      have hfc : fields (upd s.H s.next (some ⟨1, 0, none, [], [], []⟩)) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q hq => by simp [fldCount, upd_other _ _ (show q ≠ s.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hI.rcEq a'
      rw [rcOf_upd_some, hfs]
      unfold refs at h1
      by_cases e : a' = s.next
      · subst e
        have h0 : rcOf s.H s.next = 0 := by simp [rcOf, hI.heapBnd s.next (Nat.le_refl _)]
        simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
  | @sadd _ _ _ x y _ hΓx _ hΓy hnby _ hk =>
    obtain ⟨ax, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨ay, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨cx, hcx⟩ := hI.live_owner hRx
    obtain ⟨cy, hcy⟩ := hI.live_owner hRy
    have hax := hI.lt_next hcx
    have hyN := hI.ctx.lt hRy
    simp only [exec, hRx, hRy, hcx, hcy]
    split
    · refine good_of hk htl ht ⟨hI.ctx.upd_none hnby, hI.par.upd (by simp) _, hI.heapBnd, hI.rcPos, ?_, ?_⟩ hfr
      · intro a'
        show rcOf s.H a' =
          owners N (upd s.R y none) a' + stkOwners N s.stk a' + fields s.H s.next a' +
            ((ay, true) :: s.pend).count (a', true)
        have ho := owners_upd hyN s.R none a'
        rw [hRy, ind_some_pair] at ho
        have hpc : ((ay, true) :: s.pend).count (a', true) =
            s.pend.count (a', true) + (if ay = a' then 1 else 0) := by
          rw [List.count_cons]; by_cases ey : ay = a' <;> simp [ey] <;> omega
        have h1 := hI.rcEq a'
        rw [hpc]
        unfold refs at h1
        by_cases ey : ay = a' <;> simp [ey] at ho ⊢ <;> omega
      · intro a' h'
        simp at h'
        exact (nomark hp h').elim
    · refine good_of hk htl ht ⟨hI.ctx.upd_none hnby, hI.par.upd (by simp) _, ?_, ?_, ?_,
        fun _ h => (nomark hp h).elim⟩ hfr
      · intro a' h'
        change s.next ≤ a' at h'
        show upd s.H ax _ a' = none
        rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
      · intro a' c' h'
        change upd s.H ax _ a' = some c' at h'
        by_cases e : a' = ax
        · subst e; simp at h'; subst h'; simpa using hI.rcPos _ _ hcx
        · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
      · intro a'
        show rcOf (upd s.H ax (some { cx with setElems := (cy.val, ay) :: cx.setElems })) a' =
          owners N (upd s.R y none) a' + stkOwners N s.stk a' +
            fields (upd s.H ax (some { cx with setElems := (cy.val, ay) :: cx.setElems })) s.next a' +
            s.pend.count (a', true)
        have ho := owners_upd hyN s.R none a'
        rw [hRy, ind_some_pair] at ho
        have hf := fields_upd hax s.H (some { cx with setElems := (cy.val, ay) :: cx.setElems }) a'
        have e1 : fldCount s.H a' ax = cellRefs cx a' := by simp [fldCount, hcx]
        have e2 : fldCount (upd s.H ax (some { cx with setElems := (cy.val, ay) :: cx.setElems })) a' ax =
            (if cx.fld = some a' then 1 else 0) + cx.elems.count a' +
              (entryAddrs cx.entries).count a' + (setAddrs ((cy.val, ay) :: cx.setElems)).count a' := by
          simp [fldCount, cellRefs]
        rw [e1, e2, setAddrs_cons_count] at hf
        unfold cellRefs at hf
        have h1 := hI.rcEq a'
        rw [rcOf_upd_some]
        unfold refs at h1
        by_cases e : a' = ax
        · subst e; simp only [if_pos rfl]; simp [rcOf, hcx] at h1
          by_cases ey : ay = a' <;> simp [ey] at ho hf ⊢ <;> omega
        · rw [if_neg e]
          by_cases ey : ay = a' <;> simp [ey] at ho hf ⊢ <;> omega
  | @sdel _ _ _ x kv _ hΓx _ hΓk hk =>
    obtain ⟨ax, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    obtain ⟨cx, hcx⟩ := hI.live_owner hRx
    cases hrem : setRemove ck.val cx.setElems with
    | mk old? ss' =>
      cases old? with
      | none =>
        simp only [exec, hRx, hRk, hcx, hck, hrem]
        exact good_of hk htl ht hI hfr
      | some oa =>
        simp only [exec, hRx, hRk, hcx, hck, hrem]
        have hax := hI.lt_next hcx
        refine good_of hk htl ht ⟨hI.ctx, hI.par, ?_, ?_, ?_, ?_⟩ hfr
        · intro a' h'
          change s.next ≤ a' at h'
          show upd s.H ax _ a' = none
          rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
        · intro a' c' h'
          change upd s.H ax _ a' = some c' at h'
          by_cases e : a' = ax
          · subst e; simp at h'; subst h'; simpa using hI.rcPos _ _ hcx
          · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
        · intro a'
          show rcOf (upd s.H ax (some { cx with setElems := ss' })) a' =
            owners N s.R a' + stkOwners N s.stk a' +
              fields (upd s.H ax (some { cx with setElems := ss' })) s.next a' +
              ((oa, true) :: s.pend).count (a', true)
          have hf := fields_upd hax s.H (some { cx with setElems := ss' }) a'
          have e1 : fldCount s.H a' ax = cellRefs cx a' := by simp [fldCount, hcx]
          have e2 : fldCount (upd s.H ax (some { cx with setElems := ss' })) a' ax =
              (if cx.fld = some a' then 1 else 0) + cx.elems.count a' +
                (entryAddrs cx.entries).count a' + (setAddrs ss').count a' := by
            simp [fldCount, cellRefs]
          have hrm := setRemove_count_some hrem a'
          rw [e1, e2] at hf
          unfold cellRefs at hf
          have hpc : ((oa, true) :: s.pend).count (a', true) =
              s.pend.count (a', true) + (if oa = a' then 1 else 0) := by
            rw [List.count_cons]; by_cases eo : oa = a' <;> simp [eo] <;> omega
          have h1 := hI.rcEq a'
          rw [hpc, rcOf_upd_some]
          unfold refs at h1
          by_cases e : a' = ax
          · subst e; simp only [if_pos rfl]; simp [rcOf, hcx] at h1
            by_cases eo : oa = a' <;> simp [eo] at hf hrm ⊢ <;> omega
          · rw [if_neg e]
            by_cases eo : oa = a' <;> simp [eo] at hf hrm ⊢ <;> omega
        · intro a' h'
          simp at h'
          exact (nomark hp h').elim
  | @shas _ _ _ y x kv _ hy hΓy hΓx hΓk hk =>
    obtain ⟨ax, βx, cx, hRx, hcx⟩ := hI.slot hΓx
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    have hnb := noBor_of_not_own hI.ctx (x := y) (by simp [hΓy])
    have hRy := hI.ctx.ctxNone y hΓy
    simp only [exec, hRx, hRk, hcx, hck]
    let hit := if setHas ck.val cx.setElems then 1 else 0
    refine good_of hk htl ht ⟨hI.ctx.upd_own hy hnb s.next, hI.par.upd (by simp) _, ?_, ?_, ?_,
      fun _ h => (nomark hp h).elim⟩ hfr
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
      show rcOf (upd s.H s.next (some ⟨1, hit, none, [], [], []⟩)) a' =
        owners N (upd s.R y (some (s.next, true))) a' + stkOwners N s.stk a' +
          fields (upd s.H s.next (some ⟨1, hit, none, [], [], []⟩)) (s.next + 1) a' + s.pend.count (a', true)
      have ho := owners_upd hy s.R (some (s.next, true)) a'
      rw [hRy, ind_some_pair] at ho
      have hfs := fields_succ (upd s.H s.next (some ⟨1, hit, none, [], [], []⟩)) s.next a'
      have hf0 : fldCount (upd s.H s.next (some ⟨1, hit, none, [], [], []⟩)) a' s.next = 0 := by
        simp [fldCount, cellRefs, entryAddrs, setAddrs]
      have hfc : fields (upd s.H s.next (some ⟨1, hit, none, [], [], []⟩)) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q hq => by simp [fldCount, upd_other _ _ (show q ≠ s.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hI.rcEq a'
      rw [rcOf_upd_some, hfs]
      unfold refs at h1
      by_cases e : a' = s.next
      · subst e
        have h0 : rcOf s.H s.next = 0 := by simp [rcOf, hI.heapBnd s.next (Nat.le_refl _)]
        simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega

  | @mborrow _ _ _ b x _ hb hΓb hΓx hnbx hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hxb : x ≠ b := fun e => by rw [e, hΓb] at hΓx; cases hΓx
    have hRb := hI.ctx.ctxNone b hΓb
    simp only [exec, hRx, hc]
    refine good_of hk htl ht ⟨hI.ctx.upd_mbor hb (noBor_of_not_own hI.ctx (by simp [hΓb])) hnbx hxb hΓx hRx,
      hI.par.upd (by simp) _, hI.heapBnd, hI.rcPos, ?_, fun _ h => (nomark hp h).elim⟩ hfr
    intro a'
    show rcOf s.H a' = owners N (upd s.R b (some (a, false))) a' + stkOwners N s.stk a' +
      fields s.H s.next a' + s.pend.count (a', true)
    have ho := owners_upd hb s.R (some (a, false)) a'
    rw [hRb, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    unfold refs at h1
    simp at ho; omega
  | @mwrite _ _ _ b l n _ hΓb hk =>
    obtain ⟨a, hRb, _, hRl, _⟩ := hI.ctx.ctxMBor b l hΓb
    obtain ⟨c, hc⟩ := hI.live_owner hRl
    simp only [exec, hRb, hc]
    have ha := hI.lt_next hc
    refine good_of hk htl ht ⟨hI.ctx, hI.par, ?_, ?_, ?_, hI.mark⟩ hfr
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
        owners N s.R a' + stkOwners N s.stk a' +
          fields (upd s.H a (some { c with val := n })) s.next a' + s.pend.count (a', true)
      have hf : fields (upd s.H a (some { c with val := n })) s.next a' = fields s.H s.next a' :=
        fields_congr (fun q _ => fldCount_upd_same (c' := { c with val := n }) hc rfl rfl rfl rfl a' q)
      have h1 := hI.rcEq a'
      rw [hf, rcOf_upd_some]
      unfold refs at h1
      by_cases e : a' = a
      · subst e; simp [rcOf, hc] at h1 ⊢; omega
      · simp [e] at h1 ⊢; omega
  | @endmb _ _ _ b l _ hΓb hk =>
    obtain ⟨a, hRb, _, _, _⟩ := hI.ctx.ctxMBor b l hΓb
    simp only [exec, hRb]
    have hbN := hI.ctx.lt hRb
    refine good_of hk htl ht ⟨hI.ctx.upd_none (noBor_of_not_own hI.ctx (by simp [hΓb])),
      hI.par.upd (by simp) _, hI.heapBnd, hI.rcPos, ?_, fun _ h => (nomark hp h).elim⟩ hfr
    intro a'
    show rcOf s.H a' = owners N (upd s.R b none) a' + stkOwners N s.stk a' +
      fields s.H s.next a' + s.pend.count (a', true)
    have ho := owners_upd hbN s.R none a'
    rw [hRb, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    unfold refs at h1
    simp at ho; omega

/-- **Aliasing XOR Mutability in the core calculus:** whenever `b` holds an active
    exclusive mutable borrow `mbor l` of lender `l`, `l` is suspended (`¬ Usable Γ l`)
    and no other variable `y ≠ b` holds any shared or mutable borrow of `l`. -/
theorem core_mut_exclusive {N Γ s b l} (h : Inv N Γ s) (hb : Γ b = some (.mbor l)) :
    ¬ Usable Γ l ∧ (∀ y, y ≠ b → Γ y ≠ some (.bor l) ∧ Γ y ≠ some (.mbor l)) := by
  obtain ⟨_, _, _, _, hex⟩ := h.ctx.ctxMBor b l hb
  exact ⟨fun hu => hu.2.2 b hb, hex⟩

/-- The run-time continuation `[]` is only reachable at a frame's end. -/
theorem KT_nil {F N L Γ Γe} (h : KT F N L Γ [] Γe) : Γe = Γ := by
  obtain ⟨k0, tl, Γb, he, hw, htl⟩ := KT_split h
  cases L with
  | nil =>
    obtain ⟨rfl, rfl⟩ := htl
    rw [List.append_nil] at he; subst he
    cases hw; rfl
  | cons _ _ =>
    obtain ⟨_, _, _, rfl, _⟩ := htl
    simp at he

theorem WTL.nil_inv {F N L Γ Γ'} (h : WTL F N L Γ [] Γ') : Γ' = Γ := by cases h; rfl

theorem good_step {F N Γf c} (hF : FnsOK F N) (h : Good F N Γf c) : Good F N Γf (step F N c) := by
  cases c with
  | err => exact h
  | abort => trivial
  | run s k =>
    obtain ⟨L, Γ, Γe, hk, ht, hI, hfr⟩ := h
    cases hp : s.pend with
    | cons e ps =>
      obtain ⟨a, β⟩ := e
      cases β with
      | true =>
        obtain ⟨s', hrel, hI', _, hst, _⟩ := release_ok (N := N) (Γ := Γ)
          (s := { s with pend := ps }) (a := a) hI.ctx hI.par hI.heapBnd hI.rcPos (by
            intro a'
            have h1 := hI.rcEq a'
            unfold refs at h1 ⊢
            rw [hp] at h1
            simp only [List.count_cons, beq_iff_eq] at h1
            show rcOf s.H a' = owners N s.R a' + stkOwners N s.stk a' + fields s.H s.next a' +
              ps.count (a', true) + (if a' = a then 1 else 0)
            by_cases e : a' = a
            · subst e; simp at h1 ⊢; omega
            · simp [Ne.symm e, e] at h1 ⊢; omega)
            (fun a' h' => hI.mark a' (by rw [hp]; exact List.mem_cons_of_mem _ h'))
        simp only [step, hp, hrel]
        exact ⟨L, _, _, hk, hst ▸ ht, hI', hst ▸ hfr⟩
      | false =>
        simp only [step, hp]
        refine ⟨L, _, _, hk, ht, ⟨hI.ctx, hI.par, hI.heapBnd, hI.rcPos, ?_, ?_⟩, hfr⟩
        · intro a'
          have h1 := hI.rcEq a'
          unfold refs at h1 ⊢
          rw [hp] at h1
          simp only [List.count_cons, beq_iff_eq] at h1
          show rcOf s.H a' = owners N s.R a' + stkOwners N s.stk a' + fields s.H s.next a' +
              ps.count (a', true)
          simpa using h1
        · intro a' h'
          exact hI.mark a' (by rw [hp]; exact List.mem_cons_of_mem _ h')
    | nil =>
      cases k with
      | nil =>
        cases hst : s.stk with
        | nil => simp only [step, hp, hst]; exact ⟨L, _, _, hk, ht, hI, hfr⟩
        | cons f fs =>
          rw [hst, KT_nil hk] at ht
          change Γ = Ctx.dead at ht
          subst ht
          have := hI.ctx.bnd N (Nat.le_refl _)
          simp [Ctx.dead] at this
      | cons i k' =>
        simp only [step, hp]
        obtain ⟨k0, tl, Γb, he, hw, htl⟩ := KT_split hk
        cases k0 with
        | nil =>
          cases L with
          | nil => obtain ⟨rfl, _⟩ := htl; cases he
          | cons Γi L0 =>
            -- the head is a loop-end marker: re-test the loop
            obtain ⟨x, body, k'', rfl, hs, hl, hK⟩ := htl
            simp only [List.nil_append, List.cons.injEq] at he
            obtain ⟨rfl, rfl⟩ := he
            rw [hw.nil_inv] at hs
            exact lend_good hl hs hK ht hI hfr
        | cons j k0' =>
          simp only [List.cons_append, List.cons.injEq] at he
          obtain ⟨rfl, rfl⟩ := he
          exact exec_good hF hw htl ht hI hfr hp

/-! ## Main theorems -/

theorem good_init {F N Γf P} (hP : WT F N Ctx.empty P Γf) : Good F N Γf (Conf.init P) := by
  refine ⟨[], Ctx.empty, Γf, hP, Or.inl rfl, ⟨⟨?_, ?_, ?_, ?_, ?_, ?_⟩, ?_, ?_, ?_, ?_, ?_⟩, trivial⟩
  · intro x _; rfl
  · intro x _; rfl
  · intro x hx; cases hx
  · intro b l hb; cases hb
  · intro b l hb; cases hb
  · intro x hx; cases hx
  · intro x hx; cases hx
  · intro a _; rfl
  · intro a c h; cases h
  · intro a
    simp [rcOf, refs, owners, fields, sumOver, St.init, fldCount, stkOwners]
  · intro a h; cases h

theorem good_stepN {F N Γf} (hF : FnsOK F N) :
    ∀ (n : Nat) {c : Conf}, Good F N Γf c → Good F N Γf (stepN F N n c)
  | 0, _, h => h
  | n + 1, _, h => good_stepN hF n (good_step hF h)

/-- **INV-1 / THM-1 (no use-after-free, no double free).** A program accepted
    by the ownership judgment, with well-formed functions, never reaches a
    memory error, after any number of steps. (`err` is exactly a
    read/write/retain/release of a freed address, or a malformed slot/call.) -/
theorem no_memory_error {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) :
    stepN F N n (Conf.init P) ≠ Conf.err := by
  intro h
  have := good_stepN hF n (good_init hP)
  rw [h] at this
  exact this

/-- Every slot of a suspended frame points at a cell owned by some suspended frame. -/
theorem FramesOK.slot_owned {F N Γf} : ∀ {stk : List Frame}, FramesOK F N Γf stk →
    ∀ f ∈ stk, ∀ x a β, f.R x = some (a, β) → 1 ≤ stkOwners N stk a
  | [], _, f, hf, _, _, _, _ => by cases hf
  | g :: gs, h, f, hf, x, a, β, hx => by
    obtain ⟨⟨_, Γ, _, _, _, _, _, hctx, hpar⟩, hgs⟩ := h
    simp only [stkOwners]
    cases hf with
    | head =>
      cases β with
      | true => have := owners_pos (hctx.lt hx) hx; omega
      | false =>
        cases hg : Γ x with
        | none => rw [hctx.ctxNone x hg] at hx; cases hx
        | some t =>
          cases t with
          | own => obtain ⟨a', h'⟩ := hctx.ctxOwn x hg; rw [h'] at hx; cases hx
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
          | may => rcases hctx.ctxMay x hg with h' | ⟨a', h'⟩ <;> rw [h'] at hx <;> cases hx
    | tail _ hm =>
      have := FramesOK.slot_owned hgs f hm x a β hx
      omega

/-- **Reference-count invariant.** In every reachable state of a well-typed
    program, every live cell's count equals the number of owning references to
    it (owning locals of the running and of every suspended frame + live heap
    fields + in-flight releases), and every local of every frame — owning or
    borrowed — points at a live cell. -/
theorem rc_invariant {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) :
    (∀ a c, s.H a = some c → c.rc = refs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧
    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) := by
  have hg := good_stepN hF n (good_init hP)
  rw [h] at hg
  obtain ⟨_, Γ, _, _, _, hI, hfr⟩ := hg
  refine ⟨fun a c hc => ⟨?_, hI.rcPos a c hc⟩, fun x a β hx => hI.live_slot hx,
    fun f hf x a β hx => hI.live_stk (hfr.slot_owned f hf x a β hx)⟩
  have := hI.rcEq a
  simp [rcOf, hc] at this
  exact this

/-- At normal completion with an empty final context, no frame is suspended and
    no local is bound. -/
theorem final_empty {F N L} {s : St} {Γ Γe : Ctx} (hk : KT F N L Γ [] Γe)
    (ht : tgt Ctx.empty s.stk Γe) (hI : Inv N Γ s) :
    s.stk = [] ∧ ∀ x, s.R x = none := by
  rw [KT_nil hk] at ht
  cases hst : s.stk with
  | cons f fs =>
    rw [hst] at ht
    change Γ = Ctx.dead at ht
    subst ht
    have := hI.ctx.bnd N (Nat.le_refl _)
    simp [Ctx.dead] at this
  | nil =>
    rw [hst] at ht
    have hΓ : Γ = Ctx.empty := by rcases ht with h | h <;> exact h
    subst hΓ
    exact ⟨rfl, fun x => hI.ctx.ctxNone x rfl⟩

/-- **INV-2 (leaks only through the heap).** If a well-typed program drops all
    its locals (final context empty) and runs to normal completion, every cell
    still allocated is owned by a field of another allocated cell. -/
theorem leak_only_via_fields {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c → ∃ p cp, s.H p = some cp ∧ (cp.fld = some a ∨ a ∈ cp.elems ∨ a ∈ entryAddrs cp.entries ∨ a ∈ setAddrs cp.setElems) := by
  have hg := good_stepN hF n (good_init hP)
  rw [h] at hg
  obtain ⟨_, Γ, Γe, hk, ht, hI, _⟩ := hg
  rw [hfin.1] at hk
  obtain ⟨hst, hR⟩ := final_empty hk ht hI
  intro a c hc
  have hrc := hI.rcEq a
  have hpos := hI.rcPos a c hc
  have ho : owners N s.R a = 0 := by
    unfold owners
    rw [List.countP_eq_zero]
    intro x _ hx
    simp [hR x] at hx
  simp [rcOf, hc, refs, ho, hfin.2, hst, stkOwners] at hrc
  have : 0 < fields s.H s.next a := by omega
  obtain ⟨p, _, hp⟩ := sumOver_pos_iff.mp this
  unfold fldCount at hp
  cases hcp : s.H p with
  | none => simp [hcp] at hp
  | some cp =>
    simp [hcp] at hp
    exact ⟨p, cp, hcp, cellRefs_pos_iff.mp hp⟩

theorem no_leak_without_fields {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = [])
    (hnf : ∀ p cp, s.H p = some cp → cp.fld = none ∧ cp.elems = [] ∧ cp.entries = [] ∧ cp.setElems = []) : ∀ a, s.H a = none := by
  intro a
  cases hc : s.H a with
  | none => rfl
  | some c =>
    obtain ⟨p, cp, hp, hf⟩ := leak_only_via_fields hF hP n h hfin a c hc
    obtain ⟨h1, h2, h3, h4⟩ := hnf p cp hp
    rcases hf with hf | hm | hd | hs
    · rw [h1] at hf; cases hf
    · rw [h2] at hm; cases hm
    · rw [h3] at hd; simp [entryAddrs] at hd
    · rw [h4] at hs; simp [setAddrs] at hs

end Tauraro
