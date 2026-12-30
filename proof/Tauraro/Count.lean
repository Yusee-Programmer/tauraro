/-
  Counting lemmas for the reference accounting (`owners`, `bors`, `fields`).
-/
import Tauraro.Core

namespace Tauraro

theorem countP_upd {L : List Nat} (hnd : L.Nodup) {x : Nat} (hx : x ∈ L)
    {f g : Nat → Bool} (h : ∀ y, y ≠ x → f y = g y) :
    L.countP g + (if f x then 1 else 0) = L.countP f + (if g x then 1 else 0) := by
  induction L with
  | nil => cases hx
  | cons z L ih =>
    rw [List.nodup_cons] at hnd
    simp only [List.countP_cons]
    by_cases hz : z = x
    · subst hz
      have e : L.countP f = L.countP g :=
        List.countP_congr (fun y hy => by
          rw [h y (fun e => hnd.1 (e ▸ hy))])
      rw [e]; omega
    · have hx' : x ∈ L := by
        cases hx with
        | head => exact absurd rfl hz
        | tail _ h' => exact h'
      have := ih hnd.2 hx'
      rw [h z hz]; omega

theorem countP_pos_of {L : List Nat} {p : Nat → Bool} {x : Nat} (hx : x ∈ L) (hp : p x = true) :
    1 ≤ L.countP p := by
  have : 0 < L.countP p := List.countP_pos_iff.mpr ⟨x, hx, hp⟩
  omega

theorem countP_two_of {L : List Nat} (hnd : L.Nodup) {p : Nat → Bool} {x y : Nat}
    (hx : x ∈ L) (hy : y ∈ L) (hxy : x ≠ y) (hpx : p x = true) (hpy : p y = true) :
    2 ≤ L.countP p := by
  -- compare with p' = p but false at x
  have key := countP_upd (f := p) (g := fun z => if z = x then false else p z) hnd hx
    (by intro z hz; simp [hz])
  have h1 : 1 ≤ L.countP (fun z => if z = x then false else p z) :=
    countP_pos_of hy (by simp [Ne.symm hxy, hpy])
  have e1 : (if p x = true then 1 else 0) = 1 := by simp [hpx]
  have e2 : (if (fun z => if z = x then false else p z) x = true then 1 else 0) = 0 := by simp
  rw [e1, e2] at key
  omega

/-! ### owners / bors -/

theorem owners_upd {N : Nat} {x : Var} (hx : x < N) (R : Var → Option (Addr × Bool))
    (v : Option (Addr × Bool)) (a : Addr) :
    owners N (upd R x v) a + (if R x = some (a, true) then 1 else 0)
      = owners N R a + (if v = some (a, true) then 1 else 0) := by
  have := countP_upd (L := List.range N) (List.nodup_range N) (List.mem_range.mpr hx)
    (f := fun y => decide (R y = some (a, true)))
    (g := fun y => decide (upd R x v y = some (a, true)))
    (by intro y hy; simp [upd_other _ _ hy])
  simp only [owners]
  simpa using this

theorem bors_upd {N : Nat} {x : Var} (hx : x < N) (R : Var → Option (Addr × Bool))
    (v : Option (Addr × Bool)) (a : Addr) :
    bors N (upd R x v) a + (if R x = some (a, false) then 1 else 0)
      = bors N R a + (if v = some (a, false) then 1 else 0) := by
  have := countP_upd (L := List.range N) (List.nodup_range N) (List.mem_range.mpr hx)
    (f := fun y => decide (R y = some (a, false)))
    (g := fun y => decide (upd R x v y = some (a, false)))
    (by intro y hy; simp [upd_other _ _ hy])
  simp only [bors]
  simpa using this

theorem owners_pos {N : Nat} {R : Var → Option (Addr × Bool)} {x : Var} {a : Addr}
    (hx : x < N) (h : R x = some (a, true)) : 1 ≤ owners N R a :=
  countP_pos_of (List.mem_range.mpr hx) (by simp [h])

theorem owners_two {N : Nat} {R : Var → Option (Addr × Bool)} {x y : Var} {a : Addr}
    (hx : x < N) (hy : y < N) (hxy : x ≠ y)
    (h1 : R x = some (a, true)) (h2 : R y = some (a, true)) : 2 ≤ owners N R a :=
  countP_two_of (List.nodup_range N) (List.mem_range.mpr hx) (List.mem_range.mpr hy) hxy
    (by simp [h1]) (by simp [h2])

theorem bors_pos {N : Nat} {R : Var → Option (Addr × Bool)} {x : Var} {a : Addr}
    (hx : x < N) (h : R x = some (a, false)) : 1 ≤ bors N R a :=
  countP_pos_of (List.mem_range.mpr hx) (by simp [h])

/-! ### fields & list elements -/

theorem sumOver_congr {L : List Nat} {f g : Nat → Nat} (h : ∀ x ∈ L, f x = g x) :
    sumOver L f = sumOver L g := by
  induction L with
  | nil => rfl
  | cons x xs ih =>
    simp only [sumOver]
    rw [h x (by simp), ih (fun y hy => h y (by simp [hy]))]

theorem sumOver_append (L1 L2 : List Nat) (f : Nat → Nat) :
    sumOver (L1 ++ L2) f = sumOver L1 f + sumOver L2 f := by
  induction L1 with
  | nil => simp [sumOver]
  | cons x xs ih => simp [sumOver, ih, Nat.add_assoc]

theorem sumOver_upd {L : List Nat} (hnd : L.Nodup) {x : Nat} (hx : x ∈ L)
    {f g : Nat → Nat} (h : ∀ y, y ≠ x → f y = g y) :
    sumOver L g + f x = sumOver L f + g x := by
  induction L with
  | nil => cases hx
  | cons z L ih =>
    rw [List.nodup_cons] at hnd
    simp only [sumOver]
    by_cases hz : z = x
    · subst hz
      have e : sumOver L f = sumOver L g :=
        sumOver_congr (fun y hy => h y (fun e => hnd.1 (e ▸ hy)))
      rw [e]; omega
    · have hx' : x ∈ L := by
        cases hx with
        | head => exact absurd rfl hz
        | tail _ h' => exact h'
      have := ih hnd.2 hx'
      rw [h z hz]; omega

theorem sumOver_ge_of_mem {L : List Nat} {f : Nat → Nat} {x : Nat} (hx : x ∈ L) :
    f x ≤ sumOver L f := by
  induction L with
  | nil => cases hx
  | cons z L ih =>
    simp only [sumOver]
    cases hx with
    | head => omega
    | tail _ h' => have := ih h'; omega

theorem sumOver_pos_iff {L : List Nat} {f : Nat → Nat} :
    0 < sumOver L f ↔ ∃ x ∈ L, 0 < f x := by
  induction L with
  | nil => simp [sumOver]
  | cons z L ih =>
    simp only [sumOver, List.mem_cons]
    constructor
    · intro h
      by_cases hz : 0 < f z
      · exact ⟨z, Or.inl rfl, hz⟩
      · have hL : 0 < sumOver L f := by omega
        obtain ⟨y, hy, hfy⟩ := ih.mp hL
        exact ⟨y, Or.inr hy, hfy⟩
    · rintro ⟨y, rfl | hy, hfy⟩
      · omega
      · have := ih.mpr ⟨y, hy, hfy⟩; omega

theorem sumOver_eq_zero {L : List Nat} {f : Nat → Nat} (h : ∀ x ∈ L, f x = 0) :
    sumOver L f = 0 := by
  induction L with
  | nil => rfl
  | cons z L ih =>
    simp only [sumOver, h z (by simp), ih (fun y hy => h y (by simp [hy]))]

theorem fields_upd {n p : Nat} (hp : p < n) (H : Addr → Option Cell) (v : Option Cell) (a : Addr) :
    fields (upd H p v) n a + fldCount H a p
      = fields H n a + fldCount (upd H p v) a p := by
  have := sumOver_upd (L := List.range n) (List.nodup_range n) (List.mem_range.mpr hp)
    (f := fldCount H a) (g := fldCount (upd H p v) a)
    (by intro y hy; simp [fldCount, upd_other _ _ hy])
  simpa [fields] using this

theorem fields_congr {n : Nat} {H H' : Addr → Option Cell} {a : Addr}
    (h : ∀ p, p < n → fldCount H a p = fldCount H' a p) : fields H n a = fields H' n a :=
  sumOver_congr (fun p hp => h p (List.mem_range.mp hp))

theorem fields_succ (H : Addr → Option Cell) (n a : Nat) :
    fields H (n + 1) a = fields H n a + fldCount H a n := by
  simp only [fields, List.range_succ, sumOver_append, sumOver]
  omega

theorem fields_pos {n p : Nat} {H : Addr → Option Cell} {a : Addr}
    (hp : p < n) (h : 1 ≤ fldCount H a p) : 1 ≤ fields H n a := by
  unfold fields
  have := sumOver_ge_of_mem (f := fldCount H a) (List.mem_range.mpr hp)
  omega

theorem cellRefs_pos_of_fld {c : Cell} {a : Addr} (hf : c.fld = some a) : 1 ≤ cellRefs c a := by
  simp [cellRefs, hf]; omega

theorem cellRefs_pos_of_mem {c : Cell} {a : Addr} (hm : a ∈ c.elems) : 1 ≤ cellRefs c a := by
  have : 0 < c.elems.count a := List.count_pos_iff.mpr hm
  unfold cellRefs; omega

theorem cellRefs_pos_of_entry {c : Cell} {a : Addr} (hm : a ∈ entryAddrs c.entries) : 1 ≤ cellRefs c a := by
  have : 0 < (entryAddrs c.entries).count a := List.count_pos_iff.mpr hm
  unfold cellRefs; omega

theorem cellRefs_pos_of_set {c : Cell} {a : Addr} (hm : a ∈ setAddrs c.setElems) : 1 ≤ cellRefs c a := by
  have : 0 < (setAddrs c.setElems).count a := List.count_pos_iff.mpr hm
  unfold cellRefs; omega

theorem cellRefs_pos_iff {c : Cell} {a : Addr} :
    0 < cellRefs c a ↔ c.fld = some a ∨ a ∈ c.elems ∨ a ∈ entryAddrs c.entries ∨ a ∈ setAddrs c.setElems := by
  unfold cellRefs
  constructor
  · intro h
    by_cases hf : c.fld = some a
    · exact Or.inl hf
    · by_cases he : a ∈ c.elems
      · exact Or.inr (Or.inl he)
      · by_cases hd : a ∈ entryAddrs c.entries
        · exact Or.inr (Or.inr (Or.inl hd))
        · have h1 : c.elems.count a = 0 := List.count_eq_zero.mpr he
          have h2 : (entryAddrs c.entries).count a = 0 := List.count_eq_zero.mpr hd
          simp [hf, h1, h2] at h
          exact Or.inr (Or.inr (Or.inr h))
  · rintro (hf | he | hd | hs)
    · simp [hf]; omega
    · have := List.count_pos_iff.mpr he; omega
    · have := List.count_pos_iff.mpr hd; omega
    · have := List.count_pos_iff.mpr hs; omega

theorem entryAddrs_cons (t : Nat) (ka va : Addr) (es : List (Nat × Addr × Addr)) :
    entryAddrs ((t, ka, va) :: es) = ka :: va :: entryAddrs es := rfl

theorem entryAddrs_cons_count (t : Nat) (ka va : Addr) (es : List (Nat × Addr × Addr)) (a : Addr) :
    (entryAddrs ((t, ka, va) :: es)).count a =
      (entryAddrs es).count a + (if ka = a then 1 else 0) + (if va = a then 1 else 0) := by
  simp only [entryAddrs_cons, List.count_cons, beq_iff_eq]
  by_cases e1 : ka = a <;> by_cases e2 : va = a <;> simp [e1, e2] <;> omega

theorem dictFind_val_mem {kt : Nat} {es : List (Nat × Addr × Addr)} {ka va : Addr}
    (h : dictFind kt es = some (ka, va)) : va ∈ entryAddrs es := by
  induction es with
  | nil => simp [dictFind] at h
  | cons e rest ih =>
    rcases e with ⟨t, k', v'⟩
    simp only [dictFind] at h
    by_cases ht : (t == kt) = true
    · rw [if_pos ht] at h; cases h; simp [entryAddrs_cons]
    · rw [if_neg ht] at h
      have := ih h
      simp [entryAddrs_cons, this]

theorem dictRemove_count_none {kt : Nat} {es es' : List (Nat × Addr × Addr)}
    (h : dictRemove kt es = (none, es')) : es' = es := by
  induction es generalizing es' with
  | nil => simp [dictRemove] at h; exact h
  | cons e rest ih =>
    rcases e with ⟨t, k', v'⟩
    simp only [dictRemove] at h
    by_cases ht : (t == kt) = true
    · rw [if_pos ht] at h; cases h
    · rw [if_neg ht] at h
      cases hr : dictRemove kt rest with
      | mk r rest' =>
        rw [hr] at h; simp only [Prod.mk.injEq] at h
        rcases h with ⟨rfl, rfl⟩
        rw [ih hr]

theorem dictRemove_count_some {kt : Nat} {es es' : List (Nat × Addr × Addr)} {ok ov : Addr}
    (h : dictRemove kt es = (some (ok, ov), es')) (a : Addr) :
    (entryAddrs es').count a + (if ok = a then 1 else 0) + (if ov = a then 1 else 0) =
      (entryAddrs es).count a := by
  induction es generalizing es' with
  | nil => simp [dictRemove] at h
  | cons e rest ih =>
    rcases e with ⟨t, k', v'⟩
    simp only [dictRemove] at h
    by_cases ht : (t == kt) = true
    · rw [if_pos ht] at h; simp only [Prod.mk.injEq, Option.some.injEq] at h
      rcases h with ⟨⟨rfl, rfl⟩, rfl⟩
      rw [entryAddrs_cons_count]
    · rw [if_neg ht] at h
      cases hr : dictRemove kt rest with
      | mk r rest' =>
        rw [hr] at h; simp only [Prod.mk.injEq] at h
        rcases h with ⟨rfl, rfl⟩
        have hstep := ih hr
        rw [entryAddrs_cons_count, entryAddrs_cons_count]
        omega

theorem setAddrs_cons (t : Nat) (ea : Addr) (ss : List (Nat × Addr)) :
    setAddrs ((t, ea) :: ss) = ea :: setAddrs ss := rfl

theorem setAddrs_cons_count (t : Nat) (ea : Addr) (ss : List (Nat × Addr)) (a : Addr) :
    (setAddrs ((t, ea) :: ss)).count a = (setAddrs ss).count a + (if ea = a then 1 else 0) := by
  simp only [setAddrs_cons, List.count_cons, beq_iff_eq]

theorem setRemove_count_some {et : Nat} {ss ss' : List (Nat × Addr)} {oa : Addr}
    (h : setRemove et ss = (some oa, ss')) (a : Addr) :
    (setAddrs ss').count a + (if oa = a then 1 else 0) = (setAddrs ss).count a := by
  induction ss generalizing ss' with
  | nil => simp [setRemove] at h
  | cons e rest ih =>
    rcases e with ⟨t, e'⟩
    simp only [setRemove] at h
    by_cases ht : (t == et) = true
    · rw [if_pos ht] at h; simp only [Prod.mk.injEq, Option.some.injEq] at h
      rcases h with ⟨rfl, rfl⟩
      rw [setAddrs_cons_count]
    · rw [if_neg ht] at h
      cases hr : setRemove et rest with
      | mk r rest' =>
        rw [hr] at h; simp only [Prod.mk.injEq] at h
        rcases h with ⟨rfl, rfl⟩
        have hstep := ih hr
        rw [setAddrs_cons_count, setAddrs_cons_count]
        omega

theorem list_count_set (xs : List Addr) (i : Nat) (old b a : Addr)
    (hget : xs[i]? = some old) :
    (xs.set i b).count a + (if old = a then 1 else 0) =
      xs.count a + (if b = a then 1 else 0) := by
  induction xs generalizing i with
  | nil => simp at hget
  | cons x xs ih =>
    cases i with
    | zero =>
      simp only [List.getElem?_cons_zero, Option.some.injEq] at hget
      subst hget
      simp only [List.set_cons_zero, List.count_cons, beq_iff_eq]
      by_cases e1 : b = a <;> by_cases e2 : x = a <;> simp [e1, e2] <;> omega
    | succ i' =>
      simp only [List.getElem?_cons_succ] at hget
      simp only [List.set_cons_succ, List.count_cons]
      have := ih i' hget
      omega

theorem list_count_dropLast_getLast (xs : List Addr) (b a : Addr)
    (hlast : xs.getLast? = some b) :
    xs.dropLast.count a + (if b = a then 1 else 0) = xs.count a := by
  induction xs with
  | nil => simp at hlast
  | cons x xs ih =>
    cases xs with
    | nil =>
      simp only [List.getLast?_singleton, Option.some.injEq] at hlast
      subst hlast
      by_cases e : x = a <;> simp [List.dropLast, List.count_cons, e]
    | cons y ys =>
      have hne : (y :: ys) ≠ [] := List.cons_ne_nil y ys
      have hlast' : (y :: ys).getLast? = some b := by
        simpa [List.getLast?_cons_cons] using hlast
      have hstep := ih hlast'
      rw [List.dropLast_cons_of_ne_nil hne, List.count_cons, List.count_cons]
      omega

/-! ### pending list -/

theorem count_fldPend_true (c : Cell) (l : List Slot) (a : Addr) :
    (fldPend c ++ l).count (a, true) = l.count (a, true) + (if c.fld = some a then 1 else 0) := by
  unfold fldPend
  cases h : c.fld with
  | none => simp
  | some b =>
    simp only [Option.toList, List.map_cons, List.map_nil, List.singleton_append, List.count_cons]
    by_cases e : b = a <;> simp [e]

theorem count_fldPend_false (c : Cell) (l : List Slot) (a : Addr) :
    (fldPend c ++ l).count (a, false) = l.count (a, false) := by
  unfold fldPend
  cases h : c.fld with
  | none => simp
  | some b => simp [List.count_cons]

theorem mem_fldPend_false {c : Cell} {l : List Slot} {a : Addr} :
    (a, false) ∈ fldPend c ++ l ↔ (a, false) ∈ l := by
  unfold fldPend
  cases h : c.fld <;> simp

theorem count_elemsPend_true (xs : List Addr) (l : List Slot) (a : Addr) :
    (xs.map (fun b => (b, true)) ++ l).count (a, true) = l.count (a, true) + xs.count a := by
  induction xs with
  | nil => simp
  | cons b bs ih =>
    simp only [List.map_cons, List.cons_append, List.count_cons, beq_iff_eq, Prod.mk.injEq,
               and_true, ih]
    by_cases e : b = a <;> simp [e] <;> omega

theorem count_elemsPend_false (xs : List Addr) (l : List Slot) (a : Addr) :
    (xs.map (fun b => (b, true)) ++ l).count (a, false) = l.count (a, false) := by
  induction xs with
  | nil => simp
  | cons b bs ih => simp [List.count_cons, ih]

theorem mem_elemsPend_false {xs : List Addr} {l : List Slot} {a : Addr} :
    (a, false) ∈ xs.map (fun b => (b, true)) ++ l ↔ (a, false) ∈ l := by
  induction xs with
  | nil => simp
  | cons b bs ih => simp [ih]

theorem count_gluePend_true (c : Cell) (l : List Slot) (a : Addr) :
    (gluePend c ++ l).count (a, true) = l.count (a, true) + cellRefs c a := by
  unfold gluePend elemsPend entriesPend setPend cellRefs
  rw [List.append_assoc, List.append_assoc, List.append_assoc,
      count_fldPend_true, count_elemsPend_true, count_elemsPend_true, count_elemsPend_true]
  omega

theorem count_gluePend_false (c : Cell) (l : List Slot) (a : Addr) :
    (gluePend c ++ l).count (a, false) = l.count (a, false) := by
  unfold gluePend elemsPend entriesPend setPend
  rw [List.append_assoc, List.append_assoc, List.append_assoc,
      count_fldPend_false, count_elemsPend_false, count_elemsPend_false, count_elemsPend_false]

theorem mem_gluePend_false {c : Cell} {l : List Slot} {a : Addr} :
    (a, false) ∈ gluePend c ++ l ↔ (a, false) ∈ l := by
  unfold gluePend elemsPend entriesPend setPend
  rw [List.append_assoc, List.append_assoc, List.append_assoc,
      mem_fldPend_false, mem_elemsPend_false, mem_elemsPend_false, mem_elemsPend_false]

theorem count_filterMap {α β : Type} [BEq β] [LawfulBEq β] [DecidableEq β] (L : List α) (g : α → Option β) (v : β) :
    (L.filterMap g).count v = L.countP (fun y => decide (g y = some v)) := by
  induction L with
  | nil => simp
  | cons y L ih =>
    rw [List.filterMap_cons, List.countP_cons]
    cases h : g y with
    | none => simp [ih]
    | some w =>
      simp only [List.count_cons, ih, Option.some.injEq]
      by_cases e : w = v <;> simp [e]

theorem count_slots (N : Nat) (R : Var → Option Slot) (v : Slot) :
    (slots N R).count v = (List.range N).countP (fun y => decide (R y = some v)) :=
  count_filterMap _ _ _

theorem count_slots_true (N : Nat) (R : Var → Option Slot) (a : Addr) :
    (slots N R).count (a, true) = owners N R a := count_slots N R _

theorem count_slots_false (N : Nat) (R : Var → Option Slot) (a : Addr) :
    (slots N R).count (a, false) = bors N R a := count_slots N R _

theorem mem_slots {N : Nat} {R : Var → Option Slot} {v : Slot} :
    v ∈ slots N R ↔ ∃ y, y < N ∧ R y = some v := by
  unfold slots
  simp [List.mem_filterMap]

theorem filterMap_map_opt {α β γ : Type} (L : List α) (g : α → Option β) (h : β → γ) :
    L.filterMap (fun y => (g y).map h) = (L.filterMap g).map h := by
  induction L with
  | nil => rfl
  | cons y L ih =>
    rw [List.filterMap_cons, List.filterMap_cons]
    cases g y <;> simp [ih]

end Tauraro
