/-
  Exclusive `mut ref` borrows and region/outlives core for Tauraro.

  Self-contained calculus (`Tauraro.MutRef`) modeling:
  * **Types** `MTy`: owned cells (`own ρ`), shared borrows (`shr l ρ`), and exclusive
    mutable borrows (`mut l ρ`), each tagged with a lexical region `ρ : Region`;
  * **Outlives order** `Outlives ρ1 ρ2 := ρ1 ≤ ρ2` (outer regions have smaller indices,
    so a borrow in region `ρ` may only borrow from a lender with `ρl ≤ ρ`);
  * **Borrow exclusivity & reborrowing**:
    - `borrowShr b x ρ` requires `CanRead Γ x` and `Outlives (region x) ρ`;
    - `borrowMut m x ρ` requires `CanWrite Γ x` (no active `shr` or `mut` borrow of `x`)
      and `Outlives (region x) ρ`;
    - `endb b` requires `NoBor Γ b` (no active reborrow of `b`);
    - `write x n` requires `CanWrite Γ x` (rejected on `shr` and on borrowed lenders);
    - `mov` / `drop` require `own` and `NoBor Γ x`;
  * **Main theorems** (fully checked, standard Lean logic only):
    - `mut_no_memory_error` — INV-1 (never hits `MConf.err`);
    - `mut_rc_invariant` — live cell refcounts equal owning locals; every slot
      (`own`, `shr`, `mut`) points at a live cell;
    - `mut_exclusive` — **Aliasing XOR Mutability**: whenever `CanWrite Γ x` on cell `a`,
      no other variable `y ≠ x` with `CanRead Γ y` points at `a`;
    - `mut_region_outlives` — every active borrow's lender is live, holds the same
      address, and outlives the borrow's region;
    - Positive examples (`mutWriteProg`, `mutReborrowProg`, `shrAfterMutProg`) and
      negative rejections (double `&mut`, `&`+`&mut`, write through `&`, write to
      borrowed lender, drop while `&mut` active, end reborrowed `mut`, region escape).
-/
import Tauraro.Count

namespace Tauraro.MutRef

abbrev Region := Nat

/-- `ρ1` outlives `ρ2`: a lender in `ρ1` stays valid throughout `ρ2`. -/
def Outlives (ρ1 ρ2 : Region) : Prop := ρ1 ≤ ρ2

/-- Ownership and borrow types with lexical regions. -/
inductive MTy where
  | own (ρ : Region)
  | shr (l : Var) (ρ : Region)
  | excl (l : Var) (ρ : Region)
  deriving DecidableEq

def MTy.region : MTy → Region
  | .own ρ => ρ
  | .shr _ ρ => ρ
  | .excl _ ρ => ρ

def MTy.lender? : MTy → Option Var
  | .own _ => none
  | .shr l _ => some l
  | .excl l _ => some l

abbrev MCtx := Var → Option MTy

def MCtx.empty : MCtx := fun _ => none

/-- No active borrow (shared or mutable) borrows from `x`. -/
def NoBor (Γ : MCtx) (x : Var) : Prop :=
  ∀ y, (Γ y).bind MTy.lender? ≠ some x

/-- No active mutable borrow borrows directly from `x`. -/
def NoMutBor (Γ : MCtx) (x : Var) : Prop :=
  ∀ y ρ, Γ y ≠ some (.excl x ρ)

/-- `x` may be read: `own` (without an active `mut` borrow), or an un-reborrowed borrow. -/
def CanRead (Γ : MCtx) (x : Var) : Prop :=
  match Γ x with
  | some (.own _) => NoMutBor Γ x
  | some (.shr _ _) => NoBor Γ x
  | some (.excl _ _) => NoBor Γ x
  | none => False

/-- `x` may be written or exclusively borrowed: `own` or `mut` with no borrows. -/
def CanWrite (Γ : MCtx) (x : Var) : Prop :=
  match Γ x with
  | some (.own _) => NoBor Γ x
  | some (.excl _ _) => NoBor Γ x
  | _ => False

theorem CanWrite.noBor {Γ : MCtx} {x : Var} (h : CanWrite Γ x) : NoBor Γ x := by
  unfold CanWrite at h
  cases hx : Γ x with
  | none => rw [hx] at h; exact h.elim
  | some t => rw [hx] at h; cases t <;> first | exact h | exact h.elim

theorem CanWrite.canRead {Γ : MCtx} {x : Var} (h : CanWrite Γ x) : CanRead Γ x := by
  unfold CanWrite at h
  unfold CanRead
  cases hx : Γ x with
  | none => rw [hx] at h; exact h.elim
  | some t =>
    rw [hx] at h
    cases t with
    | own _ => exact fun y _ hy => h y (by simp [hy, MTy.lender?])
    | shr _ _ => exact h.elim
    | excl _ _ => exact h

/-! ## Syntax and small-step machine -/

inductive MStmt where
  | alloc     (x : Var) (n : Nat) (ρ : Region)
  | mov       (y x : Var) (ρ : Region)
  | drop      (x : Var)
  | borrowShr (b x : Var) (ρ : Region)
  | borrowMut (m x : Var) (ρ : Region)
  | endb      (b : Var)
  | read      (x : Var)
  | write     (x : Var) (n : Nat)
  | ite       (x : Var) (s1 s2 : List MStmt)

structure MCell where
  rc  : Nat
  val : Nat

abbrev MSlot := Addr × Bool

structure MSt where
  H    : Addr → Option MCell
  R    : Var → Option MSlot
  next : Addr
  out  : List Nat

inductive MConf where
  | run (s : MSt) (k : List MStmt)
  | err

def mRelease (s : MSt) (a : Addr) : Option MSt :=
  match s.H a with
  | none => none
  | some c =>
    if c.rc ≤ 1 then some { s with H := upd s.H a none }
    else some { s with H := upd s.H a (some { c with rc := c.rc - 1 }) }

def mExec (s : MSt) : MStmt → List MStmt → MConf
  | .alloc x n _, k =>
    .run { s with H := upd s.H s.next (some ⟨1, n⟩),
                  R := upd s.R x (some (s.next, true)),
                  next := s.next + 1 } k
  | .mov y x _, k =>
    match s.R x with
    | some (a, true) => .run { s with R := upd (upd s.R x none) y (some (a, true)) } k
    | _ => .err
  | .drop x, k =>
    match s.R x with
    | some (a, true) =>
      match mRelease { s with R := upd s.R x none } a with
      | some s' => .run s' k
      | none => .err
    | _ => .err
  | .borrowShr b x _, k =>
    match s.R x with
    | some (a, _) => .run { s with R := upd s.R b (some (a, false)) } k
    | none => .err
  | .borrowMut m x _, k =>
    match s.R x with
    | some (a, _) => .run { s with R := upd s.R m (some (a, false)) } k
    | none => .err
  | .endb b, k =>
    match s.R b with
    | some (_, false) => .run { s with R := upd s.R b none } k
    | _ => .err
  | .read x, k =>
    match s.R x with
    | some (a, _) =>
      match s.H a with
      | some c => .run { s with out := c.val :: s.out } k
      | none => .err
    | none => .err
  | .write x n, k =>
    match s.R x with
    | some (a, _) =>
      match s.H a with
      | some c => .run { s with H := upd s.H a (some { c with val := n }) } k
      | none => .err
    | none => .err
  | .ite x s1 s2, k =>
    match s.R x with
    | some (a, _) =>
      match s.H a with
      | some c => .run s (if c.val ≠ 0 then s1 ++ k else s2 ++ k)
      | none => .err
    | none => .err

def mStep : MConf → MConf
  | .err => .err
  | .run s [] => .run s []
  | .run s (i :: k) => mExec s i k

def mStepN : Nat → MConf → MConf
  | 0, c => c
  | n + 1, c => mStepN n (mStep c)

def MSt.init : MSt := ⟨fun _ => none, fun _ => none, 0, []⟩
def MConf.init (P : List MStmt) : MConf := .run MSt.init P

/-! ## Ownership + exclusive-borrow + region typing -/

inductive MWT (N : Nat) : MCtx → List MStmt → MCtx → Prop where
  | nil {Γ} : MWT N Γ [] Γ
  | alloc {Γ Γ' x n ρ k} :
      x < N → Γ x = none →
      MWT N (upd Γ x (some (.own ρ))) k Γ' →
      MWT N Γ (.alloc x n ρ :: k) Γ'
  | mov {Γ Γ' x y ρ ρx k} :
      y < N → Γ y = none → Γ x = some (.own ρx) → NoBor Γ x → Outlives ρx ρ →
      MWT N (upd (upd Γ x none) y (some (.own ρ))) k Γ' →
      MWT N Γ (.mov y x ρ :: k) Γ'
  | drop {Γ Γ' x ρ k} :
      Γ x = some (.own ρ) → NoBor Γ x →
      MWT N (upd Γ x none) k Γ' →
      MWT N Γ (.drop x :: k) Γ'
  | borrowShr {Γ Γ' b x t ρ k} :
      b < N → Γ b = none → Γ x = some t → CanRead Γ x → Outlives t.region ρ →
      MWT N (upd Γ b (some (.shr x ρ))) k Γ' →
      MWT N Γ (.borrowShr b x ρ :: k) Γ'
  | borrowMut {Γ Γ' m x t ρ k} :
      m < N → Γ m = none → Γ x = some t → CanWrite Γ x → Outlives t.region ρ →
      MWT N (upd Γ m (some (.excl x ρ))) k Γ' →
      MWT N Γ (.borrowMut m x ρ :: k) Γ'
  | endb {Γ Γ' b t k} :
      Γ b = some t → t.lender?.isSome = true → NoBor Γ b →
      MWT N (upd Γ b none) k Γ' →
      MWT N Γ (.endb b :: k) Γ'
  | read {Γ Γ' x k} :
      CanRead Γ x → MWT N Γ k Γ' → MWT N Γ (.read x :: k) Γ'
  | write {Γ Γ' x n k} :
      CanWrite Γ x → MWT N Γ k Γ' → MWT N Γ (.write x n :: k) Γ'
  | ite {Γ Γ1 Γ' x s1 s2 k} :
      CanRead Γ x → MWT N Γ s1 Γ1 → MWT N Γ s2 Γ1 → MWT N Γ1 k Γ' →
      MWT N Γ (.ite x s1 s2 :: k) Γ'

theorem MWT.append {N Γ Γ1 Γ'} {s k : List MStmt} (h1 : MWT N Γ s Γ1) (h2 : MWT N Γ1 k Γ') :
    MWT N Γ (s ++ k) Γ' := by
  induction h1 with
  | nil => exact h2
  | alloc a b _ ih => exact .alloc a b (ih h2)
  | mov a b c d e _ ih => exact .mov a b c d e (ih h2)
  | drop a b _ ih => exact .drop a b (ih h2)
  | borrowShr a b c d e _ ih => exact .borrowShr a b c d e (ih h2)
  | borrowMut a b c d e _ ih => exact .borrowMut a b c d e (ih h2)
  | endb a b c _ ih => exact .endb a b c (ih h2)
  | read a _ ih => exact .read a (ih h2)
  | write a _ ih => exact .write a (ih h2)
  | ite a _ _ _ ih1 ih2 ihk => exact .ite a ‹_› ‹_› (ihk h2)

/-! ## Reference accounting -/

def mRcOf (H : Addr → Option MCell) (a : Addr) : Nat :=
  match H a with | some c => c.rc | none => 0

abbrev mOwners := owners

theorem mOwners_upd_eq {N : Nat} {R : Var → Option MSlot} {x : Var} {v : Option MSlot}
    {a : Addr} (hx : x < N)
    (h : decide (v = some (a, true)) = decide (R x = some (a, true))) :
    mOwners N (upd R x v) a = mOwners N R a := by
  have h1 := owners_upd hx R v a
  unfold mOwners
  by_cases hv : v = some (a, true) <;> by_cases hr : R x = some (a, true)
  · simp [hv, hr] at h1 ⊢; exact h1
  · simp [hv, hr] at h
  · simp [hv, hr] at h
  · simp [hv, hr] at h1 ⊢; exact h1

theorem mOwners_upd_inc {N : Nat} {R : Var → Option MSlot} {x : Var} {a : Addr}
    (hx : x < N) (hR : R x = none) :
    mOwners N (upd R x (some (a, true))) a = mOwners N R a + 1 := by
  have h1 := owners_upd hx R (some (a, true)) a
  simp [hR] at h1; exact h1

theorem mOwners_upd_dec {N : Nat} {R : Var → Option MSlot} {x : Var} {a : Addr}
    (hx : x < N) (hR : R x = some (a, true)) :
    mOwners N (upd R x none) a + 1 = mOwners N R a := by
  have h1 := owners_upd hx R none a
  simp [hR] at h1; exact h1

/-! ## Transitive lender chains & acyclicity via depth -/

inductive Reach (Γ : MCtx) : Var → Var → Prop where
  | refl (x : Var) : Reach Γ x x
  | step {y l x : Var} {t : MTy} : Γ y = some t → t.lender? = some l → Reach Γ l x → Reach Γ y x

theorem Reach.trans {Γ : MCtx} {z y x : Var} (h1 : Reach Γ z y) (h2 : Reach Γ y x) :
    Reach Γ z x := by
  induction h1 with
  | refl _ => exact h2
  | step hy hl _ ih => exact .step hy hl (ih h2)

theorem Reach.eq_of_noBor {Γ : MCtx} {y x : Var} (hr : Reach Γ y x) (hnb : NoBor Γ x) : y = x := by
  induction hr with
  | refl _ => rfl
  | @step y l x t hy hl _ ih =>
    have heq : l = x := ih hnb
    subst heq
    exact absurd (by simp [hy, hl]) (hnb y)

theorem Reach.not_noBor_of_ne {Γ : MCtx} {x y : Var} (hr : Reach Γ x y) (hne : x ≠ y) :
    ¬ NoBor Γ y :=
  fun hnb => hne (hr.eq_of_noBor hnb)

theorem Reach.eq_of_own_left {Γ : MCtx} {x y : Var} {ρ : Region}
    (hx : Γ x = some (.own ρ)) (hr : Reach Γ x y) : x = y := by
  cases hr with
  | refl _ => rfl
  | step hy hl _ => rw [hx] at hy; cases hy; simp [MTy.lender?] at hl

theorem Reach.upd_fresh {Γ : MCtx} {b : Var} {tb : MTy} {y x : Var}
    (hb : Γ b = none) (hr : Reach Γ y x) : Reach (upd Γ b (some tb)) y x := by
  induction hr with
  | refl _ => exact .refl _
  | @step y l x t hy hl _ ih =>
    have hne : y ≠ b := fun e => by subst e; rw [hb] at hy; cases hy
    exact .step (by rw [upd_other _ _ hne]; exact hy) hl ih

theorem Reach.upd_remove_noBor {Γ : MCtx} {b y x : Var}
    (hnb : NoBor Γ b) (hne : y ≠ b) (hr : Reach Γ y x) : Reach (upd Γ b none) y x := by
  induction hr with
  | refl _ => exact .refl _
  | @step y l x t hy hl _ ih =>
    have hln : l ≠ b := fun e => by subst e; exact hnb y (by simp [hy, hl])
    exact .step (by rw [upd_other _ _ hne]; exact hy) hl (ih hln)

/-- Depth monotonicity gives instant acyclicity of lender chains. -/
theorem Reach.depth_le {Γ : MCtx} {dep : Var → Nat}
    (hd : ∀ b t l, Γ b = some t → t.lender? = some l → dep l < dep b)
    {y x : Var} (hr : Reach Γ y x) : dep x ≤ dep y := by
  induction hr with
  | refl _ => exact Nat.le_refl _
  | step hy hl _ ih => have := hd _ _ _ hy hl; omega

theorem Reach.depth_lt {Γ : MCtx} {dep : Var → Nat}
    (hd : ∀ b t l, Γ b = some t → t.lender? = some l → dep l < dep b)
    {y x : Var} (hr : Reach Γ y x) (hne : y ≠ x) : dep x < dep y := by
  cases hr with
  | refl _ => exact absurd rfl hne
  | step hy hl hrest =>
    have h1 := hd _ _ _ hy hl
    have h2 := hrest.depth_le hd
    omega

theorem Reach.antisymm {Γ : MCtx} {dep : Var → Nat}
    (hd : ∀ b t l, Γ b = some t → t.lender? = some l → dep l < dep b)
    {x y : Var} (h1 : Reach Γ x y) (h2 : Reach Γ y x) : x = y := by
  exact Classical.byContradiction fun hne => by
    have := h1.depth_lt hd hne
    have := h2.depth_lt hd (Ne.symm hne)
    omega

/-- If `b = .excl x ρ` where `x` is `own` and `NoBor Γ b`, then no other `mut`
    variable `z ≠ b` can satisfy `Reach Γ z b` or `Reach Γ b z` (other than `z = x`). -/
theorem Reach.of_step_own {Γ : MCtx} {b x z : Var} {tb : MTy} {ρx : Region}
    (hb : Γ b = some tb) (hl : tb.lender? = some x) (hx : Γ x = some (.own ρx))
    (hr : Reach Γ b z) : z = b ∨ z = x := by
  cases hr with
  | refl _ => exact Or.inl rfl
  | step hb' hl' hrest =>
    rw [hb] at hb'; cases hb'
    rw [hl] at hl'; cases hl'
    exact Or.inr (hrest.eq_of_own_left hx).symm

/-! ## Full invariant & preservation -/

structure GoodSt (N : Nat) (Γ : MCtx) (s : MSt) : Prop where
  depOrd       : ∃ dep : Var → Nat, ∀ b t l, Γ b = some t → t.lender? = some l → dep l < dep b
  bnd          : ∀ x, N ≤ x → Γ x = none
  noneEq       : ∀ x, Γ x = none → s.R x = none
  ownEq        : ∀ x ρ, Γ x = some (.own ρ) → ∃ a, s.R x = some (a, true)
  borEq        : ∀ b t l, Γ b = some t → t.lender? = some l →
                   ∃ a tl, s.R b = some (a, false) ∧ Γ l = some tl ∧
                     (∃ β, s.R l = some (a, β)) ∧ Outlives tl.region t.region
  borRoot      : ∀ x a β, s.R x = some (a, β) →
                   ∃ r ρ, Γ r = some (.own ρ) ∧ s.R r = some (a, true) ∧ Reach Γ x r
  ownDisj      : ∀ x y ρx ρy a, Γ x = some (.own ρx) → Γ y = some (.own ρy) →
                   s.R x = some (a, true) → s.R y = some (a, true) → x = y
  mutPath      : ∀ x y a, (∃ β, s.R x = some (a, β)) → (∃ β, s.R y = some (a, β)) →
                   (∃ ρ, Γ x = some (.own ρ)) ∨ (∃ l ρ, Γ x = some (.excl l ρ)) →
                   Reach Γ y x ∨ (Reach Γ x y ∧ x ≠ y)
  mutBlocksOwn : ∀ x y a ρx ly ρy, Γ x = some (.own ρx) → Γ y = some (.excl ly ρy) →
                   s.R x = some (a, true) → s.R y = some (a, false) → ¬ NoMutBor Γ x
  heapBnd      : ∀ a, s.next ≤ a → s.H a = none
  rcPos        : ∀ a c, s.H a = some c → 1 ≤ c.rc
  rcEq         : ∀ a, mRcOf s.H a = mOwners N s.R a

theorem GoodSt.lt_of_some {N : Nat} {Γ : MCtx} {s : MSt} (hg : GoodSt N Γ s)
    {x : Var} {t : MTy} (hx : Γ x = some t) : x < N :=
  if h : x < N then h else absurd hx (by rw [hg.bnd x (Nat.le_of_not_lt h)]; simp)

theorem GoodSt.live {N : Nat} {Γ : MCtx} {s : MSt} (hg : GoodSt N Γ s)
    {x : Var} {a : Addr} {β : Bool} (hx : s.R x = some (a, β)) : ∃ c, s.H a = some c := by
  obtain ⟨r, ρ, hr, hrr, _⟩ := hg.borRoot x a β hx
  have hlt := hg.lt_of_some hr
  have hpos : 0 < mOwners N s.R a :=
    List.countP_pos_iff.mpr ⟨r, List.mem_range.mpr hlt, by simp [hrr]⟩
  have hrc := hg.rcEq a
  cases hc : s.H a with
  | none => simp [mRcOf, hc] at hrc; omega
  | some c => exact ⟨c, rfl⟩

theorem GoodSt.addr_lt {N : Nat} {Γ : MCtx} {s : MSt} (hg : GoodSt N Γ s)
    {x : Var} {a : Addr} {β : Bool} (hx : s.R x = some (a, β)) : a < s.next := by
  obtain ⟨c, hc⟩ := hg.live hx
  exact if h : a < s.next then h else absurd hc (by rw [hg.heapBnd a (Nat.le_of_not_lt h)]; simp)

theorem GoodSt.unique_of_own_noBor {N : Nat} {Γ : MCtx} {s : MSt} (hg : GoodSt N Γ s)
    {x : Var} {a : Addr} {ρ : Region}
    (hox : Γ x = some (.own ρ)) (hnb : NoBor Γ x) (hRx : s.R x = some (a, true))
    {y : Var} {βy : Bool} (hRy : s.R y = some (a, βy)) : y = x := by
  rcases hg.mutPath x y a ⟨true, hRx⟩ ⟨βy, hRy⟩ (Or.inl ⟨ρ, hox⟩) with hr | ⟨hr, hne⟩
  · exact hr.eq_of_noBor hnb
  · exact absurd (hr.eq_of_own_left hox) hne

theorem GoodSt.slot_of_canRead {N : Nat} {Γ : MCtx} {s : MSt} (hg : GoodSt N Γ s)
    {x : Var} (hr : CanRead Γ x) : ∃ a β, s.R x = some (a, β) := by
  unfold CanRead at hr
  cases hx : Γ x with
  | none => rw [hx] at hr; exact hr.elim
  | some t =>
    cases t with
    | own ρ => obtain ⟨a, ha⟩ := hg.ownEq x ρ hx; exact ⟨a, true, ha⟩
    | shr l ρ => obtain ⟨a, _, hb, _, _, _⟩ := hg.borEq x (.shr l ρ) l hx rfl; exact ⟨a, false, hb⟩
    | excl l ρ => obtain ⟨a, _, hb, _, _, _⟩ := hg.borEq x (.excl l ρ) l hx rfl; exact ⟨a, false, hb⟩

/-- **Aliasing XOR Mutability:** whenever `CanWrite Γ x` holds on cell `a`, no other
    variable `y ≠ x` with `CanRead Γ y` points at `a`. -/
theorem GoodSt.exclusive {N : Nat} {Γ : MCtx} {s : MSt} (hg : GoodSt N Γ s)
    {x : Var} {a : Addr} (hw : CanWrite Γ x) (hx : ∃ β, s.R x = some (a, β)) :
    ∀ y, y ≠ x → CanRead Γ y → ∀ βy, s.R y ≠ some (a, βy) := by
  intro y hne hry βy hy
  have hxm : (∃ ρ, Γ x = some (.own ρ)) ∨ (∃ l ρ, Γ x = some (.excl l ρ)) := by
    unfold CanWrite at hw
    cases hgx : Γ x with
    | none => rw [hgx] at hw; exact hw.elim
    | some t =>
      rw [hgx] at hw
      cases t with
      | own ρ => exact Or.inl ⟨ρ, rfl⟩
      | shr _ _ => exact hw.elim
      | excl l ρ => exact Or.inr ⟨l, ρ, rfl⟩
  rcases hg.mutPath x y a hx ⟨βy, hy⟩ hxm with hreach | ⟨hreach, _⟩
  · exact hne (hreach.eq_of_noBor hw.noBor)
  · unfold CanRead at hry
    cases hgy : Γ y with
    | none => rw [hgy] at hry; exact hry.elim
    | some ty =>
      rw [hgy] at hry
      cases ty with
      | own ρy =>
        rcases hxm with ⟨ρx, hgx⟩ | ⟨lx, ρx, hgx⟩
        · obtain ⟨ax, hax⟩ := hg.ownEq x ρx hgx
          obtain ⟨ay, hay⟩ := hg.ownEq y ρy hgy
          have hax' : ax = a := by obtain ⟨_, h'⟩ := hx; rw [hax] at h'; cases h'; rfl
          have hay' : ay = a := by rw [hay] at hy; cases hy; rfl
          exact hne (hg.ownDisj x y ρx ρy a hgx hgy (hax' ▸ hax) (hay' ▸ hay)).symm
        · obtain ⟨ax, _, hax, _, _, _⟩ := hg.borEq x (.excl lx ρx) lx hgx rfl
          obtain ⟨ay, hay⟩ := hg.ownEq y ρy hgy
          have hax' : ax = a := by obtain ⟨_, h'⟩ := hx; rw [hax] at h'; cases h'; rfl
          have hay' : ay = a := by rw [hay] at hy; cases hy; rfl
          exact hg.mutBlocksOwn y x a ρy lx ρx hgy hgx (hay' ▸ hay) (hax' ▸ hax) hry
      | shr _ _ => exact hreach.not_noBor_of_ne hne.symm hry
      | excl _ _ => exact hreach.not_noBor_of_ne hne.symm hry

theorem good_init (N : Nat) : GoodSt N MCtx.empty MSt.init := by
  refine {
    depOrd       := ⟨fun _ => 0, fun _ _ _ h => by cases h⟩
    bnd          := fun _ _ => rfl
    noneEq       := fun _ _ => rfl
    ownEq        := fun _ _ h => by cases h
    borEq        := fun _ _ _ h => by cases h
    borRoot      := fun _ _ _ h => by cases h
    ownDisj      := fun _ _ _ _ _ h => by cases h
    mutPath      := fun _ _ _ ⟨_, h⟩ => by cases h
    mutBlocksOwn := fun _ _ _ _ _ _ h => by cases h
    heapBnd      := fun _ _ => rfl
    rcPos        := fun _ _ h => by cases h
    rcEq         := fun a => by simp [mRcOf, mOwners, owners, MSt.init]
  }


/-- Step preservation for the `mut ref` calculus. -/
theorem mwt_step {N : Nat} {Γ Γ' : MCtx} {s : MSt} {i : MStmt} {k : List MStmt}
    (hw : MWT N Γ (i :: k) Γ') (hg : GoodSt N Γ s) :
    ∃ Γ1 s1 k1, mExec s i k = .run s1 k1 ∧ MWT N Γ1 k1 Γ' ∧ GoodSt N Γ1 s1 := by
  cases hw with
  | @alloc _ _ x n ρ _ hx hn hk =>
    obtain ⟨dep, hdep⟩ := hg.depOrd
    have hRx : s.R x = none := hg.noneEq x hn
    have hfresh : ∀ y a β, s.R y = some (a, β) → a ≠ s.next := fun y a β hy e =>
      Nat.ne_of_lt (hg.addr_lt hy) e
    let s1 : MSt := { H := upd s.H s.next (some ⟨1, n⟩), R := upd s.R x (some (s.next, true)), next := s.next + 1, out := s.out }
    refine ⟨upd Γ x (some (.own ρ)), s1, k, rfl, hk, ?_⟩
    refine {
      depOrd := ⟨upd dep x 0, ?_⟩
      bnd := ?_
      noneEq := ?_
      ownEq := ?_
      borEq := ?_
      borRoot := ?_
      ownDisj := ?_
      mutPath := ?_
      mutBlocksOwn := ?_
      heapBnd := ?_
      rcPos := ?_
      rcEq := ?_
    }
    · intro b tb l hb hl
      have hbx : b ≠ x := fun e => by rw [e, upd_same] at hb; cases hb; simp [MTy.lender?] at hl
      rw [upd_other _ _ hbx] at hb
      obtain ⟨_, _, _, hrl, _, _⟩ := hg.borEq b tb l hb hl
      have hlx : l ≠ x := fun e => by rw [e, hn] at hrl; cases hrl
      rw [upd_other _ _ hlx, upd_other _ _ hbx]; exact hdep b tb l hb hl
    · intro y hy; rw [upd_other _ _ (by omega)]; exact hg.bnd y hy
    · intro y hy
      by_cases e : y = x
      · rw [e, upd_same] at hy; cases hy
      · rw [upd_other _ _ e] at hy; dsimp only [s1]; exact (upd_other _ _ e).trans (hg.noneEq y hy)
    · intro y ρy hy
      by_cases e : y = x
      · rw [e]; dsimp only [s1]; exact ⟨s.next, upd_same _ _ _⟩
      · rw [upd_other _ _ e] at hy; obtain ⟨a, ha⟩ := hg.ownEq y ρy hy; dsimp only [s1]; exact ⟨a, (upd_other _ _ e).trans ha⟩
    · intro b tb l hb hl
      have hbn : b ≠ x := fun e => by rw [e, upd_same] at hb; cases hb; simp [MTy.lender?] at hl
      rw [upd_other _ _ hbn] at hb
      obtain ⟨a, tl, hrb, hrl, ⟨βl, hβl⟩, ho⟩ := hg.borEq b tb l hb hl
      have hln : l ≠ x := fun e => by rw [e, hn] at hrl; cases hrl
      dsimp only [s1]; exact ⟨a, tl, (upd_other _ _ hbn).trans hrb, (upd_other _ _ hln).trans hrl,
        ⟨βl, (upd_other _ _ hln).trans hβl⟩, ho⟩
    · intro y a β hy
      dsimp only [s1] at hy ⊢
      by_cases e : y = x
      · rw [e, upd_same] at hy; cases hy; rw [e]
        exact ⟨x, ρ, upd_same _ _ _, upd_same _ _ _, .refl x⟩
      · rw [upd_other _ _ e] at hy
        obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot y a β hy
        have hrn : r ≠ x := fun er => by rw [er, hn] at hr; cases hr
        exact ⟨r, ρr, (upd_other _ _ hrn).trans hr, (upd_other _ _ hrn).trans hrr, hrc.upd_fresh hn⟩
    · intro y1 y2 ρ1 ρ2 a h1 h2 r1 r2
      dsimp only [s1] at r1 r2
      by_cases e1 : y1 = x
      · rw [e1, upd_same] at r1; cases r1
        by_cases e2 : y2 = x
        · exact e1.trans e2.symm
        · rw [upd_other _ _ e2] at r2; exact absurd rfl (hfresh y2 s.next true r2)
      · by_cases e2 : y2 = x
        · rw [e2, upd_same] at r2; cases r2
          rw [upd_other _ _ e1] at r1; exact absurd rfl (hfresh y1 s.next true r1)
        · rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
          exact hg.ownDisj y1 y2 ρ1 ρ2 a h1 h2 r1 r2
    · intro y1 y2 a ⟨β1, r1⟩ ⟨β2, r2⟩ hm
      dsimp only [s1] at r1 r2
      by_cases e1 : y1 = x
      · rw [e1, upd_same] at r1; cases r1
        by_cases e2 : y2 = x
        · rw [e1, e2]; exact Or.inl (.refl x)
        · rw [upd_other _ _ e2] at r2; exact absurd rfl (hfresh y2 s.next β2 r2)
      · rw [upd_other _ _ e1] at r1
        have he2 : y2 ≠ x := fun e => by
          rw [e, upd_same] at r2; cases r2; exact hfresh y1 s.next β1 r1 rfl
        rw [upd_other _ _ he2] at r2
        rw [upd_other _ _ e1] at hm
        rcases hg.mutPath y1 y2 a ⟨β1, r1⟩ ⟨β2, r2⟩ hm with hr | ⟨hr, hne⟩
        · exact Or.inl (hr.upd_fresh hn)
        · exact Or.inr ⟨hr.upd_fresh hn, hne⟩
    · intro y1 y2 a ρ1 ly2 ρ2 h1 h2 r1 r2
      dsimp only [s1] at r1 r2
      have h1n : y1 ≠ x := fun e => by
        rw [e, upd_same] at r1; cases r1
        have h2n : y2 ≠ x := fun e2 => by rw [e2, upd_same] at h2; cases h2
        rw [upd_other _ _ h2n] at r2; exact hfresh y2 s.next false r2 rfl
      have h2n : y2 ≠ x := fun e => by rw [e, upd_same] at h2; cases h2
      rw [upd_other _ _ h1n] at h1 r1; rw [upd_other _ _ h2n] at h2 r2
      intro hnb; apply hg.mutBlocksOwn y1 y2 a ρ1 ly2 ρ2 h1 h2 r1 r2
      intro z ρz hz
      have hzn : z ≠ x := fun e => by rw [e, hn] at hz; cases hz
      exact hnb z ρz ((upd_other _ _ hzn).trans hz)
    · intro a ha
      change s.next + 1 ≤ a at ha
      change upd s.H s.next (some ⟨1, n⟩) a = none
      rw [upd_other _ _ (by omega)]; exact hg.heapBnd a (by omega)
    · intro a c hc
      change upd s.H s.next (some ⟨1, n⟩) a = some c at hc
      by_cases ea : a = s.next
      · rw [ea, upd_same] at hc; cases hc; exact Nat.le_refl 1
      · rw [upd_other _ _ ea] at hc; exact hg.rcPos a c hc
    · intro a
      change mRcOf (upd s.H s.next (some ⟨1, n⟩)) a = mOwners N (upd s.R x (some (s.next, true))) a
      by_cases ea : a = s.next
      · rw [ea]
        have hzero : mOwners N s.R s.next = 0 := by
          unfold mOwners owners; rw [List.countP_eq_zero]
          intro y _ hy; simp only [decide_eq_true_eq] at hy
          exact hfresh y s.next true hy rfl
        rw [mOwners_upd_inc hx hRx, hzero]; simp [mRcOf, upd]
      · rw [mOwners_upd_eq hx (by simp [hRx, Ne.symm ea])]
        simpa [mRcOf, upd, ea] using hg.rcEq a
  | @mov _ _ x y ρ ρx _ hy hny hox hnb _ hk =>
    obtain ⟨dep, hdep⟩ := hg.depOrd
    obtain ⟨a, hRx⟩ := hg.ownEq x ρx hox
    have hRy : s.R y = none := hg.noneEq y hny
    have hxy : x ≠ y := fun e => by rw [e, hny] at hox; cases hox
    have hno_bor_a : ∀ z βz, s.R z = some (a, βz) → z = x := fun z βz hz =>
      hg.unique_of_own_noBor hox hnb hRx hz
    have hxlt : x < N := hg.lt_of_some hox
    let Γ1 : MCtx := upd (upd Γ x none) y (some (.own ρ))
    let R1 : Var → Option MSlot := upd (upd s.R x none) y (some (a, true))
    let s1 : MSt := { H := s.H, R := R1, next := s.next, out := s.out }
    refine ⟨Γ1, s1, k, by simp [mExec, hRx, s1, R1], hk, ?_⟩
    have hR1_other : ∀ z, z ≠ y → z ≠ x → R1 z = s.R z := fun z hzy hzx => by
      simp [R1, upd, hzy, hzx]
    have hΓ1_other : ∀ z, z ≠ y → z ≠ x → Γ1 z = Γ z := fun z hzy hzx => by
      simp [Γ1, upd, hzy, hzx]
    refine {
      depOrd := ⟨upd dep y 0, ?_⟩
      bnd := ?_
      noneEq := ?_
      ownEq := ?_
      borEq := ?_
      borRoot := ?_
      ownDisj := ?_
      mutPath := ?_
      mutBlocksOwn := ?_
      heapBnd := hg.heapBnd
      rcPos := hg.rcPos
      rcEq := ?_
    }
    · intro b tb l hb hl
      have hby : b ≠ y := fun e => by rw [e] at hb; simp [Γ1, upd] at hb; cases hb; simp [MTy.lender?] at hl
      have hbx : b ≠ x := fun e => by rw [e] at hb; simp [Γ1, upd, hxy] at hb
      rw [hΓ1_other b hby hbx] at hb
      obtain ⟨_, _, _, hrl, _, _⟩ := hg.borEq b tb l hb hl
      have hly : l ≠ y := fun e => by rw [e, hny] at hrl; cases hrl
      have hlx : l ≠ x := fun e => hnb b (by simp [hb, hl, e])
      rw [upd_other _ _ hly, upd_other _ _ hby]; exact hdep b tb l hb hl
    · intro z hz
      have hzy : z ≠ y := by omega
      have hzx : z ≠ x := by omega
      rw [hΓ1_other z hzy hzx]; exact hg.bnd z hz
    · intro z hz
      by_cases e1 : z = y
      · rw [e1] at hz; simp [Γ1, upd] at hz
      · by_cases e2 : z = x
        · rw [e2]; simp [s1, R1, upd, hxy]
        · rw [hΓ1_other z e1 e2] at hz; exact (hR1_other z e1 e2).trans (hg.noneEq z hz)
    · intro z ρz hz
      by_cases e1 : z = y
      · rw [e1]; exact ⟨a, by simp [s1, R1, upd]⟩
      · by_cases e2 : z = x
        · rw [e2] at hz; simp [Γ1, upd, hxy] at hz
        · rw [hΓ1_other z e1 e2] at hz
          obtain ⟨az, haz⟩ := hg.ownEq z ρz hz
          exact ⟨az, (hR1_other z e1 e2).trans haz⟩
    · intro b tb l hb hl
      have hby : b ≠ y := fun e => by rw [e] at hb; simp [Γ1, upd] at hb; cases hb; simp [MTy.lender?] at hl
      have hbx : b ≠ x := fun e => by rw [e] at hb; simp [Γ1, upd, hxy] at hb
      rw [hΓ1_other b hby hbx] at hb
      obtain ⟨ab, tl, hrb, hrl, ⟨βl, hβl⟩, ho⟩ := hg.borEq b tb l hb hl
      have hly : l ≠ y := fun e => by rw [e, hny] at hrl; cases hrl
      have hlx : l ≠ x := fun e => hnb b (by simp [hb, hl, e])
      exact ⟨ab, tl, (hR1_other b hby hbx).trans hrb, (hΓ1_other l hly hlx).trans hrl,
        ⟨βl, (hR1_other l hly hlx).trans hβl⟩, ho⟩
    · intro z az βz hz
      by_cases e1 : z = y
      · rw [e1] at hz; simp [s1, R1, upd] at hz; obtain ⟨rfl, rfl⟩ := hz; rw [e1]
        exact ⟨y, ρ, by simp [Γ1, upd], by simp [s1, R1, upd], .refl y⟩
      · have e2 : z ≠ x := fun e => by rw [e] at hz; simp [s1, R1, upd, hxy] at hz
        rw [show s1.R z = R1 z from rfl, hR1_other z e1 e2] at hz
        obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot z az βz hz
        have hrx : r ≠ x := fun er => by
          rw [er] at hrr; rw [hRx] at hrr; cases hrr
          exact e2 (hno_bor_a z βz hz)
        have hry : r ≠ y := fun er => by rw [er, hny] at hr; cases hr
        exact ⟨r, ρr, (hΓ1_other r hry hrx).trans hr, (hR1_other r hry hrx).trans hrr,
          (hrc.upd_remove_noBor hnb e2).upd_fresh (by simp [upd, hxy.symm, hny])⟩
    · intro z1 z2 ρ1 ρ2 az h1 h2 r1 r2
      by_cases e1 : z1 = y
      · rw [e1] at r1; simp [s1, R1, upd] at r1; cases r1
        by_cases e2 : z2 = y
        · exact e1.trans e2.symm
        · have e2x : z2 ≠ x := fun e => by rw [e] at h2; simp [Γ1, upd, hxy] at h2
          rw [show s1.R z2 = R1 z2 from rfl, hR1_other z2 e2 e2x] at r2
          exact absurd (hno_bor_a z2 true r2) e2x
      · have e1x : z1 ≠ x := fun e => by rw [e] at h1; simp [Γ1, upd, hxy] at h1
        by_cases e2 : z2 = y
        · rw [e2] at r2; simp [s1, R1, upd] at r2; cases r2
          rw [show s1.R z1 = R1 z1 from rfl, hR1_other z1 e1 e1x] at r1
          exact absurd (hno_bor_a z1 true r1) e1x
        · have e2x : z2 ≠ x := fun e => by rw [e] at h2; simp [Γ1, upd, hxy] at h2
          rw [hΓ1_other z1 e1 e1x] at h1; rw [show s1.R z1 = R1 z1 from rfl, hR1_other z1 e1 e1x] at r1
          rw [hΓ1_other z2 e2 e2x] at h2; rw [show s1.R z2 = R1 z2 from rfl, hR1_other z2 e2 e2x] at r2
          exact hg.ownDisj z1 z2 ρ1 ρ2 az h1 h2 r1 r2
    · intro z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm
      by_cases e1 : z1 = y
      · rw [e1] at r1; simp [s1, R1, upd] at r1; obtain ⟨rfl, _⟩ := r1
        by_cases e2 : z2 = y
        · rw [e1, e2]; exact Or.inl (.refl y)
        · have e2x : z2 ≠ x := fun e => by rw [e] at r2; simp [s1, R1, upd, hxy] at r2
          rw [show s1.R z2 = R1 z2 from rfl, hR1_other z2 e2 e2x] at r2
          exact absurd (hno_bor_a z2 β2 r2) e2x
      · have e1x : z1 ≠ x := fun e => by rw [e] at r1; simp [s1, R1, upd, hxy] at r1
        rw [show s1.R z1 = R1 z1 from rfl, hR1_other z1 e1 e1x] at r1
        by_cases e2 : z2 = y
        · rw [e2] at r2; simp [s1, R1, upd] at r2; obtain ⟨rfl, _⟩ := r2
          exact absurd (hno_bor_a z1 β1 r1) e1x
        · have e2x : z2 ≠ x := fun e => by rw [e] at r2; simp [s1, R1, upd, hxy] at r2
          rw [show s1.R z2 = R1 z2 from rfl, hR1_other z2 e2 e2x] at r2
          rw [hΓ1_other z1 e1 e1x] at hm
          rcases hg.mutPath z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm with hr | ⟨hr, hne⟩
          · exact Or.inl ((hr.upd_remove_noBor hnb e2x).upd_fresh (by simp [upd, hxy.symm, hny]))
          · exact Or.inr ⟨(hr.upd_remove_noBor hnb e1x).upd_fresh (by simp [upd, hxy.symm, hny]), hne⟩
    · intro z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2
      have h2y : z2 ≠ y := fun e => by rw [e] at h2; simp [Γ1, upd] at h2
      have h2x : z2 ≠ x := fun e => by rw [e] at h2; simp [Γ1, upd, hxy] at h2
      rw [hΓ1_other z2 h2y h2x] at h2
      rw [show s1.R z2 = R1 z2 from rfl, hR1_other z2 h2y h2x] at r2
      by_cases e1 : z1 = y
      · rw [e1] at r1; simp [s1, R1, upd] at r1; cases r1
        exact absurd (hno_bor_a z2 false r2) h2x
      · have h1x : z1 ≠ x := fun e => by rw [e] at h1; simp [Γ1, upd, hxy] at h1
        rw [hΓ1_other z1 e1 h1x] at h1
        rw [show s1.R z1 = R1 z1 from rfl, hR1_other z1 e1 h1x] at r1
        intro hnmb; apply hg.mutBlocksOwn z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2
        intro w ρw hw
        have hwx : w ≠ x := fun e => by rw [e, hox] at hw; cases hw
        have hwy : w ≠ y := fun e => by rw [e, hny] at hw; cases hw
        exact hnmb w ρw ((hΓ1_other w hwy hwx).trans hw)
    · intro az
      change mRcOf s.H az = mOwners N (upd (upd s.R x none) y (some (a, true))) az
      have hRxy : upd s.R x none y = none := by rw [upd_other _ _ hxy.symm]; exact hRy
      by_cases ea : az = a
      · rw [ea, mOwners_upd_inc hy hRxy, mOwners_upd_dec hxlt hRx]
        have := hg.rcEq a
        have hpos : 1 ≤ mOwners N s.R a := owners_pos hxlt hRx
        omega
      · rw [mOwners_upd_eq hy (by simp [hRxy, Ne.symm ea]),
            mOwners_upd_eq hxlt (by rw [hRx]; simp [Ne.symm ea])]
        exact hg.rcEq az
  | @drop _ _ x ρ _ hox hnb hk =>
    obtain ⟨a, hRx⟩ := hg.ownEq x ρ hox
    obtain ⟨c, hc⟩ := hg.live hRx
    have hxlt : x < N := hg.lt_of_some hox
    have hno_bor_a : ∀ z βz, s.R z = some (a, βz) → z = x := fun z βz hz =>
      hg.unique_of_own_noBor hox hnb hRx hz
    have hown1 : mOwners N s.R a = 1 := by
      have hdec := mOwners_upd_dec hxlt hRx
      have hz : mOwners N (upd s.R x none) a = 0 := by
        unfold mOwners owners; rw [List.countP_eq_zero]
        intro y _ hy; simp only [decide_eq_true_eq] at hy
        by_cases e : y = x
        · rw [e, upd_same] at hy; cases hy
        · rw [upd_other _ _ e] at hy; exact e (hno_bor_a y true hy)
      omega
    have hrc1 : c.rc = 1 := by
      have h := hg.rcEq a; rw [hown1] at h; simpa [mRcOf, hc] using h
    let s1 : MSt := { H := upd s.H a none, R := upd s.R x none, next := s.next, out := s.out }
    refine ⟨upd Γ x none, s1, k, by simp [mExec, mRelease, hRx, hc, hrc1, s1], hk, ?_⟩
    obtain ⟨dep, hdep⟩ := hg.depOrd
    refine {
      depOrd := ⟨dep, fun b tb l hb hl => by
        have hbx : b ≠ x := fun e => by rw [e, upd_same] at hb; cases hb
        rw [upd_other _ _ hbx] at hb; exact hdep b tb l hb hl⟩
      bnd := fun z hz => (upd_other _ _ (by omega)).trans (hg.bnd z hz)
      noneEq := fun z hz => by
        dsimp only [s1]
        by_cases e : z = x
        · rw [e]; exact upd_same _ _ _
        · rw [upd_other _ _ e] at hz; exact (upd_other _ _ e).trans (hg.noneEq z hz)
      ownEq := fun z ρz hz => by
        dsimp only [s1]
        have hzx : z ≠ x := fun e => by rw [e, upd_same] at hz; cases hz
        rw [upd_other _ _ hzx] at hz; obtain ⟨az, haz⟩ := hg.ownEq z ρz hz
        exact ⟨az, (upd_other _ _ hzx).trans haz⟩
      borEq := fun b tb l hb hl => by
        dsimp only [s1]
        have hbx : b ≠ x := fun e => by rw [e, upd_same] at hb; cases hb
        rw [upd_other _ _ hbx] at hb
        obtain ⟨ab, tl, hrb, hrl, ⟨βl, hβl⟩, ho⟩ := hg.borEq b tb l hb hl
        have hlx : l ≠ x := fun e => hnb b (by simp [hb, hl, e])
        exact ⟨ab, tl, (upd_other _ _ hbx).trans hrb, (upd_other _ _ hlx).trans hrl,
          ⟨βl, (upd_other _ _ hlx).trans hβl⟩, ho⟩
      borRoot := fun z az βz hz => by
        dsimp only [s1] at hz ⊢
        have hzx : z ≠ x := fun e => by rw [e, upd_same] at hz; cases hz
        rw [upd_other _ _ hzx] at hz
        obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot z az βz hz
        have hrx : r ≠ x := fun e => by
          rw [e] at hrr; rw [hRx] at hrr; cases hrr
          exact hzx (hno_bor_a z βz hz)
        exact ⟨r, ρr, (upd_other _ _ hrx).trans hr, (upd_other _ _ hrx).trans hrr,
          hrc.upd_remove_noBor hnb hzx⟩
      ownDisj := fun z1 z2 ρ1 ρ2 az h1 h2 r1 r2 => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ x := fun e => by rw [e, upd_same] at h1; cases h1
        have e2 : z2 ≠ x := fun e => by rw [e, upd_same] at h2; cases h2
        rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
        exact hg.ownDisj z1 z2 ρ1 ρ2 az h1 h2 r1 r2
      mutPath := fun z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ x := fun e => by rw [e, upd_same] at r1; cases r1
        have e2 : z2 ≠ x := fun e => by rw [e, upd_same] at r2; cases r2
        rw [upd_other _ _ e1] at r1 hm; rw [upd_other _ _ e2] at r2
        rcases hg.mutPath z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm with hr | ⟨hr, hne⟩
        · exact Or.inl (hr.upd_remove_noBor hnb e2)
        · exact Or.inr ⟨hr.upd_remove_noBor hnb e1, hne⟩
      mutBlocksOwn := fun z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2 => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ x := fun e => by rw [e, upd_same] at h1; cases h1
        have e2 : z2 ≠ x := fun e => by rw [e, upd_same] at h2; cases h2
        rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
        intro hnmb; apply hg.mutBlocksOwn z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2
        intro w ρw hw
        have hwx : w ≠ x := fun e => by rw [e, hox] at hw; cases hw
        exact hnmb w ρw ((upd_other _ _ hwx).trans hw)
      heapBnd := fun az haz => by
        change upd s.H a none az = none
        have hne : az ≠ a := fun e => Nat.not_lt_of_ge haz (e ▸ hg.addr_lt hRx)
        rw [upd_other _ _ hne]; exact hg.heapBnd az haz
      rcPos := fun az cz hcz => by
        change upd s.H a none az = some cz at hcz
        have hne : az ≠ a := fun e => by rw [e, upd_same] at hcz; cases hcz
        rw [upd_other _ _ hne] at hcz; exact hg.rcPos az cz hcz
      rcEq := fun az => by
        change mRcOf (upd s.H a none) az = mOwners N (upd s.R x none) az
        by_cases ea : az = a
        · rw [ea]
          have hdec := mOwners_upd_dec hxlt hRx
          simp [mRcOf, upd]; omega
        · rw [mOwners_upd_eq hxlt (by rw [hRx]; simp [Ne.symm ea])]
          simpa [mRcOf, upd, ea] using hg.rcEq az
    }
  | @borrowShr _ _ b x tx ρ _ hb hnb hox hcr ho hk =>
    obtain ⟨dep, hdep⟩ := hg.depOrd
    obtain ⟨a, βx, hRx⟩ := hg.slot_of_canRead hcr
    have hbx : x ≠ b := fun e => by rw [e, hnb] at hox; cases hox
    have hRb : s.R b = none := hg.noneEq b hnb
    let s1 : MSt := { H := s.H, R := upd s.R b (some (a, false)), next := s.next, out := s.out }
    refine ⟨upd Γ b (some (.shr x ρ)), s1, k, by simp [mExec, hRx, s1], hk, ?_⟩
    refine {
      depOrd := ⟨upd dep b (dep x + 1), fun y ty ly hy hly => by
        by_cases e : y = b
        · rw [e, upd_same] at hy; cases hy; simp [MTy.lender?] at hly; subst hly
          rw [e, upd_same, upd_other _ _ hbx]; exact Nat.lt_succ_self _
        · rw [upd_other _ _ e] at hy
          obtain ⟨_, _, _, hrl, _, _⟩ := hg.borEq y ty ly hy hly
          have hlb : ly ≠ b := fun el => by rw [el, hnb] at hrl; cases hrl
          rw [upd_other _ _ hlb, upd_other _ _ e]; exact hdep y ty ly hy hly⟩
      bnd := fun z hz => (upd_other _ _ (by omega)).trans (hg.bnd z hz)
      noneEq := fun z hz => by
        dsimp only [s1]
        by_cases e : z = b
        · rw [e, upd_same] at hz; cases hz
        · rw [upd_other _ _ e] at hz; exact (upd_other _ _ e).trans (hg.noneEq z hz)
      ownEq := fun z ρz hz => by
        dsimp only [s1]
        have hzb : z ≠ b := fun e => by rw [e, upd_same] at hz; cases hz
        rw [upd_other _ _ hzb] at hz; obtain ⟨az, haz⟩ := hg.ownEq z ρz hz
        exact ⟨az, (upd_other _ _ hzb).trans haz⟩
      borEq := fun y ty ly hy hly => by
        dsimp only [s1]
        by_cases e : y = b
        · rw [e, upd_same] at hy; cases hy; simp [MTy.lender?] at hly; subst hly
          exact ⟨a, tx, by rw [e, upd_same], (upd_other _ _ hbx).trans hox,
            ⟨βx, (upd_other _ _ hbx).trans hRx⟩, ho⟩
        · rw [upd_other _ _ e] at hy
          obtain ⟨ay, tl, hry, hrl, ⟨βl, hβl⟩, hoy⟩ := hg.borEq y ty ly hy hly
          have hlb : ly ≠ b := fun el => by rw [el, hnb] at hrl; cases hrl
          exact ⟨ay, tl, (upd_other _ _ e).trans hry, (upd_other _ _ hlb).trans hrl,
            ⟨βl, (upd_other _ _ hlb).trans hβl⟩, hoy⟩
      borRoot := fun z az βz hz => by
        dsimp only [s1] at hz ⊢
        by_cases e : z = b
        · rw [e, upd_same] at hz; obtain ⟨rfl, rfl⟩ := hz
          obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot x a βx hRx
          have hrb : r ≠ b := fun er => by rw [er, hnb] at hr; cases hr
          exact ⟨r, ρr, (upd_other _ _ hrb).trans hr, (upd_other _ _ hrb).trans hrr,
            .step (by rw [e, upd_same]) rfl (hrc.upd_fresh hnb)⟩
        · rw [upd_other _ _ e] at hz
          obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot z az βz hz
          have hrb : r ≠ b := fun er => by rw [er, hnb] at hr; cases hr
          exact ⟨r, ρr, (upd_other _ _ hrb).trans hr, (upd_other _ _ hrb).trans hrr, hrc.upd_fresh hnb⟩
      ownDisj := fun z1 z2 ρ1 ρ2 az h1 h2 r1 r2 => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at h1; cases h1
        have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at h2; cases h2
        rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
        exact hg.ownDisj z1 z2 ρ1 ρ2 az h1 h2 r1 r2
      mutPath := fun z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ b := fun e => by rw [e] at hm; rcases hm with ⟨_, h⟩ | ⟨_, _, h⟩ <;> simp [upd] at h
        rw [upd_other _ _ e1] at r1 hm
        by_cases e2 : z2 = b
        · rw [e2, upd_same] at r2; obtain ⟨rfl, _⟩ := r2
          rcases hg.mutPath z1 x a ⟨β1, r1⟩ ⟨βx, hRx⟩ hm with hr | ⟨hr, hne⟩
          · exact Or.inl (.step (by rw [e2, upd_same]) rfl (hr.upd_fresh hnb))
          · exfalso
            cases tx with
            | own ρx =>
              rcases hm with ⟨ρ1, h1⟩ | ⟨l1, ρ1, h1⟩
              · exact hne (hr.eq_of_own_left h1)
              · obtain ⟨a1, _, ha1, _, _, _⟩ := hg.borEq z1 (.excl l1 ρ1) l1 h1 rfl
                obtain ⟨ax, hax⟩ := hg.ownEq x ρx hox
                have ha1' : a1 = a := by rw [ha1] at r1; cases r1; rfl
                have hax' : ax = a := by rw [hax] at hRx; cases hRx; rfl
                exact hg.mutBlocksOwn x z1 a ρx l1 ρ1 hox h1 (hax' ▸ hax) (ha1' ▸ ha1)
                  (by simpa [CanRead, hox] using hcr)
            | shr _ _ => exact hr.not_noBor_of_ne hne (by simpa [CanRead, hox] using hcr)
            | excl _ _ => exact hr.not_noBor_of_ne hne (by simpa [CanRead, hox] using hcr)
        · rw [upd_other _ _ e2] at r2
          rcases hg.mutPath z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm with hr | ⟨hr, hne⟩
          · exact Or.inl (hr.upd_fresh hnb)
          · exact Or.inr ⟨hr.upd_fresh hnb, hne⟩
      mutBlocksOwn := fun z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2 => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at h1; cases h1
        have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at h2; cases h2
        rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
        intro hnmb; apply hg.mutBlocksOwn z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2
        intro w ρw hw
        have hwb : w ≠ b := fun e => by rw [e, hnb] at hw; cases hw
        exact hnmb w ρw ((upd_other _ _ hwb).trans hw)
      heapBnd := hg.heapBnd
      rcPos := hg.rcPos
      rcEq := fun az => by change mRcOf s.H az = mOwners N (upd s.R b (some (a, false))) az; rw [mOwners_upd_eq hb (by simp [hRb])]; exact hg.rcEq az
    }
  | @borrowMut _ _ m x tx ρ _ hm hnm hox hcw ho hk =>
    obtain ⟨dep, hdep⟩ := hg.depOrd
    obtain ⟨a, βx, hRx⟩ := hg.slot_of_canRead hcw.canRead
    have hmx : x ≠ m := fun e => by rw [e, hnm] at hox; cases hox
    have hRm : s.R m = none := hg.noneEq m hnm
    have hxm : (∃ ρx, Γ x = some (.own ρx)) ∨ (∃ lx ρx, Γ x = some (.excl lx ρx)) := by
      cases tx with
      | own ρx => exact Or.inl ⟨ρx, hox⟩
      | shr _ _ => unfold CanWrite at hcw; rw [hox] at hcw; exact hcw.elim
      | excl lx ρx => exact Or.inr ⟨lx, ρx, hox⟩
    let s1 : MSt := { H := s.H, R := upd s.R m (some (a, false)), next := s.next, out := s.out }
    refine ⟨upd Γ m (some (.excl x ρ)), s1, k, by simp [mExec, hRx, s1], hk, ?_⟩
    refine {
      depOrd := ⟨upd dep m (dep x + 1), fun y ty ly hy hly => by
        by_cases e : y = m
        · rw [e, upd_same] at hy; cases hy; simp [MTy.lender?] at hly; subst hly
          rw [e, upd_same, upd_other _ _ hmx]; exact Nat.lt_succ_self _
        · rw [upd_other _ _ e] at hy
          obtain ⟨_, _, _, hrl, _, _⟩ := hg.borEq y ty ly hy hly
          have hlm : ly ≠ m := fun el => by rw [el, hnm] at hrl; cases hrl
          rw [upd_other _ _ hlm, upd_other _ _ e]; exact hdep y ty ly hy hly⟩
      bnd := fun z hz => (upd_other _ _ (by omega)).trans (hg.bnd z hz)
      noneEq := fun z hz => by
        dsimp only [s1]
        by_cases e : z = m
        · rw [e, upd_same] at hz; cases hz
        · rw [upd_other _ _ e] at hz; exact (upd_other _ _ e).trans (hg.noneEq z hz)
      ownEq := fun z ρz hz => by
        dsimp only [s1]
        have hzm : z ≠ m := fun e => by rw [e, upd_same] at hz; cases hz
        rw [upd_other _ _ hzm] at hz; obtain ⟨az, haz⟩ := hg.ownEq z ρz hz
        exact ⟨az, (upd_other _ _ hzm).trans haz⟩
      borEq := fun y ty ly hy hly => by
        dsimp only [s1]
        by_cases e : y = m
        · rw [e, upd_same] at hy; cases hy; simp [MTy.lender?] at hly; subst hly
          exact ⟨a, tx, by rw [e, upd_same], (upd_other _ _ hmx).trans hox,
            ⟨βx, (upd_other _ _ hmx).trans hRx⟩, ho⟩
        · rw [upd_other _ _ e] at hy
          obtain ⟨ay, tl, hry, hrl, ⟨βl, hβl⟩, hoy⟩ := hg.borEq y ty ly hy hly
          have hlm : ly ≠ m := fun el => by rw [el, hnm] at hrl; cases hrl
          exact ⟨ay, tl, (upd_other _ _ e).trans hry, (upd_other _ _ hlm).trans hrl,
            ⟨βl, (upd_other _ _ hlm).trans hβl⟩, hoy⟩
      borRoot := fun z az βz hz => by
        dsimp only [s1] at hz ⊢
        by_cases e : z = m
        · rw [e, upd_same] at hz; obtain ⟨rfl, rfl⟩ := hz
          obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot x a βx hRx
          have hrm : r ≠ m := fun er => by rw [er, hnm] at hr; cases hr
          exact ⟨r, ρr, (upd_other _ _ hrm).trans hr, (upd_other _ _ hrm).trans hrr,
            .step (by rw [e, upd_same]) rfl (hrc.upd_fresh hnm)⟩
        · rw [upd_other _ _ e] at hz
          obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot z az βz hz
          have hrm : r ≠ m := fun er => by rw [er, hnm] at hr; cases hr
          exact ⟨r, ρr, (upd_other _ _ hrm).trans hr, (upd_other _ _ hrm).trans hrr, hrc.upd_fresh hnm⟩
      ownDisj := fun z1 z2 ρ1 ρ2 az h1 h2 r1 r2 => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ m := fun e => by rw [e, upd_same] at h1; cases h1
        have e2 : z2 ≠ m := fun e => by rw [e, upd_same] at h2; cases h2
        rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
        exact hg.ownDisj z1 z2 ρ1 ρ2 az h1 h2 r1 r2
      mutPath := fun z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hmz => by
        dsimp only [s1] at r1 r2
        by_cases e1 : z1 = m
        · rw [e1, upd_same] at r1; obtain ⟨rfl, _⟩ := r1
          by_cases e2 : z2 = m
          · rw [e1, e2]; exact Or.inl (.refl m)
          · rw [upd_other _ _ e2] at r2
            rcases hg.mutPath x z2 a ⟨βx, hRx⟩ ⟨β2, r2⟩ hxm with hr | ⟨hr, _⟩
            · have he : z2 = x := hr.eq_of_noBor hcw.noBor
              rw [e1, he]; exact Or.inr ⟨.step (upd_same _ _ _) rfl (.refl x), hmx.symm⟩
            · exact Or.inr ⟨.step (by rw [e1, upd_same]) rfl (hr.upd_fresh hnm), fun e => e2 (e.symm.trans e1)⟩
        · rw [upd_other _ _ e1] at r1 hmz
          by_cases e2 : z2 = m
          · rw [e2, upd_same] at r2; obtain ⟨rfl, _⟩ := r2
            rcases hg.mutPath z1 x a ⟨β1, r1⟩ ⟨βx, hRx⟩ hmz with hr | ⟨hr, hne⟩
            · exact Or.inl (.step (by rw [e2, upd_same]) rfl (hr.upd_fresh hnm))
            · rcases hg.mutPath x z1 a ⟨βx, hRx⟩ ⟨β1, r1⟩ hxm with hrx | ⟨hrx, _⟩
              · exact absurd (hrx.eq_of_noBor hcw.noBor) hne
              · exact absurd (Reach.antisymm hdep hrx hr) (Ne.symm hne)
          · rw [upd_other _ _ e2] at r2
            rcases hg.mutPath z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hmz with hr | ⟨hr, hne⟩
            · exact Or.inl (hr.upd_fresh hnm)
            · exact Or.inr ⟨hr.upd_fresh hnm, hne⟩
      mutBlocksOwn := fun z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2 => by
        dsimp only [s1] at r1 r2
        have e1 : z1 ≠ m := fun e => by rw [e, upd_same] at h1; cases h1
        rw [upd_other _ _ e1] at h1 r1
        by_cases e2 : z2 = m
        · rw [e2, upd_same] at h2 r2; obtain ⟨rfl, _⟩ := r2; cases h2
          rcases hxm with ⟨ρx, hox'⟩ | ⟨lx, ρx, hmx'⟩
          · obtain ⟨ax, hax⟩ := hg.ownEq x ρx hox'
            have hax' : ax = a := by rw [hax] at hRx; cases hRx; rfl
            have hx1 : x = z1 := hg.ownDisj x z1 ρx ρ1 a hox' h1 (hax' ▸ hax) r1
            rw [← hx1]; intro hnmb; exact hnmb m ρ (upd_same _ _ _)
          · obtain ⟨ax, _, hax, _, _, _⟩ := hg.borEq x (.excl lx ρx) lx hmx' rfl
            have hax' : ax = a := by rw [hax] at hRx; cases hRx; rfl
            intro hnmb; apply hg.mutBlocksOwn z1 x a ρ1 lx ρx h1 hmx' r1 (hax' ▸ hax)
            intro w ρw hw
            have hwm : w ≠ m := fun e => by rw [e, hnm] at hw; cases hw
            exact hnmb w ρw ((upd_other _ _ hwm).trans hw)
        · rw [upd_other _ _ e2] at h2 r2
          intro hnmb; apply hg.mutBlocksOwn z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2
          intro w ρw hw
          have hwm : w ≠ m := fun e => by rw [e, hnm] at hw; cases hw
          exact hnmb w ρw ((upd_other _ _ hwm).trans hw)
      heapBnd := hg.heapBnd
      rcPos := hg.rcPos
      rcEq := fun az => by change mRcOf s.H az = mOwners N (upd s.R m (some (a, false))) az; rw [mOwners_upd_eq hm (by simp [hRm])]; exact hg.rcEq az
    }
  | @endb _ _ b tb _ hb hl hnb hk =>
    have hblt : b < N := hg.lt_of_some hb
    cases tb with
    | own _ => simp [MTy.lender?] at hl
    | shr l ρb =>
      obtain ⟨ab, _, hRb, _, _, _⟩ := hg.borEq b (.shr l ρb) l hb rfl
      let s1 : MSt := { H := s.H, R := upd s.R b none, next := s.next, out := s.out }
      refine ⟨upd Γ b none, s1, k, by simp [mExec, hRb, s1], hk, ?_⟩
      obtain ⟨dep, hdep⟩ := hg.depOrd
      refine {
        depOrd := ⟨dep, fun y ty ly hy hly => by
          have hyb : y ≠ b := fun e => by rw [e, upd_same] at hy; cases hy
          rw [upd_other _ _ hyb] at hy; exact hdep y ty ly hy hly⟩
        bnd := fun z hz => (upd_other _ _ (by omega)).trans (hg.bnd z hz)
        noneEq := fun z hz => by
          dsimp only [s1]
          by_cases e : z = b
          · rw [e]; exact upd_same _ _ _
          · rw [upd_other _ _ e] at hz; exact (upd_other _ _ e).trans (hg.noneEq z hz)
        ownEq := fun z ρz hz => by
          dsimp only [s1]
          have hzb : z ≠ b := fun e => by rw [e, upd_same] at hz; cases hz
          rw [upd_other _ _ hzb] at hz; obtain ⟨az, haz⟩ := hg.ownEq z ρz hz
          exact ⟨az, (upd_other _ _ hzb).trans haz⟩
        borEq := fun y ty ly hy hly => by
          dsimp only [s1]
          have hyb : y ≠ b := fun e => by rw [e, upd_same] at hy; cases hy
          rw [upd_other _ _ hyb] at hy
          obtain ⟨ay, tl, hry, hrl, ⟨βl, hβl⟩, hoy⟩ := hg.borEq y ty ly hy hly
          have hlb : ly ≠ b := fun el => hnb y (by simp [hy, hly, el])
          exact ⟨ay, tl, (upd_other _ _ hyb).trans hry, (upd_other _ _ hlb).trans hrl,
            ⟨βl, (upd_other _ _ hlb).trans hβl⟩, hoy⟩
        borRoot := fun z az βz hz => by
          dsimp only [s1] at hz ⊢
          have hzb : z ≠ b := fun e => by rw [e, upd_same] at hz; cases hz
          rw [upd_other _ _ hzb] at hz
          obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot z az βz hz
          have hrb : r ≠ b := fun e => by rw [e, hb] at hr; cases hr
          exact ⟨r, ρr, (upd_other _ _ hrb).trans hr, (upd_other _ _ hrb).trans hrr,
            hrc.upd_remove_noBor hnb hzb⟩
        ownDisj := fun z1 z2 ρ1 ρ2 az h1 h2 r1 r2 => by
          dsimp only [s1] at r1 r2
          have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at h1; cases h1
          have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at h2; cases h2
          rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
          exact hg.ownDisj z1 z2 ρ1 ρ2 az h1 h2 r1 r2
        mutPath := fun z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm => by
          dsimp only [s1] at r1 r2
          have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at r1; cases r1
          have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at r2; cases r2
          rw [upd_other _ _ e1] at r1 hm; rw [upd_other _ _ e2] at r2
          rcases hg.mutPath z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm with hr | ⟨hr, hne⟩
          · exact Or.inl (hr.upd_remove_noBor hnb e2)
          · exact Or.inr ⟨hr.upd_remove_noBor hnb e1, hne⟩
        mutBlocksOwn := fun z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2 => by
          dsimp only [s1] at r1 r2
          have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at h1; cases h1
          have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at h2; cases h2
          rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
          intro hnmb; apply hg.mutBlocksOwn z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2
          intro w ρw hw
          have hwb : w ≠ b := fun e => by rw [e, hb] at hw; cases hw
          exact hnmb w ρw ((upd_other _ _ hwb).trans hw)
        heapBnd := hg.heapBnd
        rcPos := hg.rcPos
        rcEq := fun az => by change mRcOf s.H az = mOwners N (upd s.R b none) az; rw [mOwners_upd_eq hblt (by simp [hRb])]; exact hg.rcEq az
      }
    | excl l ρb =>
      obtain ⟨ab, _, hRb, _, _, _⟩ := hg.borEq b (.excl l ρb) l hb rfl
      let s1 : MSt := { H := s.H, R := upd s.R b none, next := s.next, out := s.out }
      refine ⟨upd Γ b none, s1, k, by simp [mExec, hRb, s1], hk, ?_⟩
      obtain ⟨dep, hdep⟩ := hg.depOrd
      refine {
        depOrd := ⟨dep, fun y ty ly hy hly => by
          have hyb : y ≠ b := fun e => by rw [e, upd_same] at hy; cases hy
          rw [upd_other _ _ hyb] at hy; exact hdep y ty ly hy hly⟩
        bnd := fun z hz => (upd_other _ _ (by omega)).trans (hg.bnd z hz)
        noneEq := fun z hz => by
          dsimp only [s1]
          by_cases e : z = b
          · rw [e]; exact upd_same _ _ _
          · rw [upd_other _ _ e] at hz; exact (upd_other _ _ e).trans (hg.noneEq z hz)
        ownEq := fun z ρz hz => by
          dsimp only [s1]
          have hzb : z ≠ b := fun e => by rw [e, upd_same] at hz; cases hz
          rw [upd_other _ _ hzb] at hz; obtain ⟨az, haz⟩ := hg.ownEq z ρz hz
          exact ⟨az, (upd_other _ _ hzb).trans haz⟩
        borEq := fun y ty ly hy hly => by
          dsimp only [s1]
          have hyb : y ≠ b := fun e => by rw [e, upd_same] at hy; cases hy
          rw [upd_other _ _ hyb] at hy
          obtain ⟨ay, tl, hry, hrl, ⟨βl, hβl⟩, hoy⟩ := hg.borEq y ty ly hy hly
          have hlb : ly ≠ b := fun el => hnb y (by simp [hy, hly, el])
          exact ⟨ay, tl, (upd_other _ _ hyb).trans hry, (upd_other _ _ hlb).trans hrl,
            ⟨βl, (upd_other _ _ hlb).trans hβl⟩, hoy⟩
        borRoot := fun z az βz hz => by
          dsimp only [s1] at hz ⊢
          have hzb : z ≠ b := fun e => by rw [e, upd_same] at hz; cases hz
          rw [upd_other _ _ hzb] at hz
          obtain ⟨r, ρr, hr, hrr, hrc⟩ := hg.borRoot z az βz hz
          have hrb : r ≠ b := fun e => by rw [e, hb] at hr; cases hr
          exact ⟨r, ρr, (upd_other _ _ hrb).trans hr, (upd_other _ _ hrb).trans hrr,
            hrc.upd_remove_noBor hnb hzb⟩
        ownDisj := fun z1 z2 ρ1 ρ2 az h1 h2 r1 r2 => by
          dsimp only [s1] at r1 r2
          have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at h1; cases h1
          have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at h2; cases h2
          rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
          exact hg.ownDisj z1 z2 ρ1 ρ2 az h1 h2 r1 r2
        mutPath := fun z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm => by
          dsimp only [s1] at r1 r2
          have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at r1; cases r1
          have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at r2; cases r2
          rw [upd_other _ _ e1] at r1 hm; rw [upd_other _ _ e2] at r2
          rcases hg.mutPath z1 z2 az ⟨β1, r1⟩ ⟨β2, r2⟩ hm with hr | ⟨hr, hne⟩
          · exact Or.inl (hr.upd_remove_noBor hnb e2)
          · exact Or.inr ⟨hr.upd_remove_noBor hnb e1, hne⟩
        mutBlocksOwn := fun z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2 => by
          dsimp only [s1] at r1 r2
          have e1 : z1 ≠ b := fun e => by rw [e, upd_same] at h1; cases h1
          have e2 : z2 ≠ b := fun e => by rw [e, upd_same] at h2; cases h2
          rw [upd_other _ _ e1] at h1 r1; rw [upd_other _ _ e2] at h2 r2
          intro hnmb; apply hg.mutBlocksOwn z1 z2 az ρ1 ly2 ρ2 h1 h2 r1 r2
          intro w ρw hw
          by_cases hwb : w = b
          · rw [hwb] at hw; rw [hb] at hw; cases hw
            obtain ⟨ab', _, hab', _, ⟨βl, hβl⟩, _⟩ := hg.borEq b (.excl l ρb) l hb rfl
            have hab_eq : ab' = az := by rw [hβl] at r1; cases r1; rfl
            rcases hg.mutPath b z2 az ⟨false, hab_eq ▸ hab'⟩ ⟨false, r2⟩ (Or.inr ⟨l, ρb, hb⟩) with hr | ⟨hr, _⟩
            · exact absurd (hr.eq_of_noBor hnb) e2
            · rcases hr.of_step_own hb rfl h1 with rfl | rfl
              · exact e2 rfl
              · rw [h1] at h2; cases h2
          · exact hnmb w ρw ((upd_other _ _ hwb).trans hw)
        heapBnd := hg.heapBnd
        rcPos := hg.rcPos
        rcEq := fun az => by change mRcOf s.H az = mOwners N (upd s.R b none) az; rw [mOwners_upd_eq hblt (by simp [hRb])]; exact hg.rcEq az
      }
  | @read _ _ x _ hcr hk =>
    obtain ⟨a, β, hRx⟩ := hg.slot_of_canRead hcr
    obtain ⟨c, hc⟩ := hg.live hRx
    exact ⟨Γ, { s with out := c.val :: s.out }, k, by simp [mExec, hRx, hc], hk,
      { depOrd := hg.depOrd, bnd := hg.bnd, noneEq := hg.noneEq, ownEq := hg.ownEq,
        borEq := hg.borEq, borRoot := hg.borRoot, ownDisj := hg.ownDisj,
        mutPath := hg.mutPath, mutBlocksOwn := hg.mutBlocksOwn,
        heapBnd := hg.heapBnd, rcPos := hg.rcPos, rcEq := hg.rcEq }⟩
  | @write _ _ x n _ hcw hk =>
    obtain ⟨a, β, hRx⟩ := hg.slot_of_canRead hcw.canRead
    obtain ⟨c, hc⟩ := hg.live hRx
    let s1 : MSt := { H := upd s.H a (some { c with val := n }), R := s.R, next := s.next, out := s.out }
    refine ⟨Γ, s1, k, by simp [mExec, hRx, hc, s1], hk,
      { depOrd := hg.depOrd, bnd := hg.bnd, noneEq := hg.noneEq, ownEq := hg.ownEq,
        borEq := hg.borEq, borRoot := hg.borRoot, ownDisj := hg.ownDisj,
        mutPath := hg.mutPath, mutBlocksOwn := hg.mutBlocksOwn,
        heapBnd := ?_, rcPos := ?_, rcEq := ?_ }⟩
    · intro az haz
      change s.next ≤ az at haz
      change upd s.H a (some { c with val := n }) az = none
      have hne : az ≠ a := fun e => Nat.not_lt_of_ge haz (e ▸ hg.addr_lt hRx)
      rw [upd_other _ _ hne]; exact hg.heapBnd az haz
    · intro az cz hcz
      change upd s.H a (some { c with val := n }) az = some cz at hcz
      by_cases ea : az = a
      · rw [ea, upd_same] at hcz; cases hcz; exact hg.rcPos a c hc
      · rw [upd_other _ _ ea] at hcz; exact hg.rcPos az cz hcz
    · intro az
      change mRcOf (upd s.H a (some { c with val := n })) az = mOwners N s.R az
      by_cases ea : az = a
      · rw [ea]; simpa [mRcOf, upd, hc] using hg.rcEq a
      · simpa [mRcOf, upd, ea] using hg.rcEq az
  | @ite _ _ _ x s1 s2 _ hcr h1 h2 hk =>
    obtain ⟨a, β, hRx⟩ := hg.slot_of_canRead hcr
    obtain ⟨c, hc⟩ := hg.live hRx
    by_cases hv : c.val ≠ 0
    · exact ⟨Γ, s, s1 ++ k, by simp [mExec, hRx, hc, hv], MWT.append h1 hk, hg⟩
    · exact ⟨Γ, s, s2 ++ k, by simp [mExec, hRx, hc, hv], MWT.append h2 hk, hg⟩

theorem mwt_stepN {N : Nat} : ∀ (n : Nat) {Γ Γ' : MCtx} {s : MSt} {k : List MStmt},
    MWT N Γ k Γ' → GoodSt N Γ s →
    ∃ Γ1 s1 k1, mStepN n (.run s k) = .run s1 k1 ∧ MWT N Γ1 k1 Γ' ∧ GoodSt N Γ1 s1
  | 0, Γ, _, s, k, hw, hg => ⟨Γ, s, k, rfl, hw, hg⟩
  | n + 1, Γ, Γ', s, k, hw, hg => by
    cases k with
    | nil => exact mwt_stepN n hw hg
    | cons i k' =>
      obtain ⟨Γ1, s1, k1, hs, hw1, hg1⟩ := mwt_step hw hg
      change ∃ Γ2 s2 k2, mStepN n (mExec s i k') = .run s2 k2 ∧ MWT N Γ2 k2 Γ' ∧ GoodSt N Γ2 s2
      rw [hs]
      exact mwt_stepN n hw1 hg1

/-! ## Main theorems for `mut ref` & regions -/

/-- **INV-1 / THM-1 for `mut ref`:** a well-typed program never reaches `MConf.err`. -/
theorem mut_no_memory_error {N : Nat} {Γf : MCtx} {P : List MStmt}
    (hP : MWT N MCtx.empty P Γf) (n : Nat) :
    mStepN n (MConf.init P) ≠ MConf.err := by
  obtain ⟨_, _, _, hs, _, _⟩ := mwt_stepN n hP (good_init N)
  change mStepN n (.run MSt.init P) ≠ MConf.err
  rw [hs]; intro h; cases h

/-- **Refcount invariant for `mut ref`.** -/
theorem mut_rc_invariant {N : Nat} {Γf : MCtx} {P : List MStmt}
    (hP : MWT N MCtx.empty P Γf) (n : Nat) {s : MSt} {k : List MStmt}
    (hr : mStepN n (MConf.init P) = .run s k) :
    (∀ a c, s.H a = some c → c.rc = mOwners N s.R a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) := by
  obtain ⟨_, _, _, hs, _, hg⟩ := mwt_stepN n hP (good_init N)
  change mStepN n (.run MSt.init P) = .run s k at hr
  rw [hr] at hs; cases hs
  exact ⟨fun a c hc => ⟨by have := hg.rcEq a; simpa [mRcOf, hc] using this, hg.rcPos a c hc⟩,
    fun _ _ _ hx => hg.live hx⟩

/-- **Aliasing XOR Mutability for `mut ref`:** in every reachable state, whenever
    `x` has `CanWrite Γ x` on cell `a`, no other readable variable `y ≠ x` aliases `a`. -/
theorem mut_exclusive {N : Nat} {Γf : MCtx} {P : List MStmt}
    (hP : MWT N MCtx.empty P Γf) (n : Nat) :
    ∃ Γ s k, mStepN n (MConf.init P) = .run s k ∧ MWT N Γ k Γf ∧
      ∀ x a, CanWrite Γ x → (∃ β, s.R x = some (a, β)) →
        ∀ y, y ≠ x → CanRead Γ y → ∀ βy, s.R y ≠ some (a, βy) := by
  obtain ⟨Γ, s, k, hs, hw, hg⟩ := mwt_stepN n hP (good_init N)
  exact ⟨Γ, s, k, hs, hw, fun _ _ hcw hx => hg.exclusive hcw hx⟩

/-- **Region / outlives invariant:** every live borrow's lender is live, holds
    the same address, and outlives the borrow's region. -/
theorem mut_region_outlives {N : Nat} {Γf : MCtx} {P : List MStmt}
    (hP : MWT N MCtx.empty P Γf) (n : Nat) :
    ∃ (Γ : MCtx) (s : MSt) (k : List MStmt), mStepN n (MConf.init P) = .run s k ∧
      ∀ b t l, Γ b = some t → t.lender? = some l →
        ∃ a tl, s.R b = some (a, false) ∧ Γ l = some tl ∧
          (∃ β, s.R l = some (a, β)) ∧ Outlives tl.region t.region := by
  obtain ⟨Γ, s, k, hs, _, hg⟩ := mwt_stepN n hP (good_init N)
  exact ⟨Γ, s, k, hs, hg.borEq⟩

/-! ## Positive examples and negative rejections -/

/-- Allocate `0` in region 0, mut-borrow `1 := &mut 0` in region 1, write `42` through `1`,
    end `1`, read `0`, drop `0`. -/
def mutWriteProg : List MStmt :=
  [ .alloc 0 1 0, .borrowMut 1 0 1, .write 1 42, .endb 1, .read 0, .drop 0 ]

macro "mctx" : tactic => `(tactic| (
  try (intro y; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?])))

theorem mutWriteProg_wt : MWT 4 MCtx.empty mutWriteProg MCtx.empty := by
  unfold mutWriteProg
  refine .alloc (by decide) rfl ?_
  refine .borrowMut (t := .own 0) (by decide) (by simp [upd, MCtx.empty]) (by simp [upd])
    (by simp only [CanWrite, upd_same]; intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy)
    (Nat.le_succ 0) ?_
  refine .write (by simp only [CanWrite, upd_same]; intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy) ?_
  refine .endb (t := .excl 0 1) (by simp [upd]) rfl
    (by intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy) ?_
  refine .read (by simp only [CanRead, upd]; intro y ρ hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty] at hy) ?_
  refine .drop (ρ := 0) (by simp [upd])
    (by intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy) ?_
  have fin : ∀ Γ : MCtx, Γ = MCtx.empty → MWT 4 Γ [] MCtx.empty := fun Γ e => e ▸ .nil
  apply fin; funext y; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty]

example : (match mStepN 10 (MConf.init mutWriteProg) with
    | .run s [] => (s.out, s.H 0)
    | _ => ([], some ⟨0, 0⟩)) = ([42], none) := rfl

/-- Reborrow chain: `1 := &mut 0`, `2 := &mut 1`, write `9` through `2`, end `2`,
    end `1`, read `0`, drop `0`. -/
def mutReborrowProg : List MStmt :=
  [ .alloc 0 1 0, .borrowMut 1 0 1, .borrowMut 2 1 2, .write 2 9,
    .endb 2, .endb 1, .read 0, .drop 0 ]

theorem mutReborrowProg_wt : MWT 4 MCtx.empty mutReborrowProg MCtx.empty := by
  unfold mutReborrowProg
  refine .alloc (by decide) rfl ?_
  refine .borrowMut (t := .own 0) (by decide) (by simp [upd, MCtx.empty]) (by simp [upd])
    (by simp only [CanWrite, upd_same]; intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy)
    (by simp [Outlives, MTy.region]) ?_
  refine .borrowMut (t := .excl 0 1) (by decide) (by simp [upd, MCtx.empty]) (by simp [upd])
    (by simp only [CanWrite, upd_same]; intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy)
    (by simp [Outlives, MTy.region]) ?_
  refine .write (by simp only [CanWrite, upd_same]; intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy) ?_
  refine .endb (t := .excl 1 2) (by simp [upd]) rfl
    (by intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy) ?_
  refine .endb (t := .excl 0 1) (by simp [upd]) rfl
    (by intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy) ?_
  refine .read (by simp only [CanRead, upd]; intro y ρ hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty] at hy) ?_
  refine .drop (ρ := 0) (by simp [upd])
    (by intro y hy; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty, MTy.lender?] at hy) ?_
  have fin : ∀ Γ : MCtx, Γ = MCtx.empty → MWT 4 Γ [] MCtx.empty := fun Γ e => e ▸ .nil
  apply fin; funext y; match y with | 0 | 1 | 2 | _ + 3 => simp [upd, MCtx.empty]

example : (match mStepN 12 (MConf.init mutReborrowProg) with
    | .run s [] => (s.out, s.H 0)
    | _ => ([], some ⟨0, 0⟩)) = ([9], none) := rfl

-- Negative rejections:

/-- Double `&mut` rejected. -/
example (N : Nat) (Γf : MCtx) :
    ¬ MWT N MCtx.empty [.alloc 0 1 0, .borrowMut 1 0 1, .borrowMut 2 0 1] Γf := by
  intro h; cases h with | alloc _ _ h => cases h with | borrowMut _ _ _ _ _ h =>
  cases h with | borrowMut _ _ _ hcw _ _ => exact hcw.noBor 1 (by simp [upd, MTy.lender?])

/-- Simultaneous `&` and `&mut` rejected. -/
example (N : Nat) (Γf : MCtx) :
    ¬ MWT N MCtx.empty [.alloc 0 1 0, .borrowShr 1 0 1, .borrowMut 2 0 1] Γf := by
  intro h; cases h with | alloc _ _ h => cases h with | borrowShr _ _ _ _ _ h =>
  cases h with | borrowMut _ _ _ hcw _ _ => exact hcw.noBor 1 (by simp [upd, MTy.lender?])

/-- Write through a shared borrow rejected. -/
example (N : Nat) (Γf : MCtx) :
    ¬ MWT N MCtx.empty [.alloc 0 1 0, .borrowShr 1 0 1, .write 1 9] Γf := by
  intro h; cases h with | alloc _ _ h => cases h with | borrowShr _ _ _ _ _ h =>
  cases h with | write hcw _ => simp [CanWrite, upd] at hcw

/-- Write to lender while `&mut` is active rejected. -/
example (N : Nat) (Γf : MCtx) :
    ¬ MWT N MCtx.empty [.alloc 0 1 0, .borrowMut 1 0 1, .write 0 9] Γf := by
  intro h; cases h with | alloc _ _ h => cases h with | borrowMut _ _ _ _ _ h =>
  cases h with | write hcw _ => exact hcw.noBor 1 (by simp [upd, MTy.lender?])

/-- Drop while `&mut` is active rejected. -/
example (N : Nat) (Γf : MCtx) :
    ¬ MWT N MCtx.empty [.alloc 0 1 0, .borrowMut 1 0 1, .drop 0] Γf := by
  intro h; cases h with | alloc _ _ h => cases h with | borrowMut _ _ _ _ _ h =>
  cases h with | drop _ hnb _ => exact hnb 1 (by simp [upd, MTy.lender?])

/-- Ending a reborrowed `&mut` before its reborrow ends rejected. -/
example (N : Nat) (Γf : MCtx) :
    ¬ MWT N MCtx.empty [.alloc 0 1 0, .borrowMut 1 0 1, .borrowMut 2 1 2, .endb 1] Γf := by
  intro h; cases h with | alloc _ _ h => cases h with | borrowMut _ _ _ _ _ h =>
  cases h with | borrowMut _ _ _ _ _ h =>
  cases h with | endb _ _ hnb _ => exact hnb 2 (by simp [upd, MTy.lender?])

/-- Region escape rejected: borrow in outer region 0 cannot borrow lender in inner region 1. -/
example (N : Nat) (Γf : MCtx) :
    ¬ MWT N MCtx.empty [.alloc 0 1 1, .borrowMut 1 0 0] Γf := by
  intro h; cases h with | alloc _ _ h =>
  cases h with | borrowMut _ _ hx _ ho _ =>
  simp [upd] at hx; subst hx; simp [Outlives, MTy.region] at ho

end Tauraro.MutRef
