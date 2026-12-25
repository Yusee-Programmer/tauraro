/-
  THM-ELISION / THM-3: eliding the retain/release of region-checked borrows
  does not change observable behaviour.

  `arcL P` is the `--no-elide` (pure ARC) version of `P`: every borrow
  `borrow b x … endb b` becomes `dup b x … drop b` (retain/release). We prove a
  lock-step simulation: for a well-typed `P`, after every number of steps the
  two machines have the same observable trace and status, and neither has a
  memory error. The only difference between the two heaps is that the ARC
  machine's count on each cell is larger by the number of live borrows of it.
-/
import Tauraro.Safety

namespace Tauraro

mutual
def arcS : Stmt → Stmt
  | .borrow b x => .dup b x
  | .endb b => .drop b
  | .ite x s1 s2 => .ite x (arcL s1) (arcL s2)
  | .loop x body => .loop x (arcL body)
  | s => s
def arcL : List Stmt → List Stmt
  | [] => []
  | s :: ss => arcS s :: arcL ss
end

theorem arcL_append (a b : List Stmt) : arcL (a ++ b) = arcL a ++ arcL b := by
  induction a with
  | nil => simp [arcL]
  | cons s ss ih => simp [arcL, ih]

theorem arcL_nil_iff (k : List Stmt) : arcL k = [] ↔ k = [] := by
  cases k <;> simp [arcL]

/-- Observable behaviour of a configuration: the trace so far and whether the
    run has finished, or abort, or memory error. -/
inductive Obs where
  | trace (out : List Nat) (final : Bool)
  | abort
  | err
  deriving DecidableEq

def Conf.obs : Conf → Obs
  | .run s k => .trace s.out (k.isEmpty && s.pend.isEmpty)
  | .abort => .abort
  | .err => .err

/-- The ARC machine `s'` is the elided machine `s` with every borrow slot made
    owning and every cell's count raised by its number of borrows. -/
structure SimSt (N : Nat) (s s' : St) : Prop where
  next : s'.next = s.next
  out  : s'.out = s.out
  pend : s'.pend = s.pend
  R    : ∀ x, s'.R x = (s.R x).map (fun p => (p.1, true))
  H    : ∀ a, s'.H a = (s.H a).map (fun c => { c with rc := c.rc + bors N s.R a })

def Rel (N : Nat) (Γf : Ctx) : Conf → Conf → Prop
  | .run s k, .run s' k' => Good N Γf (.run s k) ∧ k' = arcL k ∧ SimSt N s s'
  | .abort, .abort => True
  | _, _ => False

/-! ## Helper lemmas -/

theorem bors_upd_same {N : Nat} {y : Var} (hy : y < N) {R : Var → Option (Addr × Bool)}
    {v : Option (Addr × Bool)} (h1 : ∀ a, R y ≠ some (a, false)) (h2 : ∀ a, v ≠ some (a, false))
    (a : Addr) : bors N (upd R y v) a = bors N R a := by
  have := bors_upd hy R v a
  simp only [if_neg (h1 a), if_neg (h2 a)] at this
  omega

theorem R_upd_sim {R R' : Var → Option (Addr × Bool)}
    (hR : ∀ x, R' x = (R x).map (fun p => (p.1, true))) (y : Var) (v : Option (Addr × Bool)) :
    ∀ x, upd R' y (v.map (fun p => (p.1, true))) x = (upd R y v x).map (fun p => (p.1, true)) := by
  intro x
  by_cases e : x = y
  · subst e; simp
  · rw [upd_other _ _ e, upd_other _ _ e]; exact hR x

/-- No local (owning or borrowed) points at a freed address. -/
theorem Inv.bors_dead {N Γ s} (hI : Inv N Γ s) {a : Addr} (ha : s.H a = none) :
    bors N s.R a = 0 := by
  unfold bors
  rw [List.countP_eq_zero]
  intro x _ hx
  simp at hx
  obtain ⟨c, hc⟩ := hI.live_slot hx
  rw [hc] at ha; cases ha

/-- A cell with no owning local has no borrows either (every borrow's lender
    is an owning local of the same cell). -/
theorem CtxOK.bors_zero {N Γ R} (h : CtxOK N Γ R) {a : Addr} (ho : owners N R a = 0) :
    bors N R a = 0 := by
  unfold bors
  rw [List.countP_eq_zero]
  intro b _ hb
  simp at hb
  cases hg : Γ b with
  | none => rw [h.ctxNone b hg] at hb; cases hb
  | some t =>
    cases t with
    | own =>
      obtain ⟨a', ha'⟩ := h.ctxOwn b hg
      rw [ha'] at hb; cases hb
    | bor l =>
      obtain ⟨a', h1, _, h3⟩ := h.ctxBor b l hg
      rw [h1] at hb; cases hb
      have := owners_pos (h.lt h3) h3
      omega

theorem cell_rc_eq {c : Cell} {m n : Nat} (h : m = n) :
    ({ c with rc := m } : Cell) = { c with rc := n } := by rw [h]

/-- Releasing in lock-step: if the elided machine's release does not free a
    borrowed cell, the ARC machine's release yields a related state. -/
theorem release_sim {N : Nat} {s s' t : St} {a : Addr} {c : Cell} (hS : SimSt N s s')
    (hc : s.H a = some c) (hb : c.rc ≤ 1 → bors N s.R a = 0) (hpos : 1 ≤ c.rc)
    (hr : release s a = some t) : ∃ t', release s' a = some t' ∧ SimSt N t t' := by
  have hc' : s'.H a = some { c with rc := c.rc + bors N s.R a } := by rw [hS.H a, hc]; rfl
  unfold release at hr ⊢
  simp only [hc] at hr
  simp only [hc']
  by_cases hle : c.rc ≤ 1
  · have h0 := hb hle
    rw [if_pos hle] at hr
    cases hr
    rw [if_pos (by first | omega | (simp; omega))]
    refine ⟨_, rfl, hS.next, hS.out, ?_, hS.R, ?_⟩
    · show c.fld.toList ++ s'.pend = c.fld.toList ++ s.pend
      rw [hS.pend]
    · intro a'
      show upd s'.H a none a' = (upd s.H a none a').map _
      by_cases e : a' = a
      · subst e; simp
      · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'
  · rw [if_neg hle] at hr
    cases hr
    rw [if_neg (by first | omega | (simp; omega))]
    refine ⟨_, rfl, hS.next, hS.out, hS.pend, hS.R, ?_⟩
    intro a'
    show upd s'.H a _ a' = (upd s.H a _ a').map _
    by_cases e : a' = a
    · subst e; simp only [upd_same, Option.map_some', Option.some.injEq]
      apply cell_rc_eq; first | omega | (simp; omega)
    · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'

/-- Updating one heap cell identically in both machines (count adjusted by
    the borrows) preserves the heap part of the simulation. -/
theorem H_upd_sim {N : Nat} {R R1 : Var → Option (Addr × Bool)} {H H' : Addr → Option Cell}
    (hH : ∀ a, H' a = (H a).map (fun c => { c with rc := c.rc + bors N R a }))
    (hb : ∀ a, bors N R1 a = bors N R a) (p : Addr) (c : Cell) :
    ∀ a, upd H' p (some { c with rc := c.rc + bors N R p }) a =
      (upd H p (some c) a).map (fun c => { c with rc := c.rc + bors N R1 a }) := by
  intro a
  by_cases e : a = p
  · subst e; simp [hb]
  · rw [upd_other _ _ e, upd_other _ _ e, hH a, hb a]

theorem H_sim_R {N : Nat} {R R1 : Var → Option (Addr × Bool)} {H H' : Addr → Option Cell}
    (hH : ∀ a, H' a = (H a).map (fun c => { c with rc := c.rc + bors N R a }))
    (hb : ∀ a, bors N R1 a = bors N R a) :
    ∀ a, H' a = (H a).map (fun c => { c with rc := c.rc + bors N R1 a }) := by
  intro a; rw [hH a, hb a]

/-! ## The simulation step -/

theorem sim_exec {N Γ Γf s s' i k} (hk : WT N Γ (i :: k) Γf) (hI : Inv N Γ s)
    (hS : SimSt N s s') :
    Rel N Γf (exec s i k) (exec s' (arcS i) (arcL k)) := by
  have hgood := exec_good hk hI
  -- lookups in the ARC machine
  have lookR : ∀ {x a β}, s.R x = some (a, β) → s'.R x = some (a, true) := by
    intro x a β h; rw [hS.R x, h]; rfl
  have lookH : ∀ {a c}, s.H a = some c → s'.H a = some { c with rc := c.rc + bors N s.R a } := by
    intro a c h; rw [hS.H a, h]; rfl
  cases hk with
  | @alloc _ _ x n _ hx hΓx hk =>
    simp only [exec, arcS] at hgood ⊢
    refine ⟨hgood, rfl, ?_, ?_, hS.pend, ?_, ?_⟩
    · show s'.next + 1 = s.next + 1; rw [hS.next]
    · exact hS.out
    · show ∀ x', upd s'.R x (some (s'.next, true)) x' = (upd s.R x (some (s.next, true)) x').map _
      rw [hS.next]; exact R_upd_sim hS.R x (some (s.next, true))
    · show ∀ a, upd s'.H s'.next _ a = (upd s.H s.next _ a).map _
      have hRx := hI.ctx.ctxNone x hΓx
      have hb := bors_upd_same (v := some (s.next, true)) hx (R := s.R) (by simp [hRx]) (by simp)
      have h0 : bors N s.R s.next = 0 := hI.bors_dead (hI.heapBnd _ (Nat.le_refl _))
      intro a
      rw [hS.next]
      by_cases e : a = s.next
      · subst e; simp [hb, h0]
      · rw [upd_other _ _ e, upd_other _ _ e, hS.H a, hb a]
  | @dup _ _ x y _ hy hΓy hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    have hRy := hI.ctx.ctxNone y hΓy
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    have hb := bors_upd_same (v := some (a, true)) hy (R := s.R) (by simp [hRy]) (by simp)
    refine ⟨hgood, rfl, hS.next, hS.out, hS.pend, R_upd_sim hS.R y (some (a, true)), ?_⟩
    show ∀ a', upd s'.H a (some { c with rc := c.rc + bors N s.R a + 1 }) a' = _
    have := H_upd_sim hS.H hb a { c with rc := c.rc + 1 }
    simp only [Nat.add_right_comm c.rc 1] at this
    exact this
  | @mov _ _ x y _ hy hΓy hΓx hnb hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [exec, arcS, hRx, lookR hRx] at hgood ⊢
    have hxN := hI.ctx.lt hRx
    have hRy := hI.ctx.ctxNone y hΓy
    have hb1 := bors_upd_same (v := none) hxN (R := s.R) (by simp [hRx]) (by simp)
    have hb2 := bors_upd_same (v := some (a, true)) hy (R := upd s.R x none)
      (by simp [upd_none_at hRy]) (by simp)
    refine ⟨hgood, rfl, hS.next, hS.out, hS.pend, ?_, ?_⟩
    · show ∀ x', upd (upd s'.R x none) y (some (a, true)) x' = _
      exact R_upd_sim (R_upd_sim hS.R x none) y (some (a, true))
    · exact H_sim_R hS.H (fun a' => by rw [hb2, hb1])
  | @drop _ _ x _ hΓx hnb hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    have hxN := hI.ctx.lt hRx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hb1 := bors_upd_same (v := none) hxN (R := s.R) (by simp [hRx]) (by simp)
    have ctx1 := hI.ctx.upd_none hnb
    -- the elided release
    have ho := owners_upd hxN s.R none a
    rw [hRx, ind_some_pair] at ho
    simp at ho
    have h1 := hI.rcEq a
    simp [rcOf, hc, refs] at h1
    cases hrel : release { s with R := upd s.R x none } a with
    | none =>
      simp only [exec, hRx, hrel] at hgood; exact absurd hgood id
    | some t =>
      have hS1 : SimSt N { s with R := upd s.R x none } { s' with R := upd s'.R x none } :=
        ⟨hS.next, hS.out, hS.pend, R_upd_sim hS.R x none, H_sim_R hS.H hb1⟩
      obtain ⟨t', hrel', hSt⟩ := release_sim hS1 (c := c) hc (by
          intro hle
          apply ctx1.bors_zero
          have := hI.rcPos a c hc
          show owners N (upd s.R x none) a = 0
          omega) (hI.rcPos a c hc) hrel
      simp only [exec, arcS, hRx, lookR hRx, hrel, hrel'] at hgood ⊢
      exact ⟨hgood, rfl, hSt⟩
  | @borrow _ _ b x _ hb hΓb hΓx hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hRb := hI.ctx.ctxNone b hΓb
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    refine ⟨hgood, rfl, hS.next, hS.out, hS.pend, R_upd_sim hS.R b (some (a, false)), ?_⟩
    have hbu := bors_upd hb s.R (some (a, false))
    intro a'
    show upd s'.H a _ a' = _
    have h2 := hbu a'
    rw [hRb] at h2
    by_cases e : a' = a
    · subst e; simp at h2; simp [hc, h2] <;> omega
    · rw [upd_other _ _ e, hS.H a']
      simp [Ne.symm e] at h2; rw [h2]
  | @endb _ _ b l _ hΓb hk =>
    obtain ⟨a, hRb, hΓl, hRl⟩ := hI.ctx.ctxBor b l hΓb
    have hbN := hI.ctx.lt hRb
    obtain ⟨c, hc⟩ := hI.live_owner hRl
    have hbpos := bors_pos hbN hRb
    have hcpos := hI.rcPos a c hc
    have hbu := bors_upd hbN s.R none
    simp only [exec, arcS, hRb, lookR hRb] at hgood ⊢
    have hc' : s'.H a = some { c with rc := c.rc + bors N s.R a } := lookH hc
    have : release { s' with R := upd s'.R b none } a =
        some { s' with R := upd s'.R b none,
                       H := upd s'.H a (some { c with rc := c.rc + bors N s.R a - 1 }) } := by
      unfold release; simp only [hc']; rw [if_neg (by first | omega | (simp; omega))]
    simp only [this]
    refine ⟨hgood, rfl, hS.next, hS.out, hS.pend, R_upd_sim hS.R b none, ?_⟩
    intro a'
    show upd s'.H a _ a' = _
    have h2 := hbu a'
    rw [hRb] at h2
    by_cases e : a' = a
    · subst e; simp at h2; simp [hc]; omega
    · rw [upd_other _ _ e, hS.H a']
      simp [Ne.symm e] at h2; rw [h2]
  | print hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    refine ⟨hgood, rfl, hS.next, ?_, hS.pend, hS.R, hS.H⟩
    show c.val :: s'.out = c.val :: s.out
    rw [hS.out]
  | @write _ _ x n _ hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    refine ⟨hgood, rfl, hS.next, hS.out, hS.pend, hS.R, ?_⟩
    exact H_upd_sim hS.H (fun _ => rfl) a { c with val := n }
  | @store _ _ x y _ hΓx _ hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hyN := hI.ctx.lt hRy
    simp only [exec, arcS, hRx, hRy, hc, lookR hRx, lookR hRy, lookH hc] at hgood ⊢
    have hb := bors_upd_same (v := none) hyN (R := s.R) (by simp [hRy]) (by simp)
    refine ⟨hgood, rfl, hS.next, hS.out, ?_, R_upd_sim hS.R y none, ?_⟩
    · show c.fld.toList ++ s'.pend = c.fld.toList ++ s.pend
      rw [hS.pend]
    · exact H_upd_sim hS.H hb a { c with fld := some b }
  | @load _ _ x y _ hy hΓy hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    have hRy := hI.ctx.ctxNone y hΓy
    cases hfl : c.fld with
    | none =>
      simp only [exec, arcS, hRx, hc, hfl, lookR hRx, lookH hc]
      trivial
    | some b =>
      obtain ⟨cb, hcb⟩ := hI.live_fld hc hfl
      simp only [exec, arcS, hRx, hc, hfl, hcb, lookR hRx, lookH hc, lookH hcb] at hgood ⊢
      have hb := bors_upd_same (v := some (b, true)) hy (R := s.R) (by simp [hRy]) (by simp)
      refine ⟨hgood, rfl, hS.next, hS.out, hS.pend, R_upd_sim hS.R y (some (b, true)), ?_⟩
      show ∀ a', upd s'.H b (some { cb with rc := cb.rc + bors N s.R b + 1 }) a' = _
      have := H_upd_sim hS.H hb b { cb with rc := cb.rc + 1 }
      simp only [Nat.add_right_comm cb.rc 1] at this
      exact this
  | @ite _ _ _ x s1 s2 _ hΓx h1 h2 hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc]
    split <;> first
      | (exfalso; simp_all; done)
      | exact ⟨⟨_, WT.append h1 hk, hI⟩, (arcL_append s1 k).symm, hS⟩
      | exact ⟨⟨_, WT.append h2 hk, hI⟩, (arcL_append s2 k).symm, hS⟩
  | @loop _ _ x body _ hΓx hb hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc]
    have e : arcL body ++ Stmt.loop x (arcL body) :: arcL k = arcL (body ++ Stmt.loop x body :: k) := by
      rw [arcL_append]; simp [arcL, arcS]
    split <;> first
      | (exfalso; simp_all; done)
      | exact ⟨⟨_, WT.append hb (WT.loop hΓx hb hk), hI⟩, e, hS⟩
      | exact ⟨⟨_, hk, hI⟩, rfl, hS⟩

theorem sim_step {N Γf c c'} (h : Rel N Γf c c') : Rel N Γf (step c) (step c') := by
  cases c with
  | err => cases c' <;> exact h.elim
  | abort =>
    cases c' with
    | abort => trivial
    | _ => exact h.elim
  | run s k =>
    cases c' with
    | err => exact h.elim
    | abort => exact h.elim
    | run s' k' =>
      obtain ⟨hg, hk', hS⟩ := h
      subst hk'
      have hg' := good_step hg
      obtain ⟨Γ, hk, hI⟩ := hg
      cases hp : s.pend with
      | cons a ps =>
        have hp' : s'.pend = a :: ps := by rw [hS.pend, hp]
        cases hrel : release { s with pend := ps } a with
        | none =>
          simp only [step, hp, hrel] at hg'; exact absurd hg' id
        | some t =>
          have h1 := hI.rcEq a
          unfold refs at h1
          rw [hp] at h1
          obtain ⟨c, hc⟩ : ∃ c, s.H a = some c := by
            cases e : s.H a with
            | none => simp [rcOf, e, List.count_cons] at h1; exfalso; omega
            | some c => exact ⟨c, rfl⟩
          have hS1 : SimSt N { s with pend := ps } { s' with pend := ps } :=
            ⟨hS.next, hS.out, rfl, hS.R, hS.H⟩
          obtain ⟨t', hrel', hSt⟩ := release_sim hS1 (c := c) hc (by
              intro hle
              apply hI.ctx.bors_zero
              simp [rcOf, hc, List.count_cons] at h1
              show owners N s.R a = 0
              omega) (hI.rcPos a c hc) hrel
          simp only [step, hp, hp', hrel, hrel'] at hg' ⊢
          exact ⟨hg', rfl, hSt⟩
      | nil =>
        have hp' : s'.pend = [] := by rw [hS.pend, hp]
        cases k with
        | nil =>
          simp only [step, hp, hp', arcL] at hg' ⊢
          exact ⟨hg', rfl, hS⟩
        | cons i k =>
          simp only [step, hp, hp', arcL]
          exact sim_exec hk hI hS

theorem sim_stepN {N Γf} : ∀ (n : Nat) {c c' : Conf}, Rel N Γf c c' →
    Rel N Γf (stepN n c) (stepN n c')
  | 0, _, _, h => h
  | n + 1, _, _, h => sim_stepN n (sim_step h)

theorem rel_init {N Γf P} (hP : WT N Ctx.empty P Γf) :
    Rel N Γf (Conf.init P) (Conf.init (arcL P)) := by
  refine ⟨good_init hP, rfl, rfl, rfl, rfl, fun x => rfl, ?_⟩
  intro a; rfl

theorem rel_obs {N Γf c c'} (h : Rel N Γf c c') : c.obs = c'.obs := by
  cases c with
  | err => cases c' <;> exact h.elim
  | abort =>
    cases c' with
    | abort => rfl
    | _ => exact h.elim
  | run s k =>
    cases c' with
    | run s' k' =>
      obtain ⟨_, hk, hS⟩ := h
      subst hk
      simp only [Conf.obs, hS.out, hS.pend]
      cases k <;> simp [arcL]
    | _ => exact h.elim

/-- **THM-ELISION / THM-3.** For a program accepted by the ownership judgment,
    the elided program `P` and its pure-ARC version `arcL P` (every borrow
    replaced by a retain/release pair) have the same observable trace and
    status after every number of steps, and the ARC version has no memory
    error either. -/
theorem elision_sound {N : Nat} {Γf : Ctx} {P : List Stmt} (hP : WT N Ctx.empty P Γf)
    (n : Nat) :
    (stepN n (Conf.init P)).obs = (stepN n (Conf.init (arcL P))).obs ∧
    stepN n (Conf.init (arcL P)) ≠ Conf.err := by
  have h := sim_stepN n (rel_init hP)
  refine ⟨rel_obs h, ?_⟩
  intro he
  rw [he] at h
  cases e : stepN n (Conf.init P) <;> rw [e] at h <;> exact h.elim

end Tauraro
