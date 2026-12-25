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

/-! ### fields -/

theorem fields_upd {n p : Nat} (hp : p < n) (H : Addr → Option Cell) (v : Option Cell) (a : Addr) :
    fields (upd H p v) n a + (if hasFld H a p then 1 else 0)
      = fields H n a + (if hasFld (upd H p v) a p then 1 else 0) := by
  have := countP_upd (L := List.range n) (List.nodup_range n) (List.mem_range.mpr hp)
    (f := hasFld H a) (g := hasFld (upd H p v) a)
    (by intro y hy; simp [hasFld, upd_other _ _ hy])
  simpa [fields] using this

theorem fields_congr {n : Nat} {H H' : Addr → Option Cell} {a : Addr}
    (h : ∀ p, p < n → hasFld H a p = hasFld H' a p) : fields H n a = fields H' n a :=
  List.countP_congr (fun p hp => by rw [h p (List.mem_range.mp hp)])

theorem fields_succ (H : Addr → Option Cell) (n a : Nat) :
    fields H (n + 1) a = fields H n a + (if hasFld H a n then 1 else 0) := by
  simp only [fields, List.range_succ, List.countP_append, List.countP_cons, List.countP_nil]
  omega

theorem fields_pos {n p : Nat} {H : Addr → Option Cell} {a : Addr}
    (hp : p < n) (h : hasFld H a p = true) : 1 ≤ fields H n a :=
  countP_pos_of (List.mem_range.mpr hp) h

theorem hasFld_iff {H : Addr → Option Cell} {a p : Addr} :
    hasFld H a p = true ↔ ∃ c, H p = some c ∧ c.fld = some a := by
  unfold hasFld
  cases H p <;> simp

/-! ### pending list -/

theorem count_gluePend_true (c : Cell) (l : List Slot) (a : Addr) :
    (gluePend c ++ l).count (a, true) = l.count (a, true) + (if c.fld = some a then 1 else 0) := by
  unfold gluePend
  cases h : c.fld with
  | none => simp
  | some b =>
    simp only [Option.toList, List.map_cons, List.map_nil, List.singleton_append, List.count_cons]
    by_cases e : b = a <;> simp [e]

theorem count_gluePend_false (c : Cell) (l : List Slot) (a : Addr) :
    (gluePend c ++ l).count (a, false) = l.count (a, false) := by
  unfold gluePend
  cases h : c.fld with
  | none => simp
  | some b => simp [List.count_cons]

theorem mem_gluePend_false {c : Cell} {l : List Slot} {a : Addr} :
    (a, false) ∈ gluePend c ++ l ↔ (a, false) ∈ l := by
  unfold gluePend
  cases h : c.fld <;> simp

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
