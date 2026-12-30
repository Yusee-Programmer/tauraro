/-
  THM-ELISION / THM-3: eliding the retain/release of region-checked borrows
  and of borrowed parameters does not change observable behaviour.

  `arcL P` / `arcF F` is the `--no-elide` (pure ARC) version of the program:
  every local borrow `borrow b x … endb b` becomes `dup b x … drop b`
  (retain/release), and every borrowed parameter (`bor`) becomes a by-value
  ARC parameter (`cpy`): the call retains the argument and the callee's
  cleanup chain releases it at `ret`. We prove a lock-step simulation: for a
  well-typed program, after every number of steps the two machines have the
  same observable trace and status, and neither has a memory error. The only
  difference between the two heaps is that the ARC machine's count on each
  cell is larger by its number of non-owning references in the elided
  machine (live borrows and borrowed parameters of every frame, and the
  pending no-op markers of the cleanup chain, which are real releases in the
  ARC machine).
-/
import Tauraro.Safety

namespace Tauraro

mutual
def arcS : Stmt → Stmt
  | .borrow b x => .dup b x
  | .endb b => .drop b
  | .mborrow b x => .dup b x
  | .mwrite b n => .write b n
  | .endmb b => .drop b
  | .ite x s1 s2 => .ite x (arcL s1) (arcL s2)
  | .loop x body => .loop x (arcL body)
  | .lend x body => .lend x (arcL body)
  | s => s
def arcL : List Stmt → List Stmt
  | [] => []
  | s :: ss => arcS s :: arcL ss
end

theorem arcL_append (a b : List Stmt) : arcL (a ++ b) = arcL a ++ arcL b := by
  induction a with
  | nil => simp [arcL]
  | cons s ss ih => simp [arcL, ih]

theorem arcS_isLend (s : Stmt) : (arcS s).isLend = s.isLend := by
  cases s <;> simp [arcS, Stmt.isLend]

theorem atLend_arcL (k : List Stmt) : atLend (arcL k) = arcL (atLend k) := by
  induction k with
  | nil => simp [arcL, atLend]
  | cons s k ih =>
    simp only [arcL, atLend, arcS_isLend]
    split <;> simp [arcL, ih]

theorem arcL_dropfs (ds : List Var) (k : List Stmt) :
    arcL (ds.map .dropf ++ k) = ds.map .dropf ++ arcL k := by
  induction ds with
  | nil => rfl
  | cons d ds ih => simp [arcL, arcS, ih]

def arcMode : Mode → Mode
  | .bor => .cpy
  | m => m

def arcPM (pm : Var × Mode) : Var × Mode := (pm.1, arcMode pm.2)

def arcFn (fd : FnDef) : FnDef := ⟨fd.params.map arcPM, arcL fd.body⟩

def arcF (F : FnTab) : FnTab := fun f => (F f).map arcFn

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

/-! ## The simulation relation -/

def tr (p : Slot) : Slot := (p.1, true)

def trR (R : Var → Option Slot) : Var → Option Slot := fun x => (R x).map tr

def trF (f : Frame) : Frame := ⟨trR f.R, arcL f.k, f.dst⟩

/-- Excess count of a cell in the ARC machine: the non-owning references to it
    in the elided machine (running frame, suspended frames, pending markers). -/
def exc (N : Nat) (s : St) (a : Addr) : Nat :=
  bors N s.R a + stkBors N s.stk a + s.pend.count (a, false)

structure SimSt (N : Nat) (s s' : St) : Prop where
  next : s'.next = s.next
  out  : s'.out = s.out
  pend : s'.pend = s.pend.map tr
  R    : ∀ x, s'.R x = (s.R x).map tr
  stk  : s'.stk = s.stk.map trF
  H    : ∀ a, s'.H a = (s.H a).map (fun c => { c with rc := c.rc + exc N s a })

def Rel (F : FnTab) (N : Nat) (Γf : Ctx) : Conf → Conf → Prop
  | .run s k, .run s' k' => Good F N Γf (.run s k) ∧ k' = arcL k ∧ SimSt N s s'
  | .abort, .abort => True
  | _, _ => False

/-! ## Helper lemmas -/

theorem bors_upd_same {N : Nat} {y : Var} (hy : y < N) {R : Var → Option Slot}
    {v : Option Slot} (h1 : ∀ a, R y ≠ some (a, false)) (h2 : ∀ a, v ≠ some (a, false))
    (a : Addr) : bors N (upd R y v) a = bors N R a := by
  have := bors_upd hy R v a
  simp only [if_neg (h1 a), if_neg (h2 a)] at this
  omega

theorem R_upd_sim {R R' : Var → Option Slot}
    (hR : ∀ x, R' x = (R x).map tr) (y : Var) (v : Option Slot) :
    ∀ x, upd R' y (v.map tr) x = (upd R y v x).map tr := by
  intro x
  by_cases e : x = y
  · subst e; simp
  · rw [upd_other _ _ e, upd_other _ _ e]; exact hR x

theorem trR_upd (R : Var → Option Slot) (y : Var) (v : Option Slot) :
    upd (trR R) y (v.map tr) = trR (upd R y v) := by
  funext x; exact R_upd_sim (fun _ => rfl) y v x

theorem fldPend_tr (c : Cell) : (fldPend c).map tr = fldPend c := by
  unfold fldPend; cases c.fld <;> rfl

theorem elemsPend_tr (c : Cell) : (elemsPend c).map tr = elemsPend c := by
  unfold elemsPend; induction c.elems with
  | nil => rfl
  | cons b bs ih => simp [tr, ih]

theorem entriesPend_tr (c : Cell) : (entriesPend c).map tr = entriesPend c := by
  unfold entriesPend; induction (entryAddrs c.entries) with
  | nil => rfl
  | cons b bs ih => simp [tr, ih]

theorem setPend_tr (c : Cell) : (setPend c).map tr = setPend c := by
  unfold setPend; induction (setAddrs c.setElems) with
  | nil => rfl
  | cons b bs ih => simp [tr, ih]

theorem gluePend_tr (c : Cell) : (gluePend c).map tr = gluePend c := by
  unfold gluePend
  rw [List.map_append, List.map_append, List.map_append, fldPend_tr, elemsPend_tr, entriesPend_tr, setPend_tr]

theorem exc_eq {N : Nat} {s t : St} (hR : ∀ a, bors N t.R a = bors N s.R a)
    (hstk : t.stk = s.stk) (hp : ∀ a, t.pend.count (a, false) = s.pend.count (a, false))
    (a : Addr) : exc N t a = exc N s a := by
  unfold exc; rw [hR, hstk, hp]

theorem stkBors_pos {N : Nat} : ∀ {stk : List Frame} {a : Addr}, 1 ≤ stkBors N stk a →
    ∃ f ∈ stk, ∃ x, f.R x = some (a, false)
  | [], _, h => by simp [stkBors] at h
  | f :: fs, a, h => by
    simp only [stkBors] at h
    by_cases hb : 1 ≤ bors N f.R a
    · obtain ⟨x, _, hx⟩ := List.countP_pos_iff.mp (show 0 < bors N f.R a by omega)
      exact ⟨f, List.Mem.head _, x, by simpa using hx⟩
    · obtain ⟨g, hg, x, hx⟩ := stkBors_pos (stk := fs) (a := a) (show 1 ≤ stkBors N fs a by omega)
      exact ⟨g, List.Mem.tail _ hg, x, hx⟩

/-- A cell with no owning local in any frame has no non-owning reference
    either: every borrow has a live lender in its own frame, every borrowed
    parameter a live owner in a frame below, every pending marker an owner. -/
theorem exc_zero {F N Γf Γ} {s : St} {a : Addr} (hctx : CtxOK N Γ s.R)
    (hpar : ParOK N Γ s.R s.stk)
    (hmark : ∀ a, (a, false) ∈ s.pend → 1 ≤ owners N s.R a + stkOwners N s.stk a)
    (hfr : FramesOK F N Γf s.stk) (h0 : owners N s.R a + stkOwners N s.stk a = 0) :
    exc N s a = 0 := by
  have hb : bors N s.R a = 0 := by
    unfold bors
    rw [List.countP_eq_zero]
    intro b _ hb
    simp at hb
    cases hg : Γ b with
    | none => rw [hctx.ctxNone b hg] at hb; cases hb
    | some t =>
      cases t with
      | own => obtain ⟨a', ha'⟩ := hctx.ctxOwn b hg; rw [ha'] at hb; cases hb
      | bor l =>
        obtain ⟨a', h1, _, h3⟩ := hctx.ctxBor b l hg
        rw [h1] at hb; cases hb
        have := owners_pos (hctx.lt h3) h3
        omega
      | mbor l =>
        obtain ⟨a', h1, _, h3, _⟩ := hctx.ctxMBor b l hg
        rw [h1] at hb; cases hb
        have := owners_pos (hctx.lt h3) h3
        omega
      | par =>
        obtain ⟨a', h1, h2⟩ := hpar b hg
        rw [h1] at hb; cases hb; omega
      | may => rcases hctx.ctxMay b hg with h' | ⟨a', h'⟩ <;> rw [h'] at hb <;> cases hb
  have hs : stkBors N s.stk a = 0 := by
    apply Classical.byContradiction; intro hn
    obtain ⟨f, hf, x, hx⟩ := stkBors_pos (N := N) (stk := s.stk) (a := a) (show 1 ≤ stkBors N s.stk a by omega)
    have := hfr.slot_owned f hf x a false hx
    omega
  have hp : s.pend.count (a, false) = 0 := by
    apply Classical.byContradiction; intro hn
    have := hmark a (List.count_pos_iff.mp (by omega))
    omega
  unfold exc; omega

theorem Inv.exc_dead {F N Γf Γ s} (hI : Inv N Γ s) (hfr : FramesOK F N Γf s.stk) {a : Addr}
    (ha : s.H a = none) : exc N s a = 0 := by
  apply exc_zero hI.ctx hI.par hI.mark hfr
  have := hI.rcEq a
  simp [rcOf, ha, refs] at this
  omega

theorem cell_rc_eq {c : Cell} {m n : Nat} (h : m = n) :
    ({ c with rc := m } : Cell) = { c with rc := n } := by rw [h]

/-- Releasing in lock-step: if the elided machine's release does not free a
    cell with non-owning references, the ARC machine's release yields a
    related state. -/
theorem release_sim {N : Nat} {s s' t : St} {a : Addr} {c : Cell} (hS : SimSt N s s')
    (hc : s.H a = some c) (hb : c.rc ≤ 1 → exc N s a = 0) (hpos : 1 ≤ c.rc)
    (hr : release s a = some t) : ∃ t', release s' a = some t' ∧ SimSt N t t' := by
  have hc' : s'.H a = some { c with rc := c.rc + exc N s a } := by rw [hS.H a, hc]; rfl
  unfold release at hr ⊢
  simp only [hc] at hr
  simp only [hc']
  by_cases hle : c.rc ≤ 1
  · have h0 := hb hle
    rw [if_pos hle] at hr
    cases hr
    rw [if_pos (by first | omega | (simp; omega))]
    have hE : ∀ a', exc N { s with H := upd s.H a none, pend := gluePend c ++ s.pend } a' =
        exc N s a' := exc_eq (fun _ => rfl) rfl (fun a' => count_gluePend_false c s.pend a')
    refine ⟨_, rfl, hS.next, hS.out, ?_, hS.R, hS.stk, ?_⟩
    · show gluePend c ++ s'.pend = (gluePend c ++ s.pend).map tr
      rw [List.map_append, gluePend_tr, hS.pend]
    · intro a'
      rw [hE a']
      show upd s'.H a none a' = (upd s.H a none a').map _
      by_cases e : a' = a
      · subst e; simp
      · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'
  · rw [if_neg hle] at hr
    cases hr
    rw [if_neg (by first | omega | (simp; omega))]
    refine ⟨_, rfl, hS.next, hS.out, hS.pend, hS.R, hS.stk, ?_⟩
    intro a'
    show upd s'.H a _ a' = (upd s.H a _ a').map (fun c => { c with rc := c.rc + exc N s a' })
    by_cases e : a' = a
    · subst e; simp only [upd_same, Option.map_some', Option.some.injEq]
      apply cell_rc_eq; first | omega | (simp; omega)
    · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'

theorem H_sim_E {H H' : Addr → Option Cell} {E E1 : Addr → Nat}
    (hH : ∀ a, H' a = (H a).map (fun c => { c with rc := c.rc + E a }))
    (hE : ∀ a, E1 a = E a) :
    ∀ a, H' a = (H a).map (fun c => { c with rc := c.rc + E1 a }) := by
  intro a; rw [hH a, hE a]

/-- Updating one heap cell identically in both machines. -/
theorem H_upd_simE {H H' : Addr → Option Cell} {E E1 : Addr → Nat}
    (hH : ∀ a, H' a = (H a).map (fun c => { c with rc := c.rc + E a }))
    (hE : ∀ a, E1 a = E a) (p : Addr) (c : Cell) :
    ∀ a, upd H' p (some { c with rc := c.rc + E p }) a =
      (upd H p (some c) a).map (fun c => { c with rc := c.rc + E1 a }) := by
  intro a
  by_cases e : a = p
  · subst e; simp [hE]
  · rw [upd_other _ _ e, upd_other _ _ e, hH a, hE a]

/-! ## Argument passing in lock-step -/

theorem bind_sim {N : Nat} (C : Addr → Nat) : ∀ (ps : List ((Var × Mode) × Var))
    (s s' : St) (Rc Rc' : Var → Option Slot) (s1 : St) (Rc1 : Var → Option Slot),
    bindArgs s Rc ps = some (s1, Rc1) →
    (∀ x, s'.R x = (s.R x).map tr) → (∀ p, Rc' p = (Rc p).map tr) →
    (∀ a, s'.H a = (s.H a).map (fun c => { c with rc := c.rc + (bors N s.R a + bors N Rc a + C a) })) →
    (∀ x p, s.R x = some p → x < N) →
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) →
    (∀ q ∈ ps, Rc q.1.1 = none ∧ q.1.1 < N) → (ps.map (·.1.1)).Nodup →
    ∃ s1' Rc1', bindArgs s' Rc' (ps.map (Prod.map arcPM id)) = some (s1', Rc1') ∧
      (∀ x, s1'.R x = (s1.R x).map tr) ∧ (∀ p, Rc1' p = (Rc1 p).map tr) ∧
      (∀ a, s1'.H a = (s1.H a).map
        (fun c => { c with rc := c.rc + (bors N s1.R a + bors N Rc1 a + C a) })) ∧
      s1'.next = s'.next ∧ s1'.out = s'.out ∧ s1'.pend = s'.pend ∧ s1'.stk = s'.stk ∧
      s1.next = s.next ∧ s1.out = s.out ∧ s1.pend = s.pend ∧ s1.stk = s.stk
  | [], s, s', Rc, Rc', s1, Rc1, h, hR, hRc, hH, _, _, _, _ => by
    simp only [bindArgs, Option.some.injEq, Prod.mk.injEq] at h
    obtain ⟨rfl, rfl⟩ := h
    exact ⟨s', Rc', rfl, hR, hRc, hH, rfl, rfl, rfl, rfl, rfl, rfl, rfl, rfl⟩
  | ((p, m), x) :: rest, s, s', Rc, Rc', s1, Rc1, h, hR, hRc, hH, hlt, hlive, hps, hnd => by
    obtain ⟨hRcp, hpN⟩ := hps _ (List.Mem.head _)
    have hps' : ∀ q ∈ rest, q.1.1 ≠ p := by
      intro q hq e
      simp only [List.map_cons, List.nodup_cons] at hnd
      exact hnd.1 (List.mem_map.mpr ⟨q, hq, e⟩)
    have hnd' : (rest.map (·.1.1)).Nodup := by
      simp only [List.map_cons, List.nodup_cons] at hnd; exact hnd.2
    have hpsr : ∀ q ∈ rest, ∀ v, upd Rc p v q.1.1 = none ∧ q.1.1 < N := by
      intro q hq v
      rw [upd_other _ _ (hps' q hq)]; exact hps q (List.Mem.tail _ hq)
    simp only [List.map_cons, Prod.map, id, arcPM]
    cases m with
    | mov =>
      cases hRx : s.R x with
      | none => simp [bindArgs, hRx] at h
      | some sl =>
      obtain ⟨a, β⟩ := sl
      cases β with
      | false => simp [bindArgs, hRx] at h
      | true =>
        simp only [bindArgs, hRx] at h
        have hxN := hlt x _ hRx
        have hRx' : s'.R x = some (a, true) := by rw [hR x, hRx]; rfl
        have hb1 := bors_upd_same (v := none) hxN (R := s.R) (by simp [hRx]) (by simp)
        have hb2 := bors_upd_same (v := some (a, true)) hpN (R := Rc) (by simp [hRcp]) (by simp)
        obtain ⟨s1', Rc1', hbind, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11⟩ :=
          bind_sim C rest { s with R := upd s.R x none } { s' with R := upd s'.R x none }
            (upd Rc p (some (a, true))) (upd Rc' p (some (a, true))) s1 Rc1 h
            (R_upd_sim hR x none) (R_upd_sim hRc p (some (a, true)))
            (by intro a'; rw [hb1, hb2]; exact hH a')
            (by
              intro y q hy
              by_cases e : y = x
              · subst e; simp at hy
              · change upd s.R x none y = some q at hy
                rw [upd_other _ _ e] at hy
                exact hlt y q hy)
            (by
              intro y a' β hy
              by_cases e : y = x
              · subst e; simp at hy
              · change upd s.R x none y = some (a', β) at hy
                rw [upd_other _ _ e] at hy
                exact hlive y a' β hy)
            (fun q hq => hpsr q hq _) hnd'
        refine ⟨s1', Rc1', ?_, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11⟩
        simp only [bindArgs, arcMode, hRx']
        exact hbind
    | cpy =>
      cases hRx : s.R x with
      | none => simp [bindArgs, hRx] at h
      | some sl =>
        obtain ⟨a, β⟩ := sl
        cases hc : s.H a with
        | none => simp [bindArgs, hRx, hc] at h
        | some c =>
          simp only [bindArgs, hRx, hc] at h
          have hRx' : s'.R x = some (a, true) := by rw [hR x, hRx]; rfl
          have hc' : s'.H a = some { c with rc := c.rc + (bors N s.R a + bors N Rc a + C a) } := by
            rw [hH a, hc]; rfl
          have hb2 := bors_upd_same (v := some (a, true)) hpN (R := Rc) (by simp [hRcp]) (by simp)
          obtain ⟨s1', Rc1', hbind, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11⟩ :=
            bind_sim C rest { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
              { s' with H := upd s'.H a (some { c with rc := c.rc + (bors N s.R a + bors N Rc a + C a) + 1 }) }
              (upd Rc p (some (a, true))) (upd Rc' p (some (a, true))) s1 Rc1 h
              hR (R_upd_sim hRc p (some (a, true)))
              (by
                intro a'
                show upd s'.H a _ a' = (upd s.H a _ a').map _
                by_cases e : a' = a
                · subst e; simp only [upd_same, Option.map_some', Option.some.injEq]
                  apply cell_rc_eq; rw [hb2]; omega
                · rw [upd_other _ _ e, upd_other _ _ e, hH a', hb2])
              hlt
              (by
                intro y a' β' hy
                show ∃ c', upd s.H a _ a' = some c'
                by_cases e : a' = a
                · subst e; exact ⟨_, upd_same _ _ _⟩
                · rw [upd_other _ _ e]; exact hlive y a' β' hy)
              (fun q hq => hpsr q hq _) hnd'
          refine ⟨s1', Rc1', ?_, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11⟩
          simp only [bindArgs, arcMode, hRx', hc']
          exact hbind
    | bor =>
      cases hRx : s.R x with
      | none => simp [bindArgs, hRx] at h
      | some sl =>
        obtain ⟨a, β⟩ := sl
        simp only [bindArgs, hRx] at h
        obtain ⟨c, hc⟩ := hlive x a β hRx
        have hRx' : s'.R x = some (a, true) := by rw [hR x, hRx]; rfl
        have hc' : s'.H a = some { c with rc := c.rc + (bors N s.R a + bors N Rc a + C a) } := by
          rw [hH a, hc]; rfl
        have hbu := bors_upd hpN Rc (some (a, false))
        obtain ⟨s1', Rc1', hbind, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11⟩ :=
          bind_sim C rest s
            { s' with H := upd s'.H a (some { c with rc := c.rc + (bors N s.R a + bors N Rc a + C a) + 1 }) }
            (upd Rc p (some (a, false))) (upd Rc' p (some (a, true))) s1 Rc1 h
            hR (R_upd_sim hRc p (some (a, false)))
            (by
              intro a'
              show upd s'.H a _ a' = _
              have h2 := hbu a'
              rw [hRcp] at h2
              by_cases e : a' = a
              · subst e; simp at h2; rw [hc]; simp only [upd_same, Option.map_some']
                congr 1; apply cell_rc_eq; omega
              · rw [upd_other _ _ e, hH a']
                simp [Ne.symm e] at h2; rw [h2])
            hlt hlive (fun q hq => hpsr q hq _) hnd'
        refine ⟨s1', Rc1', ?_, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11⟩
        simp only [bindArgs, arcMode, hRx', hc']
        exact hbind


/-! ## The simulation step -/

theorem SimSt.of_exc {N : Nat} {t t' : St} (E : Addr → Nat) (hE : ∀ a, exc N t a = E a)
    (h1 : t'.next = t.next) (h2 : t'.out = t.out) (h3 : t'.pend = t.pend.map tr)
    (h4 : ∀ x, t'.R x = (t.R x).map tr) (h5 : t'.stk = t.stk.map trF)
    (h6 : ∀ a, t'.H a = (t.H a).map (fun c => { c with rc := c.rc + E a })) : SimSt N t t' :=
  ⟨h1, h2, h3, h4, h5, H_sim_E h6 hE⟩

theorem slots_trR (N : Nat) (R : Var → Option Slot) : slots N (trR R) = (slots N R).map tr :=
  filterMap_map_opt _ _ _

/-- Dropping an owning, not-lent local in lock-step. -/
theorem drop_sim {F N Γf Γ} {s s' : St} (hI : Inv N Γ s) (hfr : FramesOK F N Γf s.stk)
    (hp : s.pend = []) (hS : SimSt N s s') {x : Var} {a : Addr}
    (hRx : s.R x = some (a, true)) (hnb : NoBor Γ x) {t : St}
    (hrel : release { s with R := upd s.R x none } a = some t) :
    ∃ t', release { s' with R := upd s'.R x none } a = some t' ∧ SimSt N t t' := by
  have hxN := hI.ctx.lt hRx
  obtain ⟨c, hc⟩ := hI.live_owner hRx
  have hb1 := bors_upd_same (v := none) hxN (R := s.R) (by simp [hRx]) (by simp)
  have hS1 : SimSt N { s with R := upd s.R x none } { s' with R := upd s'.R x none } :=
    SimSt.of_exc (exc N s) (exc_eq hb1 rfl (fun _ => rfl)) hS.next hS.out hS.pend
      (R_upd_sim hS.R x none) hS.stk hS.H
  refine release_sim hS1 (c := c) hc ?_ (hI.rcPos a c hc) hrel
  intro hle
  apply exc_zero (s := { s with R := upd s.R x none }) (hI.ctx.upd_none hnb) (hI.par.upd (by simp) _) (fun _ h => (nomark hp h).elim) hfr
  have ho := owners_upd hxN s.R none a
  rw [hRx, ind_some_pair] at ho
  simp at ho
  have h1 := hI.rcEq a
  simp [rcOf, hc, refs] at h1
  have := hI.rcPos a c hc
  show owners N (upd s.R x none) a + stkOwners N s.stk a = 0
  omega

/-- Re-testing a loop at its loop-end marker, in lock-step. -/
theorem sim_lend {F N Γf L Γi Γ Γe s s' x body k} (hl : LoopOK F N L Γi x body) (hs : Sub Γ Γi)
    (hK : KT F N L Γi k Γe) (ht : tgt Γf s.stk Γe) (hI : Inv N Γ s)
    (hfr : FramesOK F N Γf s.stk) (hS : SimSt N s s') :
    Rel F N Γf (exec F N s (.lend x body) k) (exec (arcF F) N s' (.lend x (arcL body)) (arcL k)) := by
  have hgood := lend_good hl hs hK ht hI hfr
  obtain ⟨hm, hΓx, _⟩ := hl
  have hI2 := hI.sub hs hm
  obtain ⟨a, β, c, hRx, hc⟩ := hI2.slot hΓx
  have hR' : s'.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
  have hH' : s'.H a = some { c with rc := c.rc + exc N s a } := by rw [hS.H a, hc]; rfl
  simp only [exec, hRx, hc, hR', hH'] at hgood ⊢
  by_cases hv : c.val ≠ 0
  · simp only [if_pos hv] at hgood ⊢
    exact ⟨hgood, by simp [arcL_append, arcL, arcS], hS⟩
  · simp only [if_neg hv] at hgood ⊢
    exact ⟨hgood, by simp [arcL_append], hS⟩

theorem sim_exec {F N Γf L Γ Γb Γe s s' i k tl} (hF : FnsOK F N) (hk : WTL F N L Γ (i :: k) Γb)
    (htl : Tl F N L Γb tl Γe) (ht : tgt Γf s.stk Γe) (hI : Inv N Γ s)
    (hfr : FramesOK F N Γf s.stk) (hp : s.pend = []) (hS : SimSt N s s') :
    Rel F N Γf (exec F N s i (k ++ tl)) (exec (arcF F) N s' (arcS i) (arcL (k ++ tl))) := by
  have hgood := exec_good hF hk htl ht hI hfr hp
  have lookR : ∀ {x a β}, s.R x = some (a, β) → s'.R x = some (a, true) := by
    intro x a β h; rw [hS.R x, h]; rfl
  have lookH : ∀ {a c}, s.H a = some c → s'.H a = some { c with rc := c.rc + exc N s a } := by
    intro a c h; rw [hS.H a, h]; rfl
  cases hk with
  | @alloc _ _ _ x n _ hx hΓx hk =>
    simp only [exec, arcS] at hgood ⊢
    have hRx := hI.ctx.ctxNone x hΓx
    have hb := bors_upd_same (v := some (s.next, true)) hx (R := s.R) (by simp [hRx]) (by simp)
    have h0 : exc N s s.next = 0 := hI.exc_dead hfr (hI.heapBnd _ (Nat.le_refl _))
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) ?_ hS.out hS.pend
      ?_ hS.stk ?_⟩
    · show s'.next + 1 = s.next + 1; rw [hS.next]
    · show ∀ x', upd s'.R x (some (s'.next, true)) x' = (upd s.R x (some (s.next, true)) x').map tr
      rw [hS.next]; exact R_upd_sim hS.R x (some (s.next, true))
    · intro a
      show upd s'.H s'.next _ a = (upd s.H s.next _ a).map _
      rw [hS.next]
      by_cases e : a = s.next
      · subst e; simp [h0]
      · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a
  | @dup _ _ _ x y _ hy hΓy hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    have hRy := hI.ctx.ctxNone y hΓy
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    have hb := bors_upd_same (v := some (a, true)) hy (R := s.R) (by simp [hRy]) (by simp)
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
      hS.pend (R_upd_sim hS.R y (some (a, true))) hS.stk ?_⟩
    show ∀ a', upd s'.H a (some { c with rc := c.rc + exc N s a + 1 }) a' = _
    have := H_upd_simE hS.H (fun _ => rfl) a { c with rc := c.rc + 1 }
    simp only [Nat.add_right_comm c.rc 1] at this
    exact this
  | @mov _ _ _ x y _ hy hΓy hΓx hnb hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [exec, arcS, hRx, lookR hRx] at hgood ⊢
    have hxN := hI.ctx.lt hRx
    have hRy := hI.ctx.ctxNone y hΓy
    have hb1 := bors_upd_same (v := none) hxN (R := s.R) (by simp [hRx]) (by simp)
    have hb2 := bors_upd_same (v := some (a, true)) hy (R := upd s.R x none)
      (by simp [upd_none_at hRy]) (by simp)
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq (fun a' => by rw [hb2, hb1]) rfl
      (fun _ => rfl)) hS.next hS.out hS.pend ?_ hS.stk hS.H⟩
    show ∀ x', upd (upd s'.R x none) y (some (a, true)) x' = _
    exact R_upd_sim (R_upd_sim hS.R x none) y (some (a, true))
  | @drop _ _ _ x _ hΓx hnb hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    cases hrel : release { s with R := upd s.R x none } a with
    | none =>
      simp only [exec, hRx, hrel] at hgood; exact absurd hgood id
    | some t =>
      obtain ⟨t', hrel', hSt⟩ := drop_sim hI hfr hp hS hRx hnb hrel
      simp only [exec, arcS, hRx, lookR hRx, hrel, hrel'] at hgood ⊢
      exact ⟨hgood, rfl, hSt⟩
  | @borrow _ _ _ b x _ hb hΓb hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hRb := hI.ctx.ctxNone b hΓb
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    have hbu := bors_upd hb s.R (some (a, false))
    refine ⟨hgood, rfl, SimSt.of_exc (fun a' => exc N s a' + if a' = a then 1 else 0) ?_
      hS.next hS.out hS.pend (R_upd_sim hS.R b (some (a, false))) hS.stk ?_⟩
    · intro a'
      have h2 := hbu a'
      rw [hRb] at h2
      show bors N (upd s.R b (some (a, false))) a' + stkBors N s.stk a' + s.pend.count (a', false) =
        exc N s a' + _
      unfold exc
      by_cases e : a' = a
      · subst e; simp at h2 ⊢; omega
      · simp [Ne.symm e, e] at h2 ⊢; omega
    · intro a'
      show upd s'.H a _ a' = _
      by_cases e : a' = a
      · subst e; simp [hc]; omega
      · rw [upd_other _ _ e, hS.H a']; simp [e]
  | @endb _ _ _ b l _ hΓb hk =>
    obtain ⟨a, hRb, hΓl, hRl⟩ := hI.ctx.ctxBor b l hΓb
    have hbN := hI.ctx.lt hRb
    obtain ⟨c, hc⟩ := hI.live_owner hRl
    have hbpos := bors_pos hbN hRb
    have hcpos := hI.rcPos a c hc
    have hbu := bors_upd hbN s.R none
    simp only [exec, arcS, hRb, lookR hRb] at hgood ⊢
    have hc' : s'.H a = some { c with rc := c.rc + exc N s a } := lookH hc
    have hexc : 1 ≤ exc N s a := by unfold exc; omega
    have : release { s' with R := upd s'.R b none } a =
        some { s' with R := upd s'.R b none,
                       H := upd s'.H a (some { c with rc := c.rc + exc N s a - 1 }) } := by
      unfold release; simp only [hc']; rw [if_neg (by first | omega | (simp; omega))]
    simp only [this]
    refine ⟨hgood, rfl, SimSt.of_exc (fun a' => exc N s a' - if a' = a then 1 else 0) ?_
      hS.next hS.out hS.pend (R_upd_sim hS.R b none) hS.stk ?_⟩
    · intro a'
      have h2 := hbu a'
      rw [hRb] at h2
      show bors N (upd s.R b none) a' + stkBors N s.stk a' + s.pend.count (a', false) =
        exc N s a' - _
      unfold exc
      by_cases e : a' = a
      · subst e; simp at h2 ⊢; omega
      · simp [Ne.symm e, e] at h2 ⊢ <;> omega
    · intro a'
      show upd s'.H a _ a' = _
      by_cases e : a' = a
      · subst e; simp [hc] <;> omega
      · rw [upd_other _ _ e, hS.H a']; simp [e]
  | print hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    refine ⟨hgood, rfl, hS.next, ?_, hS.pend, hS.R, hS.stk, hS.H⟩
    show c.val :: s'.out = c.val :: s.out
    rw [hS.out]
  | @write _ _ _ x n _ hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (fun _ => rfl) hS.next hS.out hS.pend hS.R hS.stk ?_⟩
    exact H_upd_simE hS.H (fun _ => rfl) a { c with val := n }
  | @store _ _ _ x y _ hΓx _ hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hyN := hI.ctx.lt hRy
    simp only [exec, arcS, hRx, hRy, hc, lookR hRx, lookR hRy, lookH hc] at hgood ⊢
    have hb := bors_upd_same (v := none) hyN (R := s.R) (by simp [hRy]) (by simp)
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s)
      (exc_eq hb rfl (fun a' => count_fldPend_false c s.pend a')) hS.next hS.out ?_
      (R_upd_sim hS.R y none) hS.stk ?_⟩
    · show fldPend c ++ s'.pend = (fldPend c ++ s.pend).map tr
      rw [List.map_append, fldPend_tr, hS.pend]
    · exact H_upd_simE hS.H (fun _ => rfl) a { c with fld := some b }
  | @load _ _ _ x y _ hy hΓy hΓx hk =>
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
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
        hS.pend (R_upd_sim hS.R y (some (b, true))) hS.stk ?_⟩
      show ∀ a', upd s'.H b (some { cb with rc := cb.rc + exc N s b + 1 }) a' = _
      have := H_upd_simE hS.H (fun _ => rfl) b { cb with rc := cb.rc + 1 }
      simp only [Nat.add_right_comm cb.rc 1] at this
      exact this
  | @ite _ _ _ _ _ _ x s1 s2 _ hΓx h1 h2 hs1 hs2 hm hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    by_cases hv : c.val ≠ 0
    · simp only [if_pos hv] at hgood ⊢
      exact ⟨hgood, by simp [arcL_append, arcL, arcS], hS⟩
    · simp only [if_neg hv] at hgood ⊢
      exact ⟨hgood, by simp [arcL_append, arcL, arcS], hS⟩
  | @loop _ _ _ _ _ x body _ hs hm hΓx hb hsb hk =>
    have hI2 := hI.sub hs hm
    obtain ⟨a, β, c, hRx, hc⟩ := hI2.slot hΓx
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    by_cases hv : c.val ≠ 0
    · simp only [if_pos hv] at hgood ⊢
      exact ⟨hgood, by simp [arcL_append, arcL, arcS], hS⟩
    · simp only [if_neg hv] at hgood ⊢
      exact ⟨hgood, rfl, hS⟩
  | @dropf _ _ _ x _ hcase hnb hk =>
    cases hRx : s.R x with
    | none =>
      have hRx' : s'.R x = none := by rw [hS.R x, hRx]; rfl
      simp only [exec, arcS, hRx, hRx'] at hgood ⊢
      exact ⟨hgood, rfl, hS⟩
    | some sl =>
      obtain ⟨a, β⟩ := sl
      cases β with
      | false =>
        simp only [exec, hRx] at hgood; exact absurd hgood id
      | true =>
        cases hrel : release { s with R := upd s.R x none } a with
        | none =>
          simp only [exec, hRx, hrel] at hgood; exact absurd hgood id
        | some t =>
          obtain ⟨t', hrel', hSt⟩ := drop_sim hI hfr hp hS hRx hnb hrel
          simp only [exec, arcS, hRx, lookR hRx, hrel, hrel'] at hgood ⊢
          exact ⟨hgood, rfl, hSt⟩
  | nop _ _ _ =>
    simp only [exec, arcS] at hgood ⊢
    exact ⟨hgood, rfl, hS⟩
  | @call _ _ _ dst f args _ fd hf hlen hargs hdst hΓd hk' =>
    obtain ⟨hnd, hpN, _⟩ := hF f fd hf
    have hfA : arcF F f = some (arcFn fd) := by simp [arcF, hf]
    have hlenA : (arcFn fd).params.length = args.length := by simp [arcFn, hlen]
    have hzip : (arcFn fd).params.zip args = (fd.params.zip args).map (Prod.map arcPM id) := by
      simp only [arcFn]; rw [List.zip_map_left]
    have hmap1 : (fd.params.zip args).map (·.1.1) = fd.params.map Prod.fst := by
      calc (fd.params.zip args).map (·.1.1) = ((fd.params.zip args).map (·.1)).map Prod.fst := by
            rw [List.map_map]; rfl
        _ = _ := by rw [List.map_fst_zip _ _ (by omega)]
    cases hbind : bindArgs s (fun _ => none) (fd.params.zip args) with
    | none =>
      simp only [exec, hf, hlen, if_true, hbind] at hgood; exact absurd hgood id
    | some r =>
      obtain ⟨s1, Rc1⟩ := r
      obtain ⟨s1', Rc1', hbind', r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11⟩ :=
        bind_sim (N := N) (fun a => stkBors N s.stk a + s.pend.count (a, false))
          (fd.params.zip args) s s' (fun _ => none) (fun _ => none) s1 Rc1 hbind hS.R
          (fun _ => rfl)
          (by
            intro a
            have h0 : bors N (fun _ => none) a = 0 := by simp [bors]
            rw [hS.H a, h0]
            unfold exc
            congr 1; funext c; congr 1; dsimp only; omega)
          (fun x p h => hI.ctx.lt h) (fun x a β h => hI.live_slot h)
          (fun q hq => ⟨rfl, hpN q.1 (List.of_mem_zip hq).1⟩) (by rw [hmap1]; exact hnd)
      have hA : arcS (Stmt.call dst f args) = Stmt.call dst f args := rfl
      rw [hA]
      simp only [exec, hf, hfA, hlen, hlenA, if_true, hbind, hzip, hbind'] at hgood ⊢
      refine ⟨hgood, rfl, SimSt.of_exc
        (fun a => bors N s1.R a + bors N Rc1 a + (stkBors N s.stk a + s.pend.count (a, false)))
        ?_ ?_ ?_ ?_ r2 ?_ r3⟩
      · intro a
        show bors N Rc1 a + stkBors N (⟨s1.R, k ++ tl, dst⟩ :: s1.stk) a + s1.pend.count (a, false) = _
        simp only [stkBors, r11, r10]; omega
      · show s1'.next = s1.next; rw [r4, r8, hS.next]
      · show s1'.out = s1.out; rw [r5, r9, hS.out]
      · show s1'.pend = s1.pend.map tr; rw [r6, r10, hS.pend]
      · show ⟨s1'.R, arcL (k ++ tl), dst⟩ :: s1'.stk = (⟨s1.R, k ++ tl, dst⟩ :: s1.stk).map trF
        rw [r7, r11, hS.stk]
        have : s1'.R = trR s1.R := funext r1
        rw [this]; rfl
  | @ret _ _ _ x _ hown hnb _ =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hown
    have hxN := hI.ctx.lt hRx
    have hbx := bors_upd_same (v := none) hxN (R := s.R) (by simp [hRx]) (by simp)
    have hupd : upd s'.R x none = trR (upd s.R x none) := by
      funext y; exact R_upd_sim hS.R x none y
    have hA : arcS (Stmt.ret x) = Stmt.ret x := rfl
    rw [hA]
    simp only [exec, hRx, lookR hRx] at hgood ⊢
    cases hst : s.stk with
    | cons f fs =>
      have hst' : s'.stk = trF f :: fs.map trF := by rw [hS.stk, hst]; rfl
      have hfr' := hfr
      rw [hst] at hfr'
      obtain ⟨⟨_, Γc, _, hdN, hΓcd, _, _, hctxf, _⟩, _⟩ := hfr'
      have hRd := hctxf.ctxNone _ hΓcd
      have hbd := bors_upd_same (v := some (a, true)) hdN (R := f.R) (by simp [hRd]) (by simp)
      simp only [hst, hst'] at hgood ⊢
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s) ?_ hS.next hS.out ?_ ?_ rfl hS.H⟩
      · intro a'
        show bors N (upd f.R f.dst (some (a, true))) a' + stkBors N fs a' +
          (slots N (upd s.R x none) ++ s.pend).count (a', false) = exc N s a'
        unfold exc
        rw [List.count_append, count_slots_false, hbd, hbx, hst]
        simp only [stkBors]; omega
      · show slots N (upd s'.R x none) ++ s'.pend = (slots N (upd s.R x none) ++ s.pend).map tr
        rw [hupd, slots_trR, hS.pend, List.map_append]
      · show ∀ y, upd (trR f.R) f.dst (some (a, true)) y = (upd f.R f.dst (some (a, true)) y).map tr
        exact R_upd_sim (fun _ => rfl) f.dst (some (a, true))
    | nil =>
      have hst' : s'.stk = [] := by rw [hS.stk, hst]; rfl
      simp only [hst, hst'] at hgood ⊢
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s) ?_ hS.next hS.out ?_ (fun _ => rfl) ?_ hS.H⟩
      · intro a'
        show bors N (fun _ => none) a' + stkBors N [] a' +
          (slots N s.R ++ s.pend).count (a', false) = exc N s a'
        unfold exc
        have h0 : bors N (fun _ => none) a' = 0 := by simp [bors]
        rw [List.count_append, count_slots_false, h0, hst]
        simp only [stkBors]; omega
      · show slots N s'.R ++ s'.pend = (slots N s.R ++ s.pend).map tr
        have : s'.R = trR s.R := funext hS.R
        rw [this, slots_trR, hS.pend, List.map_append]
      · rfl

  | @brk L0 Γi _ _ ds _ hnb hpar hsub hnl =>
    simp only [exec, arcS, atLend_arcL] at hgood ⊢
    cases h : atLend (k ++ tl) with
    | nil => simp only [h] at hgood; exact absurd hgood id
    | cons m k'' =>
      simp only [h, arcL] at hgood ⊢
      exact ⟨hgood, by rw [arcL_dropfs]; rfl, hS⟩
  | @cont L0 Γi _ _ ds _ hnb hpar hsub hnl =>
    simp only [exec, arcS, atLend_arcL] at hgood ⊢
    cases h : atLend (k ++ tl) with
    | nil => simp only [h] at hgood; exact absurd hgood id
    | cons m k'' =>
      simp only [h, arcL] at hgood ⊢
      exact ⟨hgood, by rw [arcL_dropfs]; rfl, hS⟩
  | @raise _ _ _ e x _ he hΓe hΓx hnb hnl =>
    simp only [exec, arcS] at hgood ⊢
    exact ⟨hgood, by simp [arcL, arcS], hS⟩
  | @qm _ _ _ r _ hown hnb hk =>
    obtain ⟨a, hRr⟩ := hI.ctx.ctxOwn r hown
    obtain ⟨c, hc⟩ := hI.live_owner hRr
    simp only [exec, arcS, hRr, hc, lookR hRr, lookH hc] at hgood ⊢
    by_cases hv : c.val ≠ 0
    · simp only [if_pos hv] at hgood ⊢
      exact ⟨hgood, by simp [arcL, arcS], hS⟩
    · simp only [if_neg hv] at hgood ⊢
      exact ⟨hgood, rfl, hS⟩
  | @lnew _ _ _ x _ hx hΓx hk =>
    simp only [exec, arcS] at hgood ⊢
    have hRx := hI.ctx.ctxNone x hΓx
    have hb := bors_upd_same (v := some (s.next, true)) hx (R := s.R) (by simp [hRx]) (by simp)
    have h0 : exc N s s.next = 0 := hI.exc_dead hfr (hI.heapBnd _ (Nat.le_refl _))
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) ?_ hS.out hS.pend
      ?_ hS.stk ?_⟩
    · show s'.next + 1 = s.next + 1; rw [hS.next]
    · show ∀ x', upd s'.R x (some (s'.next, true)) x' = (upd s.R x (some (s.next, true)) x').map tr
      rw [hS.next]; exact R_upd_sim hS.R x (some (s.next, true))
    · intro a
      show upd s'.H s'.next _ a = (upd s.H s.next _ a).map _
      rw [hS.next]
      by_cases e : a = s.next
      · subst e; simp [h0]
      · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a
  | @lpush _ _ _ x y _ hΓx _ hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hyN := hI.ctx.lt hRy
    simp only [exec, arcS, hRx, hRy, hc, lookR hRx, lookR hRy, lookH hc] at hgood ⊢
    have hb := bors_upd_same (v := none) hyN (R := s.R) (by simp [hRy]) (by simp)
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
      hS.pend (R_upd_sim hS.R y none) hS.stk ?_⟩
    exact H_upd_simE hS.H (fun _ => rfl) a { c with elems := c.elems ++ [b] }
  | @lget _ _ _ y x i _ hy hΓy hΓx hΓi hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    obtain ⟨ai, βi, ci, hRi, hci⟩ := hI.slot hΓi
    have hRy := hI.ctx.ctxNone y hΓy
    cases hget : c.elems[ci.val]? with
    | none =>
      simp only [exec, arcS, hRx, hRi, hc, hci, hget, lookR hRx, lookR hRi, lookH hc, lookH hci]
      trivial
    | some b =>
      have hmem : b ∈ c.elems := List.mem_of_getElem? hget
      obtain ⟨cb, hcb⟩ := hI.live_elem hc hmem
      simp only [exec, arcS, hRx, hRi, hc, hci, hget, hcb,
                 lookR hRx, lookR hRi, lookH hc, lookH hci, lookH hcb] at hgood ⊢
      have hb := bors_upd_same (v := some (b, true)) hy (R := s.R) (by simp [hRy]) (by simp)
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
        hS.pend (R_upd_sim hS.R y (some (b, true))) hS.stk ?_⟩
      show ∀ a', upd s'.H b (some { cb with rc := cb.rc + exc N s b + 1 }) a' = _
      have := H_upd_simE hS.H (fun _ => rfl) b { cb with rc := cb.rc + 1 }
      simp only [Nat.add_right_comm cb.rc 1] at this
      exact this
  | @lset _ _ _ x i y _ hΓx _ hΓi hΓy hnby hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨ai, βi, ci, hRi, hci⟩ := hI.slot hΓi
    obtain ⟨b, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hyN := hI.ctx.lt hRy
    cases hget : c.elems[ci.val]? with
    | none =>
      simp only [exec, arcS, hRx, hRi, hRy, hc, hci, hget,
                 lookR hRx, lookR hRi, lookR hRy, lookH hc, lookH hci]
      trivial
    | some old =>
      simp only [exec, arcS, hRx, hRi, hRy, hc, hci, hget,
                 lookR hRx, lookR hRi, lookR hRy, lookH hc, lookH hci] at hgood ⊢
      have hb := bors_upd_same (v := none) hyN (R := s.R) (by simp [hRy]) (by simp)
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s)
        (exc_eq hb rfl (fun a' => by simp [List.count_cons])) hS.next hS.out ?_
        (R_upd_sim hS.R y none) hS.stk ?_⟩
      · show (old, true) :: s'.pend = ((old, true) :: s.pend).map tr
        simp [tr, hS.pend]
      · exact H_upd_simE hS.H (fun _ => rfl) a { c with elems := c.elems.set ci.val b }
  | @lpop _ _ _ y x _ hy hΓy hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hRy := hI.ctx.ctxNone y hΓy
    cases hlast : c.elems.getLast? with
    | none =>
      simp only [exec, arcS, hRx, hc, hlast, lookR hRx, lookH hc]
      trivial
    | some b =>
      simp only [exec, arcS, hRx, hc, hlast, lookR hRx, lookH hc] at hgood ⊢
      have hb := bors_upd_same (v := some (b, true)) hy (R := s.R) (by simp [hRy]) (by simp)
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
        hS.pend (R_upd_sim hS.R y (some (b, true))) hS.stk ?_⟩
      exact H_upd_simE hS.H (fun _ => rfl) a { c with elems := c.elems.dropLast }

  | @dnew _ _ _ x _ hx hΓx hk =>
    simp only [exec, arcS] at hgood ⊢
    have hRx := hI.ctx.ctxNone x hΓx
    have hb := bors_upd_same (v := some (s.next, true)) hx (R := s.R) (by simp [hRx]) (by simp)
    have h0 : exc N s s.next = 0 := hI.exc_dead hfr (hI.heapBnd _ (Nat.le_refl _))
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) ?_ hS.out hS.pend
      ?_ hS.stk ?_⟩
    · show s'.next + 1 = s.next + 1; rw [hS.next]
    · show ∀ x', upd s'.R x (some (s'.next, true)) x' = (upd s.R x (some (s.next, true)) x').map tr
      rw [hS.next]; exact R_upd_sim hS.R x (some (s.next, true))
    · intro a
      show upd s'.H s'.next _ a = (upd s.H s.next _ a).map _
      rw [hS.next]
      by_cases e : a = s.next
      · subst e; simp [h0]
      · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a
  | @dset _ _ _ d kv vv _ hΓd _ hΓk _ hΓv _ _ _ hkv hk =>
    obtain ⟨ad, hRd⟩ := hI.ctx.ctxOwn d hΓd
    obtain ⟨ak, hRk⟩ := hI.ctx.ctxOwn kv hΓk
    obtain ⟨av, hRv⟩ := hI.ctx.ctxOwn vv hΓv
    obtain ⟨cd, hcd⟩ := hI.live_owner hRd
    obtain ⟨ck, hck⟩ := hI.live_owner hRk
    have hkN := hI.ctx.lt hRk
    have hvN := hI.ctx.lt hRv
    have hb1 := bors_upd_same (v := none) hkN (R := s.R) (by simp [hRk]) (by simp)
    have hb2 := bors_upd_same (v := none) hvN (R := upd s.R kv none)
      (by rw [upd_other _ _ (Ne.symm hkv)]; simp [hRv]) (by simp)
    have hb : ∀ a', bors N (upd (upd s.R kv none) vv none) a' = bors N s.R a' := fun a' =>
      (hb2 a').trans (hb1 a')
    have hR2 : ∀ x', upd (upd s'.R kv none) vv none x' = (upd (upd s.R kv none) vv none x').map tr :=
      R_upd_sim (R_upd_sim hS.R kv none) vv none
    cases hrem : dictRemove ck.val cd.entries with
    | mk old? es' =>
      cases old? with
      | none =>
        simp only [exec, arcS, hRd, hRk, hRv, hcd, hck, hrem, List.nil_append,
                   lookR hRd, lookR hRk, lookR hRv, lookH hcd, lookH hck] at hgood ⊢
        refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
          hS.pend hR2 hS.stk ?_⟩
        exact H_upd_simE hS.H (fun _ => rfl) ad { cd with entries := (ck.val, ak, av) :: es' }
      | some p =>
        rcases p with ⟨ok, ov⟩
        simp only [exec, arcS, hRd, hRk, hRv, hcd, hck, hrem, List.cons_append, List.nil_append,
                   lookR hRd, lookR hRk, lookR hRv, lookH hcd, lookH hck] at hgood ⊢
        refine ⟨hgood, rfl, SimSt.of_exc (exc N s)
          (exc_eq hb rfl (fun a' => by simp [List.count_cons])) hS.next hS.out ?_ hR2 hS.stk ?_⟩
        · show (ok, true) :: (ov, true) :: s'.pend = ((ok, true) :: (ov, true) :: s.pend).map tr
          simp [tr, hS.pend]
        · exact H_upd_simE hS.H (fun _ => rfl) ad { cd with entries := (ck.val, ak, av) :: es' }
  | @dget _ _ _ y d kv _ hy hΓy hΓd hΓk hk =>
    obtain ⟨ad, βd, cd, hRd, hcd⟩ := hI.slot hΓd
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    have hRy := hI.ctx.ctxNone y hΓy
    cases hfind : dictFind ck.val cd.entries with
    | none =>
      simp only [exec, arcS, hRd, hRk, hcd, hck, hfind, lookR hRd, lookR hRk, lookH hcd, lookH hck]
      trivial
    | some p =>
      rcases p with ⟨ka, av⟩
      have hmem : av ∈ entryAddrs cd.entries := dictFind_val_mem hfind
      obtain ⟨cv, hcv⟩ := hI.live_entry hcd hmem
      simp only [exec, arcS, hRd, hRk, hcd, hck, hfind, hcv,
                 lookR hRd, lookR hRk, lookH hcd, lookH hck, lookH hcv] at hgood ⊢
      have hb := bors_upd_same (v := some (av, true)) hy (R := s.R) (by simp [hRy]) (by simp)
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
        hS.pend (R_upd_sim hS.R y (some (av, true))) hS.stk ?_⟩
      show ∀ a', upd s'.H av (some { cv with rc := cv.rc + exc N s av + 1 }) a' = _
      have := H_upd_simE hS.H (fun _ => rfl) av { cv with rc := cv.rc + 1 }
      simp only [Nat.add_right_comm cv.rc 1] at this
      exact this
  | @ddel _ _ _ y d kv _ hy hΓy hΓd _ hΓk hk =>
    obtain ⟨ad, hRd⟩ := hI.ctx.ctxOwn d hΓd
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    obtain ⟨cd, hcd⟩ := hI.live_owner hRd
    have hRy := hI.ctx.ctxNone y hΓy
    cases hrem : dictRemove ck.val cd.entries with
    | mk old? es' =>
      cases old? with
      | none =>
        simp only [exec, arcS, hRd, hRk, hcd, hck, hrem, lookR hRd, lookR hRk, lookH hcd, lookH hck]
        trivial
      | some p =>
        rcases p with ⟨ok, ov⟩
        simp only [exec, arcS, hRd, hRk, hcd, hck, hrem,
                   lookR hRd, lookR hRk, lookH hcd, lookH hck] at hgood ⊢
        have hb := bors_upd_same (v := some (ov, true)) hy (R := s.R) (by simp [hRy]) (by simp)
        refine ⟨hgood, rfl, SimSt.of_exc (exc N s)
          (exc_eq hb rfl (fun a' => by simp [List.count_cons])) hS.next hS.out ?_
          (R_upd_sim hS.R y (some (ov, true))) hS.stk ?_⟩
        · show (ok, true) :: s'.pend = ((ok, true) :: s.pend).map tr
          simp [tr, hS.pend]
        · exact H_upd_simE hS.H (fun _ => rfl) ad { cd with entries := es' }
  | @snew _ _ _ x _ hx hΓx hk =>
    simp only [exec, arcS] at hgood ⊢
    have hRx := hI.ctx.ctxNone x hΓx
    have hb := bors_upd_same (v := some (s.next, true)) hx (R := s.R) (by simp [hRx]) (by simp)
    have h0 : exc N s s.next = 0 := hI.exc_dead hfr (hI.heapBnd _ (Nat.le_refl _))
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) ?_ hS.out hS.pend
      ?_ hS.stk ?_⟩
    · show s'.next + 1 = s.next + 1; rw [hS.next]
    · show ∀ x', upd s'.R x (some (s'.next, true)) x' = (upd s.R x (some (s.next, true)) x').map tr
      rw [hS.next]; exact R_upd_sim hS.R x (some (s.next, true))
    · intro a
      show upd s'.H s'.next _ a = (upd s.H s.next _ a).map _
      rw [hS.next]
      by_cases e : a = s.next
      · subst e; simp [h0]
      · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a
  | @sadd _ _ _ x y _ hΓx _ hΓy _ _ hk =>
    obtain ⟨ax, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨ay, hRy⟩ := hI.ctx.ctxOwn y hΓy
    obtain ⟨cx, hcx⟩ := hI.live_owner hRx
    obtain ⟨cy, hcy⟩ := hI.live_owner hRy
    have hyN := hI.ctx.lt hRy
    simp only [exec, arcS, hRx, hRy, hcx, hcy, lookR hRx, lookR hRy, lookH hcx, lookH hcy] at hgood ⊢
    have hb := bors_upd_same (v := none) hyN (R := s.R) (by simp [hRy]) (by simp)
    by_cases hhas : setHas cy.val cx.setElems = true
    · simp only [if_pos hhas] at hgood ⊢
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s)
        (exc_eq hb rfl (fun a' => by simp [List.count_cons])) hS.next hS.out ?_
        (R_upd_sim hS.R y none) hS.stk hS.H⟩
      show (ay, true) :: s'.pend = ((ay, true) :: s.pend).map tr
      simp [tr, hS.pend]
    · simp only [if_neg hhas] at hgood ⊢
      refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) hS.next hS.out
        hS.pend (R_upd_sim hS.R y none) hS.stk ?_⟩
      exact H_upd_simE hS.H (fun _ => rfl) ax { cx with setElems := (cy.val, ay) :: cx.setElems }
  | @sdel _ _ _ x kv _ hΓx _ hΓk hk =>
    obtain ⟨ax, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    obtain ⟨cx, hcx⟩ := hI.live_owner hRx
    cases hrem : setRemove ck.val cx.setElems with
    | mk old? ss' =>
      cases old? with
      | none =>
        simp only [exec, arcS, hRx, hRk, hcx, hck, hrem, lookR hRx, lookR hRk, lookH hcx, lookH hck] at hgood ⊢
        exact ⟨hgood, rfl, hS⟩
      | some oa =>
        simp only [exec, arcS, hRx, hRk, hcx, hck, hrem, lookR hRx, lookR hRk, lookH hcx, lookH hck] at hgood ⊢
        refine ⟨hgood, rfl, SimSt.of_exc (exc N s)
          (exc_eq (fun _ => rfl) rfl (fun a' => by simp [List.count_cons])) hS.next hS.out ?_
          hS.R hS.stk ?_⟩
        · show (oa, true) :: s'.pend = ((oa, true) :: s.pend).map tr
          simp [tr, hS.pend]
        · exact H_upd_simE hS.H (fun _ => rfl) ax { cx with setElems := ss' }
  | @shas _ _ _ y x kv _ hy hΓy hΓx hΓk hk =>
    obtain ⟨ax, βx, cx, hRx, hcx⟩ := hI.slot hΓx
    obtain ⟨ak, βk, ck, hRk, hck⟩ := hI.slot hΓk
    have hRy := hI.ctx.ctxNone y hΓy
    simp only [exec, arcS, hRx, hRk, hcx, hck, lookR hRx, lookR hRk, lookH hcx, lookH hck] at hgood ⊢
    have hb := bors_upd_same (v := some (s.next, true)) hy (R := s.R) (by simp [hRy]) (by simp)
    have h0 : exc N s s.next = 0 := hI.exc_dead hfr (hI.heapBnd _ (Nat.le_refl _))
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (exc_eq hb rfl (fun _ => rfl)) ?_ hS.out hS.pend
      ?_ hS.stk ?_⟩
    · show s'.next + 1 = s.next + 1; rw [hS.next]
    · show ∀ x', upd s'.R y (some (s'.next, true)) x' = (upd s.R y (some (s.next, true)) x').map tr
      rw [hS.next]; exact R_upd_sim hS.R y (some (s.next, true))
    · intro a
      show upd s'.H s'.next _ a = (upd s.H s.next _ a).map _
      rw [hS.next]
      by_cases e : a = s.next
      · subst e; simp [h0]
      · rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a

  | @mborrow _ _ _ b x _ hb hΓb hΓx _ hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    obtain ⟨c, hc⟩ := hI.live_owner hRx
    have hRb := hI.ctx.ctxNone b hΓb
    have hbu := bors_upd hb s.R (some (a, false))
    simp only [exec, arcS, hRx, hc, lookR hRx, lookH hc] at hgood ⊢
    refine ⟨hgood, rfl, SimSt.of_exc (fun a' => exc N s a' + if a' = a then 1 else 0) ?_
      hS.next hS.out hS.pend (R_upd_sim hS.R b (some (a, false))) hS.stk ?_⟩
    · intro a'
      have h2 := hbu a'
      rw [hRb] at h2
      show bors N (upd s.R b (some (a, false))) a' + stkBors N s.stk a' + s.pend.count (a', false) =
        exc N s a' + _
      unfold exc
      by_cases e : a' = a
      · subst e; simp at h2 ⊢; omega
      · simp [Ne.symm e, e] at h2 ⊢; omega
    · intro a'
      show upd s'.H a _ a' = _
      by_cases e : a' = a
      · subst e; simp [hc]; omega
      · rw [upd_other _ _ e, hS.H a']; simp [e]
  | @mwrite _ _ _ b l n _ hΓb hk =>
    obtain ⟨a, hRb, _, hRl, _⟩ := hI.ctx.ctxMBor b l hΓb
    obtain ⟨c, hc⟩ := hI.live_owner hRl
    simp only [exec, arcS, hRb, hc, lookR hRb, lookH hc] at hgood ⊢
    refine ⟨hgood, rfl, SimSt.of_exc (exc N s) (fun _ => rfl) hS.next hS.out hS.pend hS.R hS.stk ?_⟩
    exact H_upd_simE hS.H (fun _ => rfl) a { c with val := n }
  | @endmb _ _ _ b l _ hΓb hk =>
    obtain ⟨a, hRb, hΓl, hRl, _⟩ := hI.ctx.ctxMBor b l hΓb
    have hbN := hI.ctx.lt hRb
    obtain ⟨c, hc⟩ := hI.live_owner hRl
    have hbpos := bors_pos hbN hRb
    have hcpos := hI.rcPos a c hc
    have hbu := bors_upd hbN s.R none
    simp only [exec, arcS, hRb, lookR hRb] at hgood ⊢
    have hc' : s'.H a = some { c with rc := c.rc + exc N s a } := lookH hc
    have hexc : 1 ≤ exc N s a := by unfold exc; omega
    have : release { s' with R := upd s'.R b none } a =
        some { s' with R := upd s'.R b none,
                       H := upd s'.H a (some { c with rc := c.rc + exc N s a - 1 }) } := by
      unfold release; simp only [hc']; rw [if_neg (by first | omega | (simp; omega))]
    simp only [this]
    refine ⟨hgood, rfl, SimSt.of_exc (fun a' => exc N s a' - if a' = a then 1 else 0) ?_
      hS.next hS.out hS.pend (R_upd_sim hS.R b none) hS.stk ?_⟩
    · intro a'
      have h2 := hbu a'
      rw [hRb] at h2
      show bors N (upd s.R b none) a' + stkBors N s.stk a' + s.pend.count (a', false) =
        exc N s a' - _
      unfold exc
      by_cases e : a' = a
      · subst e; simp at h2 ⊢; omega
      · simp [Ne.symm e, e] at h2 ⊢ <;> omega
    · intro a'
      show upd s'.H a _ a' = _
      by_cases e : a' = a
      · subst e; simp [hc] <;> omega
      · rw [upd_other _ _ e, hS.H a']; simp [e]

theorem sim_step {F N Γf c c'} (hF : FnsOK F N) (h : Rel F N Γf c c') :
    Rel F N Γf (step F N c) (step (arcF F) N c') := by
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
      have hg' := good_step hF hg
      obtain ⟨L, Γ, Γe, hk, ht, hI, hfr⟩ := hg
      cases hp : s.pend with
      | cons e ps =>
        obtain ⟨a, β⟩ := e
        have hp' : s'.pend = (a, true) :: ps.map tr := by rw [hS.pend, hp]; rfl
        have h1 := hI.rcEq a
        unfold refs at h1
        rw [hp] at h1
        have hmk : ∀ a', (a', false) ∈ ps → 1 ≤ owners N s.R a' + stkOwners N s.stk a' :=
          fun a' h' => hI.mark a' (by rw [hp]; exact List.mem_cons_of_mem _ h')
        cases β with
        | true =>
          cases hrel : release { s with pend := ps } a with
          | none =>
            simp only [step, hp, hrel] at hg'; exact absurd hg' id
          | some t =>
            obtain ⟨c, hc⟩ : ∃ c, s.H a = some c := by
              cases e : s.H a with
              | none => simp [rcOf, e, List.count_cons] at h1; exfalso; omega
              | some c => exact ⟨c, rfl⟩
            have hS1 : SimSt N { s with pend := ps } { s' with pend := ps.map tr } :=
              SimSt.of_exc (exc N s) (exc_eq (fun _ => rfl) rfl (fun a' => by
                  show ps.count (a', false) = s.pend.count (a', false)
                  rw [hp]; simp [List.count_cons]))
                hS.next hS.out rfl hS.R hS.stk hS.H
            obtain ⟨t', hrel', hSt⟩ := release_sim hS1 (c := c) hc (by
                intro hle
                apply exc_zero (s := { s with pend := ps }) hI.ctx hI.par hmk hfr
                simp [rcOf, hc, List.count_cons] at h1
                have := hI.rcPos a c hc
                show owners N s.R a + stkOwners N s.stk a = 0
                omega) (hI.rcPos a c hc) hrel
            simp only [step, hp, hp', hrel, hrel'] at hg' ⊢
            exact ⟨hg', rfl, hSt⟩
        | false =>
          -- a pending no-op marker: the ARC machine releases the borrowed count
          have hmk0 := hI.mark a (by rw [hp]; exact List.Mem.head _)
          obtain ⟨c, hc⟩ := hI.live_of_refs (show 1 ≤ refs N s a by unfold refs; omega)
          have hcpos := hI.rcPos a c hc
          have hexc : 1 ≤ exc N s a := by unfold exc; rw [hp]; simp [List.count_cons]; omega
          have hc' : s'.H a = some { c with rc := c.rc + exc N s a } := by rw [hS.H a, hc]; rfl
          have hrel' : release { s' with pend := ps.map tr } a =
              some { s' with pend := ps.map tr,
                             H := upd s'.H a (some { c with rc := c.rc + exc N s a - 1 }) } := by
            unfold release; simp only [hc']; rw [if_neg (by first | omega | (simp; omega))]
          simp only [step, hp, hp', hrel'] at hg' ⊢
          refine ⟨hg', rfl, SimSt.of_exc (fun a' => exc N s a' - if a' = a then 1 else 0) ?_
            hS.next hS.out rfl hS.R hS.stk ?_⟩
          · intro a'
            show bors N s.R a' + stkBors N s.stk a' + ps.count (a', false) = exc N s a' - _
            unfold exc
            rw [hp]
            by_cases e : a' = a
            · subst e; simp [List.count_cons]; omega
            · simp [List.count_cons, Ne.symm e, e]
          · intro a'
            show upd s'.H a _ a' = _
            by_cases e : a' = a
            · subst e; simp [hc] <;> omega
            · rw [upd_other _ _ e, hS.H a']; simp [e]
      | nil =>
        have hp' : s'.pend = [] := by rw [hS.pend, hp]; rfl
        cases k with
        | nil =>
          cases hst : s.stk with
          | nil =>
            have hst' : s'.stk = [] := by rw [hS.stk, hst]; rfl
            simp only [step, hp, hp', arcL, hst, hst'] at hg' ⊢
            exact ⟨hg', rfl, hS⟩
          | cons f fs =>
            simp only [step, hp, hst] at hg'
            exact hg'.elim
        | cons i k =>
          simp only [step, hp, hp', arcL]
          obtain ⟨k0, tl, Γb, he, hw, htl⟩ := KT_split hk
          cases k0 with
          | nil =>
            cases L with
            | nil => obtain ⟨rfl, _⟩ := htl; cases he
            | cons Γi L0 =>
              obtain ⟨x, body, k'', rfl, hs, hl, hK⟩ := htl
              simp only [List.nil_append, List.cons.injEq] at he
              obtain ⟨rfl, rfl⟩ := he
              rw [hw.nil_inv] at hs
              simp only [arcS]
              exact sim_lend hl hs hK ht hI hfr hS
          | cons j k0' =>
            simp only [List.cons_append, List.cons.injEq] at he
            obtain ⟨rfl, rfl⟩ := he
            exact sim_exec hF hw htl ht hI hfr hp hS

theorem sim_stepN {F N Γf} (hF : FnsOK F N) : ∀ (n : Nat) {c c' : Conf}, Rel F N Γf c c' →
    Rel F N Γf (stepN F N n c) (stepN (arcF F) N n c')
  | 0, _, _, h => h
  | n + 1, _, _, h => sim_stepN hF n (sim_step hF h)

theorem rel_init {F N Γf P} (hP : WT F N Ctx.empty P Γf) :
    Rel F N Γf (Conf.init P) (Conf.init (arcL P)) := by
  refine ⟨good_init hP, rfl, rfl, rfl, rfl, fun x => rfl, rfl, ?_⟩
  intro a; rfl

theorem rel_obs {F N Γf c c'} (h : Rel F N Γf c c') : c.obs = c'.obs := by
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
      cases k <;> cases s.pend <;> simp [arcL]
    | _ => exact h.elim

/-- **THM-ELISION / THM-3.** For a program accepted by the ownership judgment,
    with well-formed functions, the elided program (`F`, `P`) and its pure-ARC
    version (`arcF F`, `arcL P`: every local borrow replaced by a
    retain/release pair, every borrowed parameter by a retained by-value
    parameter released by the callee's cleanup chain) have the same observable
    trace and status after every number of steps, and the ARC version has no
    memory error either. -/
theorem elision_sound {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) :
    (stepN F N n (Conf.init P)).obs = (stepN (arcF F) N n (Conf.init (arcL P))).obs ∧
    stepN (arcF F) N n (Conf.init (arcL P)) ≠ Conf.err := by
  have h := sim_stepN hF n (rel_init hP)
  refine ⟨rel_obs h, ?_⟩
  intro he
  rw [he] at h
  cases e : stepN F N n (Conf.init P) <;> rw [e] at h <;> exact h.elim

end Tauraro
