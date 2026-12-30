/-
  INV-2′ (only reference cycles leak): at normal completion with every local
  dropped, every surviving cell is reachable, by following heap references
  (single fields or list elements), from a cell that lies on a cycle of heap
  references. Consequently a program whose final heap has no reference cycle
  (the semantic content of the `[S-2]` acyclicity check) leaks nothing.
-/
import Tauraro.Safety

namespace Tauraro

/-- One heap-reference edge from `p` to `a` (via either `p.fld` or `p.elems`). -/
def HeapEdge (H : Addr → Option Cell) (p a : Addr) : Prop :=
  ∃ c, H p = some c ∧ (c.fld = some a ∨ a ∈ c.elems ∨ a ∈ entryAddrs c.entries ∨ a ∈ setAddrs c.setElems)

/-- `HeapPath H n p a`: a directed path of `n` heap-reference edges from `p` to `a`. -/
inductive HeapPath (H : Addr → Option Cell) : Nat → Addr → Addr → Prop where
  | refl (p : Addr) : HeapPath H 0 p p
  | step {n p q a : Addr} : HeapEdge H p q → HeapPath H n q a → HeapPath H (n + 1) p a

/-- `iterN f a n = f^[n] a`. -/
def iterN (f : Addr → Addr) (a : Addr) : Nat → Addr
  | 0 => a
  | n + 1 => f (iterN f a n)

/-- Pigeonhole on `0..B` into `0..B-1`. -/
theorem pigeonhole : ∀ (B : Nat) (f : Nat → Nat), (∀ i, i ≤ B → f i < B) →
    ∃ i j, i < j ∧ j ≤ B ∧ f i = f j
  | 0, f, h => absurd (h 0 (Nat.le_refl _)) (Nat.not_lt_zero _)
  | B + 1, f, h => by
    by_cases hc : ∃ i, i ≤ B ∧ f i = f (B + 1)
    · obtain ⟨i, hi, he⟩ := hc
      exact ⟨i, B + 1, by omega, Nat.le_refl _, he⟩
    · have hne : ∀ i, i ≤ B → f i ≠ f (B + 1) := fun i hi he => hc ⟨i, hi, he⟩
      have hv := h (B + 1) (Nat.le_refl _)
      let g : Nat → Nat := fun i => if f (B + 1) < f i then f i - 1 else f i
      obtain ⟨i, j, hij, hjB, hg⟩ := pigeonhole B g (by
        intro i hi
        have := h i (by omega)
        have := hne i hi
        simp only [g]; split <;> omega)
      refine ⟨i, j, hij, by omega, ?_⟩
      have h1 := hne i (by omega)
      have h2 := hne j hjB
      simp only [g] at hg
      split at hg <;> split at hg <;> omega

/-- In a bounded heap where every live cell has a live heap parent (via a field
    or list element), every live cell is reachable from a cell on a reference cycle. -/
theorem cycle_of_parents (H : Addr → Option Cell) (B : Nat) (hB : ∀ a, B ≤ a → H a = none)
    (hpar : ∀ a c, H a = some c → ∃ p cp, H p = some cp ∧ (cp.fld = some a ∨ a ∈ cp.elems ∨ a ∈ entryAddrs cp.entries ∨ a ∈ setAddrs cp.setElems)) :
    ∀ a c, H a = some c → ∃ r m j, 0 < m ∧ HeapPath H m r r ∧ HeapPath H j r a := by
  intro a c hc
  have live_lt : ∀ q, (∃ c, H q = some c) → q < B := by
    intro q ⟨c, h⟩
    apply Classical.byContradiction; intro hn
    rw [hB q (by omega)] at h; cases h
  have hpar' : ∀ q, (∃ c, H q = some c) → ∃ p, (∃ cp, H p = some cp) ∧ HeapEdge H p q := by
    intro q ⟨c, h⟩
    obtain ⟨p, cp, hp, hf⟩ := hpar q c h
    exact ⟨p, ⟨cp, hp⟩, ⟨cp, hp, hf⟩⟩
  have : ∀ q, Decidable (∃ c, H q = some c) := fun _ => Classical.propDecidable _
  let par : Addr → Addr := fun q =>
    if h : ∃ c, H q = some c then Classical.choose (hpar' q h) else q
  have par_spec : ∀ q, (∃ c, H q = some c) →
      (∃ cp, H (par q) = some cp) ∧ HeapEdge H (par q) q := by
    intro q h
    simp only [par, dif_pos h]
    exact Classical.choose_spec (hpar' q h)
  let seq : Nat → Addr := iterN par a
  have seq_succ : ∀ i, seq (i + 1) = par (seq i) := fun _ => rfl
  have seq_live : ∀ i, ∃ c, H (seq i) = some c := by
    intro i
    induction i with
    | zero => exact ⟨c, hc⟩
    | succ i ih => rw [seq_succ]; exact (par_spec _ ih).1
  have seq_step : ∀ i, HeapEdge H (seq (i + 1)) (seq i) := by
    intro i; rw [seq_succ]; exact (par_spec _ (seq_live i)).2
  have back : ∀ t i, HeapPath H t (seq (i + t)) (seq i) := by
    intro t
    induction t with
    | zero => intro i; exact .refl _
    | succ t ih =>
      intro i
      rw [show i + (t + 1) = (i + t) + 1 by omega]
      exact .step (seq_step (i + t)) (ih i)
  obtain ⟨i, j, hij, _, he⟩ := pigeonhole B seq (fun i _ => live_lt _ (seq_live i))
  refine ⟨seq j, j - i, j, by omega, ?_, ?_⟩
  · have := back (j - i) i
    rw [show i + (j - i) = j by omega] at this
    rw [he] at this
    exact this
  · have := back j 0
    rw [Nat.zero_add] at this
    exact this

/-- **INV-2′ (only reference cycles leak).** If a well-typed program drops all
    its locals and runs to normal completion, every cell still allocated is
    reachable by heap references (fields or list elements) from a cell that lies
    on a reference cycle (`r → … → r` in `m ≥ 1` steps). -/
theorem leak_only_cycles {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = []) :
    ∀ a c, s.H a = some c →
      ∃ r m j, 0 < m ∧ HeapPath s.H m r r ∧ HeapPath s.H j r a := by
  have hg := good_stepN hF n (good_init hP)
  rw [h] at hg
  obtain ⟨_, Γ, _, _, _, hI, _⟩ := hg
  exact cycle_of_parents s.H s.next hI.heapBnd (leak_only_via_fields hF hP n h hfin)

/-- **INV-2 under `[S-2]`.** If the final heap has no cycle of heap references
    (fields or list elements), a well-typed program that drops all its locals
    frees every cell at normal completion. -/
theorem no_leak_acyclic {F : FnTab} {N : Nat} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Ctx.empty) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) (hfin : k = [] ∧ s.pend = [])
    (hacyc : ∀ r m, 0 < m → ¬ HeapPath s.H m r r) : ∀ a, s.H a = none := by
  intro a
  cases hc : s.H a with
  | none => rfl
  | some c =>
    obtain ⟨r, m, _, hm, hr, _⟩ := leak_only_cycles hF hP n h hfin a c hc
    exact absurd hr (hacyc r m hm)

end Tauraro
