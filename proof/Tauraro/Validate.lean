/-
  Translation validation for the Tauraro memory-safety core (12_formal_core.md §8 A1).

  Provides a computable, decidable ownership checker (`checkWTL`, `checkFnOK`,
  `checkFns`, `checkProg`, `checkProgEmpty`) over finite list-backed contexts
  (`DCtx`) and programs in the core `Stmt` / `FnTab` representation, with NO
  annotations required on `Stmt`: join contexts at `ite` are computed via the
  least upper bound `joinCtx`, and loop invariants at `loop` are synthesized by
  bounded fixed-point iteration (`findLoopInv`) and then re-checked directly
  against the typing side conditions (the classic validate-the-candidate
  pattern, so termination/convergence of the search is not needed for soundness).

  Soundness theorems link validator success directly to `WTL` / `WT` / `FnOK` /
  `FnsOK`, yielding end-to-end corollaries directly from validator success:
  * `validated_no_memory_error`    (INV-1 / THM-1)
  * `validated_rc_invariant`       (refcount invariant across all frames)
  * `validated_leak_only_cycles`   (INV-2')
  * `validated_no_leak_store_free` (INV-2, store-free fragment)
  * `validated_elision_sound`      (THM-ELISION / THM-3)
-/
import Tauraro.Elision
import Tauraro.Leak
import Tauraro.Cycle

namespace Tauraro

/-! ## Finite decidable contexts -/

/-- Decidable ownership context of fixed width `N`, represented as a list. -/
abbrev DCtx := List (Option Ty)

/-- Empty decidable context of width `N`. -/
def dEmpty (N : Nat) : DCtx := List.replicate N none

/-- Lookup in a decidable context (out-of-range variables map to `none`). -/
def dGet (d : DCtx) (x : Var) : Option Ty := d.getD x none

/-- Point update of a decidable context (preserves length; no-op out of range). -/
def dSet (d : DCtx) (x : Var) (v : Option Ty) : DCtx := d.set x v

/-- Interpret a decidable context as a functional `Ctx`. -/
def toCtx (d : DCtx) : Ctx := fun x => dGet d x

theorem dSet_length (d : DCtx) (x : Var) (v : Option Ty) :
    (dSet d x v).length = d.length := List.length_set d x v

theorem dEmpty_length (N : Nat) : (dEmpty N).length = N := List.length_replicate N none

theorem dGet_out : ∀ {d : DCtx} {x : Var}, d.length ≤ x → dGet d x = none
  | [], _, _ => rfl
  | _ :: _, 0, h => by simp at h
  | _ :: ds, x + 1, h => by
    simp only [dGet, List.getD_cons_succ]
    exact dGet_out (by simpa using h)

theorem dGet_set_self : ∀ {d : DCtx} {x : Var} {v : Option Ty},
    x < d.length → dGet (dSet d x v) x = v
  | [], _, _, h => by simp at h
  | _ :: _, 0, _, _ => by simp [dGet, dSet]
  | _ :: ds, x + 1, v, h => by
    simp only [dGet, dSet, List.set_cons_succ, List.getD_cons_succ]
    exact dGet_set_self (by simpa using h)

theorem dGet_set_ne : ∀ {d : DCtx} {x y : Var} {v : Option Ty},
    y ≠ x → dGet (dSet d x v) y = dGet d y
  | [], _, _, _, _ => rfl
  | _ :: _, 0, 0, _, h => absurd rfl h
  | _ :: _, 0, _ + 1, _, _ => by simp [dGet, dSet]
  | _ :: _, _ + 1, 0, _, _ => by simp [dGet, dSet]
  | _ :: ds, x + 1, y + 1, v, h => by
    simp only [dGet, dSet, List.set_cons_succ, List.getD_cons_succ]
    exact dGet_set_ne (fun e => h (congrArg Nat.succ e))

theorem dGet_replicate_none : ∀ (N x : Nat), dGet (List.replicate N none) x = none
  | 0, _ => rfl
  | _ + 1, 0 => rfl
  | N + 1, x + 1 => by
    simp only [List.replicate_succ, dGet, List.getD_cons_succ]
    exact dGet_replicate_none N x

theorem toCtx_empty (N : Nat) : toCtx (dEmpty N) = Ctx.empty := by
  funext x; exact dGet_replicate_none N x

theorem toCtx_set {d : DCtx} {x : Var} {v : Option Ty} (hx : x < d.length) :
    toCtx (dSet d x v) = upd (toCtx d) x v := by
  funext y
  by_cases e : y = x
  · subst e; simp [toCtx, dGet_set_self hx, upd]
  · simp [toCtx, dGet_set_ne e, upd, e]

theorem toCtx_bnd {d : DCtx} {x : Var} (hx : d.length ≤ x) : toCtx d x = none :=
  dGet_out hx

theorem dSet_none_out : ∀ {d : DCtx} {x : Var}, d.length ≤ x → dSet d x none = d
  | [], _, _ => rfl
  | _ :: _, 0, h => by simp at h
  | a :: ds, x + 1, h => by
    simp only [dSet, List.set_cons_succ]
    exact congrArg (a :: ·) (dSet_none_out (by simpa using h))

theorem toCtx_set_none (d : DCtx) (x : Var) :
    toCtx (dSet d x none) = upd (toCtx d) x none := by
  by_cases hx : x < d.length
  · exact toCtx_set hx
  · have hle : d.length ≤ x := Nat.le_of_not_lt hx
    rw [dSet_none_out hle]
    funext y
    by_cases e : y = x
    · subst e; simp [toCtx, dGet_out hle, upd]
    · simp [upd, e]

/-- Clear a list of locals in a decidable context. -/
def dClr (d : DCtx) : List Var → DCtx
  | [] => d
  | x :: xs => dClr (dSet d x none) xs

theorem dClr_length (d : DCtx) (xs : List Var) : (dClr d xs).length = d.length := by
  induction xs generalizing d with
  | nil => rfl
  | cons x xs ih => simp [dClr, ih, dSet_length]

theorem toCtx_dClr (d : DCtx) (xs : List Var) : toCtx (dClr d xs) = clr (toCtx d) xs := by
  induction xs generalizing d with
  | nil => rfl
  | cons x xs ih => simp [dClr, clr, ih, toCtx_set_none]

/-! ## Decidable checks for ownership predicates -/

def noMutBorB (N : Nat) (d : DCtx) (x : Var) : Bool :=
  (List.range N).all (fun y => dGet d y != some (.mbor x))

theorem noMutBorB_sound {N : Nat} {d : DCtx} {x : Var} (hlen : d.length = N)
    (h : noMutBorB N d x = true) : NoMutBor (toCtx d) x := by
  intro y hy
  by_cases hlt : y < N
  · have hm : y ∈ List.range N := List.mem_range.mpr hlt
    have hall := List.all_eq_true.mp h y hm
    simp only [bne_iff_ne, ne_eq] at hall
    exact hall hy
  · rw [toCtx_bnd (hlen ▸ Nat.le_of_not_lt hlt)] at hy
    cases hy

def noBorB (N : Nat) (d : DCtx) (x : Var) : Bool :=
  (List.range N).all (fun y => dGet d y != some (.bor x) && dGet d y != some (.mbor x))

theorem noBorB_sound {N : Nat} {d : DCtx} {x : Var} (hlen : d.length = N)
    (h : noBorB N d x = true) : NoBor (toCtx d) x := by
  intro y
  by_cases hlt : y < N
  · have hm : y ∈ List.range N := List.mem_range.mpr hlt
    have hall := List.all_eq_true.mp h y hm
    simp only [Bool.and_eq_true, bne_iff_ne, ne_eq] at hall
    exact hall
  · constructor <;> (intro hy; rw [toCtx_bnd (hlen ▸ Nat.le_of_not_lt hlt)] at hy; cases hy)

def noLocalBorB (N : Nat) (d : DCtx) : Bool :=
  (List.range N).all (fun y => match dGet d y with | some (.bor _) | some (.mbor _) => false | _ => true)

theorem noLocalBorB_sound {N : Nat} {d : DCtx} (hlen : d.length = N)
    (h : noLocalBorB N d = true) : NoLocalBor (toCtx d) := by
  intro y l
  by_cases hlt : y < N
  · have hall := List.all_eq_true.mp h y (List.mem_range.mpr hlt)
    constructor
    · intro hy; change dGet d y = some (.bor l) at hy; rw [hy] at hall; cases hall
    · intro hy; change dGet d y = some (.mbor l) at hy; rw [hy] at hall; cases hall
  · constructor <;> (intro hy; rw [toCtx_bnd (hlen ▸ Nat.le_of_not_lt hlt)] at hy; cases hy)

def usableB (d : DCtx) (x : Var) : Bool :=
  match dGet d x with
  | some .own | some (.bor _) | some (.mbor _) | some .par => noMutBorB d.length d x
  | _ => false

theorem usableB_sound {d : DCtx} {x : Var} (h : usableB d x = true) :
    Usable (toCtx d) x := by
  unfold usableB at h
  unfold Usable toCtx
  cases hx : dGet d x with
  | none => rw [hx] at h; cases h
  | some t =>
    cases t <;> simp [hx] at h ⊢
    · exact noMutBorB_sound rfl h
    · exact noMutBorB_sound rfl h
    · exact noMutBorB_sound rfl h
    · exact noMutBorB_sound rfl h

def subTyB (a b : Option Ty) : Bool :=
  a == b || (b == some .may && (a == none || a == some .own))

theorem subTyB_sound {a b : Option Ty} (h : subTyB a b = true) :
    a = b ∨ (b = some .may ∧ (a = none ∨ a = some .own)) := by
  unfold subTyB at h
  simp only [Bool.or_eq_true, Bool.and_eq_true, beq_iff_eq] at h
  exact h

def subB (N : Nat) (d1 d2 : DCtx) : Bool :=
  (List.range N).all (fun x => subTyB (dGet d1 x) (dGet d2 x))

theorem subB_sound {N : Nat} {d1 d2 : DCtx} (h1 : d1.length = N) (h2 : d2.length = N)
    (h : subB N d1 d2 = true) : Sub (toCtx d1) (toCtx d2) := by
  intro x
  by_cases hlt : x < N
  · have hall := List.all_eq_true.mp h x (List.mem_range.mpr hlt)
    exact subTyB_sound hall
  · left
    rw [toCtx_bnd (h1 ▸ Nat.le_of_not_lt hlt), toCtx_bnd (h2 ▸ Nat.le_of_not_lt hlt)]

def mayOKB (N : Nat) (d : DCtx) : Bool :=
  (List.range N).all (fun x => if dGet d x == some .may then noBorB N d x else true)

theorem mayOKB_sound {N : Nat} {d : DCtx} (hlen : d.length = N)
    (h : mayOKB N d = true) : MayOK N (toCtx d) := by
  intro x hx
  by_cases hlt : x < N
  · have hall := List.all_eq_true.mp h x (List.mem_range.mpr hlt)
    change dGet d x = some .may at hx
    simp only [hx, beq_self_eq_true, ↓reduceIte] at hall
    exact ⟨hlt, noBorB_sound hlen hall⟩
  · rw [toCtx_bnd (hlen ▸ Nat.le_of_not_lt hlt)] at hx
    cases hx

theorem mayOK_empty (N : Nat) : MayOK N Ctx.empty := by
  intro x h; simp [Ctx.empty] at h

theorem mayOK_dead (N : Nat) : MayOK N Ctx.dead := by
  intro x h; simp [Ctx.dead] at h

/-- Least upper bound of two slot types for the weakening order `Sub`. -/
def joinTy : Option Ty → Option Ty → Option (Option Ty)
  | none, none => some none
  | some .own, some .own => some (some .own)
  | some .par, some .par => some (some .par)
  | some (.bor l1), some (.bor l2) => if l1 = l2 then some (some (.bor l1)) else none
  | some (.mbor l1), some (.mbor l2) => if l1 = l2 then some (some (.mbor l1)) else none
  | none, some .own => some (some .may)
  | some .own, none => some (some .may)
  | some .may, none => some (some .may)
  | none, some .may => some (some .may)
  | some .may, some .own => some (some .may)
  | some .own, some .may => some (some .may)
  | some .may, some .may => some (some .may)
  | _, _ => none

/-- Pointwise join of two decidable contexts. -/
def joinCtx : DCtx → DCtx → Option DCtx
  | [], [] => some []
  | a :: as, b :: bs =>
    match joinTy a b, joinCtx as bs with
    | some c, some cs => some (c :: cs)
    | _, _ => none
  | _, _ => none

theorem joinTy_sub {a b c : Option Ty} (h : joinTy a b = some c) :
    (a = c ∨ (c = some .may ∧ (a = none ∨ a = some .own))) ∧
    (b = c ∨ (c = some .may ∧ (b = none ∨ b = some .own))) := by
  cases a with
  | none =>
    cases b with
    | none => simp [joinTy] at h; subst h; exact ⟨Or.inl rfl, Or.inl rfl⟩
    | some tb =>
      cases tb <;> simp [joinTy] at h <;> subst h <;> simp
  | some ta =>
    cases ta with
    | own =>
      cases b with
      | none => simp [joinTy] at h; subst h; simp
      | some tb =>
        cases tb <;> simp [joinTy] at h <;> subst h <;> simp
    | bor l1 =>
      cases b with
      | none => simp [joinTy] at h
      | some tb =>
        cases tb with
        | bor l2 =>
          simp [joinTy] at h
          obtain ⟨e, hc⟩ := h
          subst e; subst hc; simp
        | _ => simp [joinTy] at h
    | mbor l1 =>
      cases b with
      | none => simp [joinTy] at h
      | some tb =>
        cases tb with
        | mbor l2 =>
          simp [joinTy] at h
          obtain ⟨e, hc⟩ := h
          subst e; subst hc; simp
        | _ => simp [joinTy] at h
    | par =>
      cases b with
      | none => simp [joinTy] at h
      | some tb =>
        cases tb <;> simp [joinTy] at h <;> subst h <;> simp
    | may =>
      cases b with
      | none => simp [joinTy] at h; subst h; simp
      | some tb =>
        cases tb <;> simp [joinTy] at h <;> subst h <;> simp

theorem joinCtx_sub : ∀ {d1 d2 dj : DCtx}, joinCtx d1 d2 = some dj →
    Sub (toCtx d1) (toCtx dj) ∧ Sub (toCtx d2) (toCtx dj)
  | [], [], dj, h => by
    simp [joinCtx] at h; subst h; exact ⟨Sub.refl _, Sub.refl _⟩
  | _ :: _, [], _, h => by simp [joinCtx] at h
  | [], _ :: _, _, h => by simp [joinCtx] at h
  | a :: as, b :: bs, dj, h => by
    unfold joinCtx at h
    split at h
    · rename_i c cs hc hcs
      cases h
      obtain ⟨h1, h2⟩ := joinTy_sub hc
      obtain ⟨hs1, hs2⟩ := joinCtx_sub hcs
      refine ⟨?_, ?_⟩
      · intro x; cases x with
        | zero => exact h1
        | succ x => exact hs1 x
      · intro x; cases x with
        | zero => exact h2
        | succ x => exact hs2 x
    · cases h

theorem joinCtx_length : ∀ {d1 d2 dj : DCtx}, joinCtx d1 d2 = some dj →
    dj.length = d1.length ∧ d1.length = d2.length
  | [], [], dj, h => by simp [joinCtx] at h; subst h; exact ⟨rfl, rfl⟩
  | _ :: _, [], _, h => by simp [joinCtx] at h
  | [], _ :: _, _, h => by simp [joinCtx] at h
  | a :: as, b :: bs, dj, h => by
    unfold joinCtx at h
    split at h
    · rename_i c cs hc hcs
      cases h
      obtain ⟨hl1, hl2⟩ := joinCtx_length hcs
      exact ⟨by simp [hl1], by simp [hl2]⟩
    · cases h

/-- Parameter context builder over `DCtx`. -/
def dParamCtxAux (d : DCtx) : List (Var × Mode) → DCtx
  | [] => d
  | (p, m) :: ps => dParamCtxAux (dSet d p (some (modeTy m))) ps

def dParamCtx (N : Nat) (ps : List (Var × Mode)) : DCtx :=
  dParamCtxAux (dEmpty N) ps

theorem dParamCtxAux_length (d : DCtx) (ps : List (Var × Mode)) :
    (dParamCtxAux d ps).length = d.length := by
  induction ps generalizing d with
  | nil => rfl
  | cons p ps ih => simp [dParamCtxAux, ih, dSet_length]

theorem toCtx_dParamCtxAux {d : DCtx} {ps : List (Var × Mode)}
    (hbnd : ∀ p ∈ ps, p.1 < d.length) :
    toCtx (dParamCtxAux d ps) = paramCtxAux (toCtx d) ps := by
  induction ps generalizing d with
  | nil => rfl
  | cons p ps ih =>
    obtain ⟨v, m⟩ := p
    simp only [dParamCtxAux, paramCtxAux]
    have hv : v < d.length := hbnd (v, m) (List.mem_cons_self _ _)
    rw [ih (fun q hq => by rw [dSet_length]; exact hbnd q (List.mem_cons_of_mem _ hq))]
    rw [toCtx_set hv]

theorem dParamCtx_length (N : Nat) (ps : List (Var × Mode)) :
    (dParamCtx N ps).length = N := by
  simp [dParamCtx, dParamCtxAux_length, dEmpty_length]

theorem toCtx_dParamCtx {N : Nat} {ps : List (Var × Mode)}
    (hbnd : ∀ p ∈ ps, p.1 < N) :
    toCtx (dParamCtx N ps) = paramCtx ps := by
  unfold dParamCtx paramCtx
  rw [toCtx_dParamCtxAux (fun p hp => by rw [dEmpty_length]; exact hbnd p hp), toCtx_empty]

/-! ## Decidable call-argument checking -/

def dAfterArgs (d : DCtx) : List ((Var × Mode) × Var) → DCtx
  | [] => d
  | ((_, m), x) :: rest => dAfterArgs (if m == .mov then dSet d x none else d) rest

theorem dAfterArgs_length (d : DCtx) (as : List ((Var × Mode) × Var)) :
    (dAfterArgs d as).length = d.length := by
  induction as generalizing d with
  | nil => rfl
  | cons a rest ih =>
    obtain ⟨⟨_, m⟩, x⟩ := a
    simp only [dAfterArgs]
    split <;> simp [ih, dSet_length]

theorem toCtx_dAfterArgs (d : DCtx) (as : List ((Var × Mode) × Var)) :
    toCtx (dAfterArgs d as) = afterArgs (toCtx d) as := by
  induction as generalizing d with
  | nil => rfl
  | cons a rest ih =>
    obtain ⟨⟨_, m⟩, x⟩ := a
    simp only [dAfterArgs, afterArgs]
    by_cases hm : m = .mov
    · subst hm; simp [ih, toCtx_set_none]
    · simp [hm, ih]

def dArgsOK (N : Nat) (d : DCtx) : List ((Var × Mode) × Var) → Bool
  | [] => true
  | ((_, m), x) :: rest =>
    usableB d x &&
    (if m == .mov then (dGet d x == some .own) && noBorB N d x else true) &&
    !(movArgs rest).contains x &&
    (match dGet d x with
     | some (.bor l) | some (.mbor l) => !(movArgs rest).contains l
     | _ => true) &&
    dArgsOK N (if m == .mov then dSet d x none else d) rest

theorem dArgsOK_sound {N : Nat} {d : DCtx} {as : List ((Var × Mode) × Var)}
    (hlen : d.length = N) (h : dArgsOK N d as = true) :
    ArgsOK (toCtx d) as := by
  induction as generalizing d with
  | nil => trivial
  | cons a rest ih =>
    obtain ⟨⟨p, m⟩, x⟩ := a
    simp only [dArgsOK, Bool.and_eq_true, Bool.not_eq_true'] at h
    obtain ⟨⟨⟨⟨hu, hmov⟩, hnm⟩, hbl⟩, hrest⟩ := h
    refine ⟨usableB_sound hu, ?_, ?_, ?_, ?_⟩
    · intro hm
      subst hm
      simp only [beq_self_eq_true, ↓reduceIte, Bool.and_eq_true, beq_iff_eq] at hmov
      exact ⟨hmov.1, noBorB_sound hlen hmov.2⟩
    · intro hm
      have hc : (movArgs rest).contains x = true := List.contains_iff_mem.mpr hm
      rw [hnm] at hc; cases hc
    · intro l hl
      rcases hl with hl | hl <;>
        (change dGet d x = _ at hl; rw [hl] at hbl; intro hm;
         simp only [Bool.not_eq_true'] at hbl;
         rw [List.contains_iff_mem.mpr hm] at hbl; cases hbl)
    · by_cases hm : m = .mov
      · subst hm
        simp only [beq_self_eq_true, ↓reduceIte] at hrest ⊢
        have := ih (d := dSet d x none) (by rw [dSet_length]; exact hlen) hrest
        rwa [toCtx_set_none] at this
      · simp only [beq_iff_eq, hm, ↓reduceIte] at hrest ⊢
        exact ih hlen hrest

def checkDropfTy (d : DCtx) (x : Var) : Bool :=
  match dGet d x with
  | none | some .own | some .may => true
  | _ => false

theorem checkDropfTy_sound {d : DCtx} {x : Var} (h : checkDropfTy d x = true) :
    toCtx d x = none ∨ toCtx d x = some .own ∨ toCtx d x = some .may := by
  unfold checkDropfTy at h
  unfold toCtx
  cases hx : dGet d x with
  | none => left; rfl
  | some t =>
    cases t <;> simp [hx] at h ⊢

def checkAllNotPar (d : DCtx) (ds : List Var) : Bool :=
  ds.all (fun v => dGet d v != some .par)

theorem checkAllNotPar_sound {d : DCtx} {ds : List Var} (h : checkAllNotPar d ds = true) :
    ∀ v ∈ ds, toCtx d v ≠ some .par := by
  intro v hv
  have := List.all_eq_true.mp h v hv
  simp only [bne_iff_ne, ne_eq] at this
  exact this

/-! ## Finite function tables for decidable whole-program checking -/

/-- A finite function table represented as an association list. -/
abbrev FnList := List (Nat × FnDef)

/-- Interpret a `FnList` as a `FnTab`. -/
def FnList.toTab : FnList → FnTab
  | [], _ => none
  | (k, fd) :: rest, f => if f = k then some fd else FnList.toTab rest f

theorem FnList.toTab_mem : ∀ {fl : FnList} {f : Nat} {fd : FnDef},
    fl.toTab f = some fd → (f, fd) ∈ fl
  | [], _, _, h => by cases h
  | (k, fd0) :: rest, f, fd, h => by
    simp only [FnList.toTab] at h
    split at h
    · rename_i e; subst e; cases h; exact List.mem_cons_self _ _
    · exact List.mem_cons_of_mem _ (FnList.toTab_mem h)

/-! ## The decidable ownership checker / translation validator -/

/-- Result of checking a statement list:
    * `none` — rejected (ownership error);
    * `some none` — accepted and exits unconditionally on every path (`DeadOK`);
    * `some (some Γ')` — accepted and finishes normally with context `Γ'`. -/
abbrev CheckRes := Option (Option DCtx)

/-- Output invariant of `checkWTL`. -/
def CheckOK (F : FnTab) (N : Nat) (L : List Ctx) (Γ : Ctx) (k : List Stmt) : CheckRes → Prop
  | none => True
  | some none => ∀ Γ', MayOK N Γ' → WTL F N L Γ k Γ'
  | some (some Γ') => Γ'.length = N ∧ WTL F N L Γ k (toCtx Γ')

/-- Synthesize a candidate loop invariant by bounded fixed-point iteration
    (soundness does NOT depend on convergence: the result is re-checked). -/
def findLoopInv (N : Nat) (checkBody : DCtx → CheckRes) : Nat → DCtx → DCtx
  | 0, cand => cand
  | fuel + 1, cand =>
    match checkBody cand with
    | some (some Γb) =>
      if subB N Γb cand then cand
      else match joinCtx cand Γb with
        | some cand' => findLoopInv N checkBody fuel cand'
        | none => cand
    | _ => cand

theorem findLoopInv_length {N : Nat} {cb : DCtx → CheckRes} :
    ∀ {fuel : Nat} {cand : DCtx}, cand.length = N →
      (findLoopInv N cb fuel cand).length = N
  | 0, _, h => h
  | fuel + 1, cand, h => by
    unfold findLoopInv
    split
    · split
      · exact h
      · split
        · rename_i cand' hj
          obtain ⟨hl1, _⟩ := joinCtx_length hj
          exact findLoopInv_length (hl1.trans h)
        · exact h
    · exact h

/-- Structural fuel upper bound for `checkWTLF`. -/
def listFuel (N : Nat) : List Stmt → Nat
  | [] => 1
  | .ite _ s1 s2 :: k => max (listFuel N s1) (listFuel N s2) + listFuel N k + 2
  | .loop _ body :: k => (N + 3) * (listFuel N body + 1) + listFuel N k + 2
  | _ :: k => listFuel N k + 2

/-- Fuel-indexed decidable ownership checker (structurally recursive on `fuel`,
    so concrete validation reduces directly by `rfl` in the Lean kernel). -/
def checkWTLF (F : FnTab) (N : Nat) : Nat → List DCtx → DCtx → List Stmt → CheckRes
  | 0, _, _, _ => none
  | fuel + 1, L, Γ, k =>
    match k with
  | [] => some (some Γ)
  | .alloc x _ :: k =>
    if x < N && dGet Γ x == none then
      checkWTLF F N fuel L (dSet Γ x (some .own)) k
    else none
  | .dup y x :: k =>
    if y < N && dGet Γ y == none && usableB Γ x then
      checkWTLF F N fuel L (dSet Γ y (some .own)) k
    else none
  | .mov y x :: k =>
    if y < N && dGet Γ y == none && dGet Γ x == some .own && noBorB N Γ x then
      checkWTLF F N fuel L (dSet (dSet Γ x none) y (some .own)) k
    else none
  | .drop x :: k =>
    if dGet Γ x == some .own && noBorB N Γ x then
      checkWTLF F N fuel L (dSet Γ x none) k
    else none
  | .borrow b x :: k =>
    if b < N && dGet Γ b == none && dGet Γ x == some .own && noMutBorB N Γ x then
      checkWTLF F N fuel L (dSet Γ b (some (.bor x))) k
    else none
  | .endb b :: k =>
    match dGet Γ b with
    | some (.bor _) => checkWTLF F N fuel L (dSet Γ b none) k
    | _ => none
  | .print x :: k =>
    if usableB Γ x then checkWTLF F N fuel L Γ k else none
  | .write x _ :: k =>
    if dGet Γ x == some .own && noBorB N Γ x then checkWTLF F N fuel L Γ k else none
  | .store x y :: k =>
    if dGet Γ x == some .own && noBorB N Γ x && dGet Γ y == some .own && noBorB N Γ y then
      checkWTLF F N fuel L (dSet Γ y none) k
    else none
  | .load y x :: k =>
    if y < N && dGet Γ y == none && usableB Γ x then
      checkWTLF F N fuel L (dSet Γ y (some .own)) k
    else none
  | .ite x s1 s2 :: k =>
    if usableB Γ x then
      match checkWTLF F N fuel L Γ s1, checkWTLF F N fuel L Γ s2 with
      | some none, some none =>
        if k.isEmpty then some none
        else if mayOKB N Γ then checkWTLF F N fuel L Γ k else none
      | some none, some (some Γ2) =>
        if mayOKB N Γ2 then checkWTLF F N fuel L Γ2 k else none
      | some (some Γ1), some none =>
        if mayOKB N Γ1 then checkWTLF F N fuel L Γ1 k else none
      | some (some Γ1), some (some Γ2) =>
        match joinCtx Γ1 Γ2 with
        | some Γj => if mayOKB N Γj then checkWTLF F N fuel L Γj k else none
        | none => none
      | _, _ => none
    else none
  | .loop x body :: k =>
    let Γi := findLoopInv N (fun c => checkWTLF F N fuel (c :: L) c body) (N + 1) Γ
    if subB N Γ Γi && mayOKB N Γi && usableB Γi x then
      match checkWTLF F N fuel (Γi :: L) Γi body with
      | some none => checkWTLF F N fuel L Γi k
      | some (some Γb) =>
        if subB N Γb Γi then checkWTLF F N fuel L Γi k else none
      | none => none
    else none
  | .dropf x :: k =>
    if checkDropfTy Γ x && noBorB N Γ x then
      checkWTLF F N fuel L (dSet Γ x none) k
    else none
  | .nop :: k =>
    if mayOKB N Γ then checkWTLF F N fuel L Γ k else none
  | .call dst f args :: k =>
    match F f with
    | some fd =>
      let ps := fd.params.zip args
      if fd.params.length == args.length && dArgsOK N Γ ps &&
         dst < N && dGet (dAfterArgs Γ ps) dst == none then
        checkWTLF F N fuel L (dSet (dAfterArgs Γ ps) dst (some .own)) k
      else none
    | none => none
  | .ret x :: k =>
    if dGet Γ x == some .own && noLocalBorB N Γ && noLend k then
      some none
    else none
  | .brk ds :: k =>
    match L with
    | Γi :: _ =>
      if noLocalBorB N Γ && checkAllNotPar Γ ds && subB N (dClr Γ ds) Γi && noLend k then
        some none
      else none
    | [] => none
  | .cont ds :: k =>
    match L with
    | Γi :: _ =>
      if noLocalBorB N Γ && checkAllNotPar Γ ds && subB N (dClr Γ ds) Γi && noLend k then
        some none
      else none
    | [] => none
  | .raise e x :: k =>
    if e < N && dGet Γ e == none && dGet Γ x == some .own && noLocalBorB N Γ && noLend k then
      some none
    else none
  | .qm r :: k =>
    if dGet Γ r == some .own && noLocalBorB N Γ then
      checkWTLF F N fuel L Γ k
    else none
  | .lnew x :: k =>
    if x < N && dGet Γ x == none then checkWTLF F N fuel L (dSet Γ x (some .own)) k else none
  | .lpush x y :: k =>
    if dGet Γ x == some .own && noBorB N Γ x && dGet Γ y == some .own && noBorB N Γ y then
      checkWTLF F N fuel L (dSet Γ y none) k
    else none
  | .lget y x i :: k =>
    if y < N && dGet Γ y == none && usableB Γ x && usableB Γ i then
      checkWTLF F N fuel L (dSet Γ y (some .own)) k
    else none
  | .lset x i y :: k =>
    if dGet Γ x == some .own && noBorB N Γ x && usableB Γ i && dGet Γ y == some .own && noBorB N Γ y then
      checkWTLF F N fuel L (dSet Γ y none) k
    else none
  | .lpop y x :: k =>
    if y < N && dGet Γ y == none && dGet Γ x == some .own && noBorB N Γ x then
      checkWTLF F N fuel L (dSet Γ y (some .own)) k
    else none
  | .dnew x :: k =>
    if x < N && dGet Γ x == none then
      checkWTLF F N fuel L (dSet Γ x (some .own)) k
    else none
  | .dset d kv vv :: k =>
    if dGet Γ d == some .own && noBorB N Γ d && dGet Γ kv == some .own && noBorB N Γ kv &&
       dGet Γ vv == some .own && noBorB N Γ vv && d != kv && d != vv && kv != vv then
      checkWTLF F N fuel L (dSet (dSet Γ kv none) vv none) k
    else none
  | .dget y d kv :: k =>
    if y < N && dGet Γ y == none && usableB Γ d && usableB Γ kv then
      checkWTLF F N fuel L (dSet Γ y (some .own)) k
    else none
  | .ddel y d kv :: k =>
    if y < N && dGet Γ y == none && dGet Γ d == some .own && noBorB N Γ d && usableB Γ kv then
      checkWTLF F N fuel L (dSet Γ y (some .own)) k
    else none
  | .snew x :: k =>
    if x < N && dGet Γ x == none then
      checkWTLF F N fuel L (dSet Γ x (some .own)) k
    else none
  | .sadd x y :: k =>
    if dGet Γ x == some .own && noBorB N Γ x && dGet Γ y == some .own && noBorB N Γ y && x != y then
      checkWTLF F N fuel L (dSet Γ y none) k
    else none
  | .sdel x kv :: k =>
    if dGet Γ x == some .own && noBorB N Γ x && usableB Γ kv then
      checkWTLF F N fuel L Γ k
    else none
  | .shas y x kv :: k =>
    if y < N && dGet Γ y == none && usableB Γ x && usableB Γ kv then
      checkWTLF F N fuel L (dSet Γ y (some .own)) k
    else none
  | .mborrow b x :: k =>
    if b < N && dGet Γ b == none && dGet Γ x == some .own && noBorB N Γ x then
      checkWTLF F N fuel L (dSet Γ b (some (.mbor x))) k
    else none
  | .mwrite b _ :: k =>
    match dGet Γ b with
    | some (.mbor _) => checkWTLF F N fuel L Γ k
    | _ => none
  | .endmb b :: k =>
    match dGet Γ b with
    | some (.mbor _) => checkWTLF F N fuel L (dSet Γ b none) k
    | _ => none
  | .lend _ _ :: _ => none

/-- Decidable ownership checker for `WTL`. -/
def checkWTL (F : FnTab) (N : Nat) (L : List DCtx) (Γ : DCtx) (k : List Stmt) : CheckRes :=
  checkWTLF F N (listFuel N k) L Γ k

/-- Soundness of `checkWTL`: every accepted statement list is well-typed under
    `WTL`. -/
theorem checkWTLF_sound {F : FnTab} {N : Nat} :
    ∀ (fuel : Nat) (k : List Stmt) (L : List DCtx) (Γ : DCtx),
      Γ.length = N → (∀ c ∈ L, c.length = N) →
      CheckOK F N (L.map toCtx) (toCtx Γ) k (checkWTLF F N fuel L Γ k)
  | 0, _, _, _, _, _ => trivial
  | fuel + 1, k, L, Γ, hΓ, hL => by
    match k with
  | [] => simp only [checkWTLF]; exact ⟨hΓ, .nil⟩
  | .alloc x n :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨hx, hn⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ x (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hx)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ x (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .alloc hx hn (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .alloc hx hn hsub.2⟩
    · trivial
  | .dup y x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨hy, hn⟩, hu⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hy)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .dup hy hn (usableB_sound hu) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .dup hy hn (usableB_sound hu) hsub.2⟩
    · trivial
  | .mov y x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨hy, hn⟩, hown⟩, hnb⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet (dSet Γ x none) y (some .own))
        (by rw [dSet_length, dSet_length]; exact hΓ) hL
      rw [toCtx_set (by rw [dSet_length, hΓ]; exact hy), toCtx_set_none] at hsub
      have hnb' := noBorB_sound hΓ hnb
      cases hr : checkWTLF F N fuel L (dSet (dSet Γ x none) y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .mov hy hn hown hnb' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .mov hy hn hown hnb' hsub.2⟩
    · trivial
  | .drop x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨hown, hnb⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ x none) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set_none] at hsub
      have hnb' := noBorB_sound hΓ hnb
      cases hr : checkWTLF F N fuel L (dSet Γ x none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .drop hown hnb' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .drop hown hnb' hsub.2⟩
    · trivial
  | .borrow b x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨hb, hn⟩, hown⟩, hnm⟩ := hc
      have hnm' := noMutBorB_sound hΓ hnm
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ b (some (.bor x))) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hb)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ b (some (.bor x))) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .borrow hb hn hown hnm' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .borrow hb hn hown hnm' hsub.2⟩
    · trivial
  | .endb b :: k =>
    simp only [checkWTLF]
    split
    · rename_i l hb
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ b none) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set_none] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ b none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .endb hb (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .endb hb hsub.2⟩
    · trivial
  | .print x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hu
      have hsub := checkWTLF_sound (F := F) fuel k L Γ hΓ hL
      cases hr : checkWTLF F N fuel L Γ k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .print (usableB_sound hu) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .print (usableB_sound hu) hsub.2⟩
    · trivial
  | .write x n :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨hown, hnb⟩ := hc
      have hnb' := noBorB_sound hΓ hnb
      have hsub := checkWTLF_sound (F := F) fuel k L Γ hΓ hL
      cases hr : checkWTLF F N fuel L Γ k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .write hown hnb' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .write hown hnb' hsub.2⟩
    · trivial
  | .store x y :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨⟨⟨hx, hnbx⟩, hy⟩, hnby⟩ := hc
      have hnbx' := noBorB_sound hΓ hnbx
      have hnby' := noBorB_sound hΓ hnby
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y none) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set_none] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .store hx hnbx' hy hnby' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .store hx hnbx' hy hnby' hsub.2⟩
    · trivial
  | .load y x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨hy, hn⟩, hu⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hy)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .load hy hn (usableB_sound hu) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .load hy hn (usableB_sound hu) hsub.2⟩
    · trivial
  | .ite x s1 s2 :: k =>
    simp only [checkWTLF]
    split
    · rename_i hu
      have hu' := usableB_sound hu
      have h1 := checkWTLF_sound (F := F) fuel s1 L Γ hΓ hL
      have h2 := checkWTLF_sound (F := F) fuel s2 L Γ hΓ hL
      cases r1 : checkWTLF F N fuel L Γ s1 with
      | none => trivial
      | some o1 =>
        rw [r1] at h1
        cases r2 : checkWTLF F N fuel L Γ s2 with
        | none => cases o1 <;> trivial
        | some o2 =>
          rw [r2] at h2
          cases o1 with
          | none =>
            cases o2 with
            | none =>
              cases k with
              | nil =>
                simp only [List.isEmpty_nil, ↓reduceIte]
                intro Γ' hm
                exact .ite hu' (h1 Γ' hm) (h2 Γ' hm) (Sub.refl _) (Sub.refl _) hm .nil
              | cons k0 ks =>
                simp only [List.isEmpty_cons, Bool.false_eq_true, ↓reduceIte]
                split
                · rename_i hmay
                  have hmay' := mayOKB_sound hΓ hmay
                  have hk := checkWTLF_sound (F := F) fuel (k0 :: ks) L Γ hΓ hL
                  cases rk : checkWTLF F N fuel L Γ (k0 :: ks) with
                  | none => trivial
                  | some ok =>
                    rw [rk] at hk
                    cases ok with
                    | none =>
                      intro Γ' hm
                      exact .ite hu' (h1 (toCtx Γ) hmay') (h2 (toCtx Γ) hmay')
                        (Sub.refl _) (Sub.refl _) hmay' (hk Γ' hm)
                    | some Γ' =>
                      exact ⟨hk.1, .ite hu' (h1 (toCtx Γ) hmay') (h2 (toCtx Γ) hmay')
                        (Sub.refl _) (Sub.refl _) hmay' hk.2⟩
                · trivial
            | some Γ2 =>
              simp only
              split
              · rename_i hmay
                have hmay' := mayOKB_sound h2.1 hmay
                have hk := checkWTLF_sound (F := F) fuel k L Γ2 h2.1 hL
                cases rk : checkWTLF F N fuel L Γ2 k with
                | none => trivial
                | some ok =>
                  rw [rk] at hk
                  cases ok with
                  | none =>
                    intro Γ' hm
                    exact .ite hu' (h1 (toCtx Γ2) hmay') h2.2
                      (Sub.refl _) (Sub.refl _) hmay' (hk Γ' hm)
                  | some Γ' =>
                    exact ⟨hk.1, .ite hu' (h1 (toCtx Γ2) hmay') h2.2
                      (Sub.refl _) (Sub.refl _) hmay' hk.2⟩
              · trivial
          | some Γ1 =>
            cases o2 with
            | none =>
              simp only
              split
              · rename_i hmay
                have hmay' := mayOKB_sound h1.1 hmay
                have hk := checkWTLF_sound (F := F) fuel k L Γ1 h1.1 hL
                cases rk : checkWTLF F N fuel L Γ1 k with
                | none => trivial
                | some ok =>
                  rw [rk] at hk
                  cases ok with
                  | none =>
                    intro Γ' hm
                    exact .ite hu' h1.2 (h2 (toCtx Γ1) hmay')
                      (Sub.refl _) (Sub.refl _) hmay' (hk Γ' hm)
                  | some Γ' =>
                    exact ⟨hk.1, .ite hu' h1.2 (h2 (toCtx Γ1) hmay')
                      (Sub.refl _) (Sub.refl _) hmay' hk.2⟩
              · trivial
            | some Γ2 =>
              simp only
              split
              · rename_i Γj hj
                split
                · rename_i hmay
                  have hlens := joinCtx_length hj
                  have hlj : Γj.length = N := hlens.1.trans h1.1
                  have hmay' := mayOKB_sound hlj hmay
                  obtain ⟨hs1, hs2⟩ := joinCtx_sub hj
                  have hk := checkWTLF_sound (F := F) fuel k L Γj hlj hL
                  cases rk : checkWTLF F N fuel L Γj k with
                  | none => trivial
                  | some ok =>
                    rw [rk] at hk
                    cases ok with
                    | none =>
                      intro Γ' hm
                      exact .ite hu' h1.2 h2.2 hs1 hs2 hmay' (hk Γ' hm)
                    | some Γ' =>
                      exact ⟨hk.1, .ite hu' h1.2 h2.2 hs1 hs2 hmay' hk.2⟩
                · trivial
              · trivial
    · trivial
  | .loop x body :: k =>
    simp only [checkWTLF]
    let Γi := findLoopInv N (fun c => checkWTLF F N fuel (c :: L) c body) (N + 1) Γ
    have hΓi : Γi.length = N := findLoopInv_length hΓ
    split
    · rename_i hc
      simp only [Bool.and_eq_true] at hc
      obtain ⟨⟨hsub1, hmay⟩, hux⟩ := hc
      have hsub1' := subB_sound hΓ hΓi hsub1
      have hmay' := mayOKB_sound hΓi hmay
      have hux' := usableB_sound hux
      have hL' : ∀ c ∈ Γi :: L, c.length = N := fun c hc => by
        cases hc with
        | head => exact hΓi
        | tail _ hm => exact hL c hm
      have hb := checkWTLF_sound (F := F) fuel body (Γi :: L) Γi hΓi hL'
      have hk := checkWTLF_sound (F := F) fuel k L Γi hΓi hL
      cases rb : checkWTLF F N fuel (Γi :: L) Γi body with
      | none => trivial
      | some ob =>
        rw [rb] at hb
        cases ob with
        | none =>
          simp only
          cases rk : checkWTLF F N fuel L Γi k with
          | none => trivial
          | some ok =>
            rw [rk] at hk
            cases ok with
            | none =>
              intro Γ' hm
              exact .loop hsub1' hmay' hux' (hb (toCtx Γi) hmay') (Sub.refl _) (hk Γ' hm)
            | some Γ' =>
              exact ⟨hk.1, .loop hsub1' hmay' hux' (hb (toCtx Γi) hmay') (Sub.refl _) hk.2⟩
        | some Γb =>
          simp only
          split
          · rename_i hsubb
            have hsubb' := subB_sound hb.1 hΓi hsubb
            cases rk : checkWTLF F N fuel L Γi k with
            | none => trivial
            | some ok =>
              rw [rk] at hk
              cases ok with
              | none =>
                intro Γ' hm
                exact .loop hsub1' hmay' hux' hb.2 hsubb' (hk Γ' hm)
              | some Γ' =>
                exact ⟨hk.1, .loop hsub1' hmay' hux' hb.2 hsubb' hk.2⟩
          · trivial
    · trivial
  | .dropf x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true] at hc
      obtain ⟨ht, hnb⟩ := hc
      have hnb' := noBorB_sound hΓ hnb
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ x none) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set_none] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ x none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .dropf (checkDropfTy_sound ht) hnb' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .dropf (checkDropfTy_sound ht) hnb' hsub.2⟩
    · trivial
  | .nop :: k =>
    simp only [checkWTLF]
    split
    · rename_i hmay
      have hmay' := mayOKB_sound hΓ hmay
      have hsub := checkWTLF_sound (F := F) fuel k L Γ hΓ hL
      cases hr : checkWTLF F N fuel L Γ k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .nop (Sub.refl _) hmay' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .nop (Sub.refl _) hmay' hsub.2⟩
    · trivial
  | .call dst f args :: k =>
    simp only [checkWTLF]
    split
    · rename_i fd hf
      split
      · rename_i hc
        simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
        obtain ⟨⟨⟨hlen, hargs⟩, hdst⟩, hnone⟩ := hc
        have haLen : (dAfterArgs Γ (fd.params.zip args)).length = N := by
          rw [dAfterArgs_length]; exact hΓ
        have hsub := checkWTLF_sound (F := F) fuel k L (dSet (dAfterArgs Γ (fd.params.zip args)) dst (some .own))
          (by rw [dSet_length]; exact haLen) hL
        rw [toCtx_set (haLen ▸ hdst), toCtx_dAfterArgs] at hsub
        have hargs' := dArgsOK_sound hΓ hargs
        have hnone' : afterArgs (toCtx Γ) (fd.params.zip args) dst = none := by
          rw [← toCtx_dAfterArgs]; exact hnone
        cases hr : checkWTLF F N fuel L (dSet (dAfterArgs Γ (fd.params.zip args)) dst (some .own)) k with
        | none => trivial
        | some o =>
          rw [hr] at hsub
          cases o with
          | none =>
            intro Γ' hm
            exact .call fd hf hlen hargs' hdst hnone' (hsub Γ' hm)
          | some Γ' =>
            exact ⟨hsub.1, .call fd hf hlen hargs' hdst hnone' hsub.2⟩
      · trivial
    · trivial
  | .ret x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨⟨hown, hnb⟩, hnl⟩ := hc
      intro Γ' _
      exact .ret hown (noLocalBorB_sound hΓ hnb) hnl
    · trivial
  | .brk ds :: k =>
    simp only [checkWTLF]
    cases L with
    | nil => trivial
    | cons Γi L0 =>
      simp only [List.map_cons]
      split
      · rename_i hc
        simp only [Bool.and_eq_true] at hc
        obtain ⟨⟨⟨hnb, hnp⟩, hsub⟩, hnl⟩ := hc
        have hΓi : Γi.length = N := hL Γi (List.mem_cons_self _ _)
        have hsub' := subB_sound (by rw [dClr_length]; exact hΓ) hΓi hsub
        rw [toCtx_dClr] at hsub'
        intro Γ' _
        exact .brk (noLocalBorB_sound hΓ hnb) (checkAllNotPar_sound hnp) hsub' hnl
      · trivial
  | .cont ds :: k =>
    simp only [checkWTLF]
    cases L with
    | nil => trivial
    | cons Γi L0 =>
      simp only [List.map_cons]
      split
      · rename_i hc
        simp only [Bool.and_eq_true] at hc
        obtain ⟨⟨⟨hnb, hnp⟩, hsub⟩, hnl⟩ := hc
        have hΓi : Γi.length = N := hL Γi (List.mem_cons_self _ _)
        have hsub' := subB_sound (by rw [dClr_length]; exact hΓ) hΓi hsub
        rw [toCtx_dClr] at hsub'
        intro Γ' _
        exact .cont (noLocalBorB_sound hΓ hnb) (checkAllNotPar_sound hnp) hsub' hnl
      · trivial
  | .raise e x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨⟨he, hne⟩, hown⟩, hnb⟩, hnl⟩ := hc
      intro Γ' _
      exact .raise he hne hown (noLocalBorB_sound hΓ hnb) hnl
    · trivial
  | .qm r :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨hown, hnb⟩ := hc
      have hnb' := noLocalBorB_sound hΓ hnb
      have hsub := checkWTLF_sound (F := F) fuel k L Γ hΓ hL
      cases hr : checkWTLF F N fuel L Γ k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .qm hown hnb' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .qm hown hnb' hsub.2⟩
    · trivial
  | .lnew x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨hx, hn⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ x (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hx)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ x (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .lnew hx hn (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .lnew hx hn hsub.2⟩
    · trivial
  | .lpush x y :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨⟨⟨hx, hnbx⟩, hy⟩, hnby⟩ := hc
      have hnbx' := noBorB_sound hΓ hnbx
      have hnby' := noBorB_sound hΓ hnby
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y none) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set_none] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .lpush hx hnbx' hy hnby' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .lpush hx hnbx' hy hnby' hsub.2⟩
    · trivial
  | .lget y x i :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨hy, hn⟩, hux⟩, hui⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hy)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .lget hy hn (usableB_sound hux) (usableB_sound hui) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .lget hy hn (usableB_sound hux) (usableB_sound hui) hsub.2⟩
    · trivial
  | .lset x i y :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨⟨⟨⟨hx, hnbx⟩, hui⟩, hy⟩, hnby⟩ := hc
      have hnbx' := noBorB_sound hΓ hnbx
      have hnby' := noBorB_sound hΓ hnby
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y none) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set_none] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .lset hx hnbx' (usableB_sound hui) hy hnby' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .lset hx hnbx' (usableB_sound hui) hy hnby' hsub.2⟩
    · trivial
  | .lpop y x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨hy, hn⟩, hx⟩, hnbx⟩ := hc
      have hnbx' := noBorB_sound hΓ hnbx
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hy)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .lpop hy hn hx hnbx' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .lpop hy hn hx hnbx' hsub.2⟩
    · trivial
  | .dnew x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨hx, hn⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ x (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hx)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ x (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .dnew hx hn (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .dnew hx hn hsub.2⟩
    · trivial
  | .dset d kv vv :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq, bne_iff_ne] at hc
      obtain ⟨⟨⟨⟨⟨⟨⟨⟨hd, hnbd⟩, hk⟩, hnbk⟩, hv⟩, hnbv⟩, hdk⟩, hdv⟩, hkv⟩ := hc
      have hnbd' := noBorB_sound hΓ hnbd
      have hnbk' := noBorB_sound hΓ hnbk
      have hnbv' := noBorB_sound hΓ hnbv
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet (dSet Γ kv none) vv none)
        (by rw [dSet_length, dSet_length]; exact hΓ) hL
      rw [toCtx_set_none, toCtx_set_none] at hsub
      cases hr : checkWTLF F N fuel L (dSet (dSet Γ kv none) vv none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .dset hd hnbd' hk hnbk' hv hnbv' hdk hdv hkv (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .dset hd hnbd' hk hnbk' hv hnbv' hdk hdv hkv hsub.2⟩
    · trivial
  | .dget y d kv :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨hy, hn⟩, hud⟩, huk⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hy)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .dget hy hn (usableB_sound hud) (usableB_sound huk) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .dget hy hn (usableB_sound hud) (usableB_sound huk) hsub.2⟩
    · trivial
  | .ddel y d kv :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨⟨hy, hn⟩, hd⟩, hnbd⟩, huk⟩ := hc
      have hnbd' := noBorB_sound hΓ hnbd
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hy)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .ddel hy hn hd hnbd' (usableB_sound huk) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .ddel hy hn hd hnbd' (usableB_sound huk) hsub.2⟩
    · trivial
  | .snew x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨hx, hn⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ x (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hx)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ x (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .snew hx hn (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .snew hx hn hsub.2⟩
    · trivial
  | .sadd x y :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq, bne_iff_ne] at hc
      obtain ⟨⟨⟨⟨hx, hnbx⟩, hy⟩, hnby⟩, hxy⟩ := hc
      have hnbx' := noBorB_sound hΓ hnbx
      have hnby' := noBorB_sound hΓ hnby
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y none) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set_none] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y none) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .sadd hx hnbx' hy hnby' hxy (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .sadd hx hnbx' hy hnby' hxy hsub.2⟩
    · trivial
  | .sdel x kv :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, beq_iff_eq] at hc
      obtain ⟨⟨hx, hnbx⟩, huk⟩ := hc
      have hnbx' := noBorB_sound hΓ hnbx
      have hsub := checkWTLF_sound (F := F) fuel k L Γ hΓ hL
      cases hr : checkWTLF F N fuel L Γ k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .sdel hx hnbx' (usableB_sound huk) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .sdel hx hnbx' (usableB_sound huk) hsub.2⟩
    · trivial
  | .shas y x kv :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨hy, hn⟩, hux⟩, huk⟩ := hc
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ y (some .own)) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hy)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ y (some .own)) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .shas hy hn (usableB_sound hux) (usableB_sound huk) (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .shas hy hn (usableB_sound hux) (usableB_sound huk) hsub.2⟩
    · trivial
  | .mborrow b x :: k =>
    simp only [checkWTLF]
    split
    · rename_i hc
      simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at hc
      obtain ⟨⟨⟨hb, hnb⟩, hx⟩, hnbx⟩ := hc
      have hnbx' := noBorB_sound hΓ hnbx
      have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ b (some (.mbor x))) (by rw [dSet_length]; exact hΓ) hL
      rw [toCtx_set (hΓ ▸ hb)] at hsub
      cases hr : checkWTLF F N fuel L (dSet Γ b (some (.mbor x))) k with
      | none => trivial
      | some o =>
        rw [hr] at hsub
        cases o with
        | none => intro Γ' hm; exact .mborrow hb hnb hx hnbx' (hsub Γ' hm)
        | some Γ' => exact ⟨hsub.1, .mborrow hb hnb hx hnbx' hsub.2⟩
    · trivial
  | .mwrite b n :: k =>
    simp only [checkWTLF]
    cases hb : dGet Γ b with
    | none => trivial
    | some t =>
      cases t with
      | mbor l =>
        have hsub := checkWTLF_sound (F := F) fuel k L Γ hΓ hL
        cases hr : checkWTLF F N fuel L Γ k with
        | none => trivial
        | some o =>
          rw [hr] at hsub
          cases o with
          | none => intro Γ' hm; exact .mwrite hb (hsub Γ' hm)
          | some Γ' => exact ⟨hsub.1, .mwrite hb hsub.2⟩
      | _ => trivial
  | .endmb b :: k =>
    simp only [checkWTLF]
    cases hb : dGet Γ b with
    | none => trivial
    | some t =>
      cases t with
      | mbor l =>
        have hsub := checkWTLF_sound (F := F) fuel k L (dSet Γ b none) (by rw [dSet_length]; exact hΓ) hL
        rw [toCtx_set_none] at hsub
        cases hr : checkWTLF F N fuel L (dSet Γ b none) k with
        | none => trivial
        | some o =>
          rw [hr] at hsub
          cases o with
          | none => intro Γ' hm; exact .endmb hb (hsub Γ' hm)
          | some Γ' => exact ⟨hsub.1, .endmb hb hsub.2⟩
      | _ => trivial
  | .lend _ _ :: _ => simp only [checkWTLF]; trivial

/-- Soundness of `checkWTL`: every accepted statement list is well-typed under
    `WTL`. -/
theorem checkWTL_sound {F : FnTab} {N : Nat}
    (k : List Stmt) (L : List DCtx) (Γ : DCtx)
    (hΓ : Γ.length = N) (hL : ∀ c ∈ L, c.length = N) :
    CheckOK F N (L.map toCtx) (toCtx Γ) k (checkWTL F N L Γ k) :=
  checkWTLF_sound (listFuel N k) k L Γ hΓ hL

/-! ## Whole-program validation and end-to-end safety corollaries -/

/-- Check that a function definition is well-formed (distinct in-range
    parameters, body accepted and exits on every path). -/
def checkFnOK (F : FnTab) (N : Nat) (fd : FnDef) : Bool :=
  (fd.params.map Prod.fst).Nodup &&
  fd.params.all (fun p => p.1 < N) &&
  match checkWTL F N [] (dParamCtx N fd.params) fd.body with
  | some none => true
  | _ => false

theorem checkFnOK_sound {F : FnTab} {N : Nat} {fd : FnDef}
    (h : checkFnOK F N fd = true) : FnOK F N fd := by
  unfold checkFnOK at h
  simp only [Bool.and_eq_true, decide_eq_true_eq] at h
  obtain ⟨⟨hnd, hlt⟩, hbody⟩ := h
  have hlt' : ∀ p ∈ fd.params, p.1 < N := fun p hp => by
    have := List.all_eq_true.mp hlt p hp
    simpa using this
  have hsound := checkWTL_sound (F := F) (N := N) fd.body [] (dParamCtx N fd.params)
    (dParamCtx_length N fd.params) (by intro _ hm; cases hm)
  cases hr : checkWTL F N [] (dParamCtx N fd.params) fd.body with
  | none => rw [hr] at hbody; cases hbody
  | some o =>
    cases o with
    | some _ => rw [hr] at hbody; cases hbody
    | none =>
      rw [hr] at hsound
      have hw := hsound Ctx.dead (mayOK_dead N)
      rw [toCtx_dParamCtx hlt'] at hw
      exact ⟨hnd, hlt', hw⟩

/-- Check every function in a finite function list against its own table. -/
def checkFns (fl : FnList) (N : Nat) : Bool :=
  fl.all (fun p => checkFnOK fl.toTab N p.2)

theorem checkFns_sound {fl : FnList} {N : Nat} (h : checkFns fl N = true) :
    FnsOK fl.toTab N := by
  intro f fd hf
  have hmem := FnList.toTab_mem hf
  exact checkFnOK_sound (List.all_eq_true.mp h (f, fd) hmem)

/-- Validate a complete program: every function and the main body from the
    empty context. Returns `some Γf` on acceptance. -/
def checkProg (fl : FnList) (N : Nat) (P : List Stmt) : Option Ctx :=
  if checkFns fl N then
    match checkWTL fl.toTab N [] (dEmpty N) P with
    | some none => some Ctx.empty
    | some (some Γf) => some (toCtx Γf)
    | none => none
  else none

theorem checkProg_sound {fl : FnList} {N : Nat} {P : List Stmt} {Γf : Ctx}
    (h : checkProg fl N P = some Γf) :
    FnsOK fl.toTab N ∧ WT fl.toTab N Ctx.empty P Γf := by
  unfold checkProg at h
  split at h
  · rename_i hf
    have hF := checkFns_sound hf
    have hP := checkWTL_sound (F := fl.toTab) (N := N) P [] (dEmpty N)
      (dEmpty_length N) (by intro _ hm; cases hm)
    cases hr : checkWTL fl.toTab N [] (dEmpty N) P with
    | none => rw [hr] at h; cases h
    | some o =>
      rw [hr] at h hP
      cases o with
      | none =>
        cases h
        have hw := hP Ctx.empty (mayOK_empty N)
        rw [toCtx_empty] at hw
        exact ⟨hF, hw⟩
      | some Γ =>
        cases h
        have hw := hP.2
        rw [toCtx_empty] at hw
        exact ⟨hF, hw⟩
  · cases h

/-- Validate a complete program whose final context is empty (all locals
    released on normal completion). -/
def checkProgEmpty (fl : FnList) (N : Nat) (P : List Stmt) : Bool :=
  checkFns fl N &&
  match checkWTL fl.toTab N [] (dEmpty N) P with
  | some none => true
  | some (some Γf) => (List.range N).all (fun x => dGet Γf x == none)
  | none => false

theorem checkProgEmpty_sound {fl : FnList} {N : Nat} {P : List Stmt}
    (h : checkProgEmpty fl N P = true) :
    FnsOK fl.toTab N ∧ WT fl.toTab N Ctx.empty P Ctx.empty := by
  unfold checkProgEmpty at h
  simp only [Bool.and_eq_true] at h
  obtain ⟨hf, hp⟩ := h
  have hF := checkFns_sound hf
  have hP := checkWTL_sound (F := fl.toTab) (N := N) P [] (dEmpty N)
    (dEmpty_length N) (by intro _ hm; cases hm)
  cases hr : checkWTL fl.toTab N [] (dEmpty N) P with
  | none => rw [hr] at hp; cases hp
  | some o =>
    rw [hr] at hp hP
    cases o with
    | none =>
      have hw := hP Ctx.empty (mayOK_empty N)
      rw [toCtx_empty] at hw
      exact ⟨hF, hw⟩
    | some Γ =>
      have heq : toCtx Γ = Ctx.empty := by
        funext x
        by_cases hlt : x < N
        · have := List.all_eq_true.mp hp x (List.mem_range.mpr hlt)
          simp only [beq_iff_eq] at this
          exact this
        · exact toCtx_bnd (hP.1 ▸ Nat.le_of_not_lt hlt)
      have hw := hP.2
      rw [toCtx_empty, heq] at hw
      exact ⟨hF, hw⟩

/-- **A1 end-to-end (INV-1 / THM-1):** any program accepted by `checkProg`
    never reaches `Conf.err`. -/
theorem validated_no_memory_error {fl : FnList} {N : Nat} {P : List Stmt} {Γf : Ctx}
    (h : checkProg fl N P = some Γf) (n : Nat) :
    stepN fl.toTab N n (Conf.init P) ≠ Conf.err := by
  obtain ⟨hF, hP⟩ := checkProg_sound h
  exact no_memory_error hF hP n

/-- **A1 end-to-end (refcount invariant):** in every reachable state of a
    program accepted by `checkProg`, live refcounts equal owning references and
    all slots point at live cells. -/
theorem validated_rc_invariant {fl : FnList} {N : Nat} {P : List Stmt} {Γf : Ctx}
    (h : checkProg fl N P = some Γf) (n : Nat) {s : St} {k : List Stmt}
    (hr : stepN fl.toTab N n (Conf.init P) = Conf.run s k) :
    (∀ a c, s.H a = some c → c.rc = refs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧
    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) := by
  obtain ⟨hF, hP⟩ := checkProg_sound h
  exact rc_invariant hF hP n hr

/-- **A1 end-to-end (INV-2'):** any program accepted by `checkProgEmpty` leaks
    only cells reachable from a field cycle. -/
theorem validated_leak_only_cycles {fl : FnList} {N : Nat} {P : List Stmt}
    (h : checkProgEmpty fl N P = true) (n : Nat) {s : St} {k : List Stmt}
    (hr : stepN fl.toTab N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c →
      ∃ r m j, 0 < m ∧ HeapPath s.H m r r ∧ HeapPath s.H j r a := by
  obtain ⟨hF, hP⟩ := checkProgEmpty_sound h
  exact leak_only_cycles hF hP n hr hfin

/-- **A1 end-to-end (INV-2, store-free):** any store-free program accepted by
    `checkProgEmpty` frees every cell at normal completion. -/
theorem validated_no_leak_store_free {fl : FnList} {N : Nat} {P : List Stmt}
    (h : checkProgEmpty fl N P = true) (hFs : SFtab fl.toTab) (hsf : sfL P = true)
    (n : Nat) {s : St} {k : List Stmt}
    (hr : stepN fl.toTab N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a, s.H a = none := by
  obtain ⟨hF, hP⟩ := checkProgEmpty_sound h
  exact no_leak_store_free hF hFs hP hsf n hr hfin

/-- **A1 end-to-end (THM-ELISION / THM-3):** for any program accepted by
    `checkProg`, borrow elision preserves the observable trace and the pure-ARC
    translation never hits `Conf.err`. -/
theorem validated_elision_sound {fl : FnList} {N : Nat} {P : List Stmt} {Γf : Ctx}
    (h : checkProg fl N P = some Γf) (n : Nat) :
    (stepN fl.toTab N n (Conf.init P)).obs =
      (stepN (arcF fl.toTab) N n (Conf.init (arcL P))).obs ∧
    stepN (arcF fl.toTab) N n (Conf.init (arcL P)) ≠ Conf.err := by
  obtain ⟨hF, hP⟩ := checkProg_sound h
  exact elision_sound hF hP n

end Tauraro
