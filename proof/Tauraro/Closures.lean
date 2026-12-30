/-
  Closures calculus for Tauraro (gap G-50):
  captured values by borrow / copy / move, heap-allocated environment cells,
  calling closures (multiple times, including escaping closures returned from
  functions), dropping closures (env drop glue releasing owned captures while
  leaving borrowed captures intact), and borrow elision on `bor` captures.

  Proves:
  * `clo_no_memory_error` (INV-1 / THM-1): well-typed closure programs never hit `CConf.err`;
  * `clo_rc_invariant`: exact refcount invariant across running frame, caller stack,
    live closure environment cells, and pending drop glue;
  * `clo_elision_sound` (THM-ELISION / THM-3): eliding `bor` captures and local borrows
    produces the exact same observable trace as the pure-ARC translation (`bor` → `cpy`),
    and the pure-ARC translation never hits `CConf.err`;
  * Non-vacuity positive examples (`cloMovCpyProg`, `cloBorProg`, `cloEscapeProg`) and
    negative rejections (`clo_drop_lender_rejected`, `clo_escape_bor_rejected`).
-/
import Tauraro.Count

namespace Tauraro.Closures

open Tauraro (upd upd_same upd_other Mode Slot sumOver sumOver_congr sumOver_append
              sumOver_upd sumOver_ge_of_mem owners bors owners_upd bors_upd
              owners_pos bors_pos count_slots_true count_slots_false mem_slots
              slots)

abbrev FnId := Nat

/-! ## Syntax -/

inductive CStmt where
  | alloc   (x : Var) (n : Nat)
  | dup     (y x : Var)
  | mov     (y x : Var)
  | drop    (x : Var)
  | borrow  (b x : Var)
  | endb    (b : Var)
  | print   (x : Var)
  | mkClo   (dst : Var) (f : FnId) (caps : List (Mode × Var))
  | callClo (dst : Var) (clo : Var) (args : List Var)
  | ret     (x : Var)

structure CFnDef where
  params : List Var     -- capture params followed by call params (all received owned)
  body   : List CStmt

abbrev CFnTab := FnId → Option CFnDef

/-! ## Machine state and small-step semantics -/

structure CCell where
  rc  : Nat
  val : Nat
  clo : Option (FnId × List Slot) := none

structure CFrame where
  R   : Var → Option Slot
  k   : List CStmt
  dst : Var

structure CSt where
  H    : Addr → Option CCell
  R    : Var → Option Slot
  stk  : List CFrame
  pend : List Slot
  next : Addr
  out  : List Nat

inductive CConf where
  | run   (s : CSt) (k : List CStmt)
  | err
  | abort

inductive CObs where
  | trace (out : List Nat) (final : Bool)
  | abort
  | err
  deriving DecidableEq

def CConf.obs : CConf → CObs
  | .run s k => .trace s.out (k.isEmpty && s.pend.isEmpty)
  | .abort => .abort
  | .err => .err

def cloPend (c : CCell) : List Slot :=
  match c.clo with
  | some (_, caps) => caps
  | none => []

def crelease (s : CSt) (a : Addr) : Option CSt :=
  match s.H a with
  | none => none
  | some c =>
    if c.rc ≤ 1 then
      some { s with H := upd s.H a none, pend := cloPend c ++ s.pend }
    else
      some { s with H := upd s.H a (some { c with rc := c.rc - 1 }) }

/-- Evaluate capture list left-to-right, updating caller's locals/heap and building
    the environment cell's capture slots. -/
def bindCaps (s : CSt) : List (Mode × Var) → Option (CSt × List Slot)
  | [] => some (s, [])
  | (m, x) :: rest =>
    match m, s.R x with
    | .mov, some (a, true) =>
        match bindCaps { s with R := upd s.R x none } rest with
        | some (s1, slots) => some (s1, (a, true) :: slots)
        | none => none
    | .cpy, some (a, _) =>
        match s.H a with
        | some c =>
            match bindCaps { s with H := upd s.H a (some { c with rc := c.rc + 1 }) } rest with
            | some (s1, slots) => some (s1, (a, true) :: slots)
            | none => none
        | none => none
    | .bor, some (a, _) =>
        match bindCaps s rest with
        | some (s1, slots) => some (s1, (a, false) :: slots)
        | none => none
    | _, _ => none

/-- Retain a list of addresses (from closure captures or call arguments) into callee locals. -/
def retainInto (s : CSt) (Rc : Var → Option Slot) : List (Var × Addr) →
    Option (CSt × (Var → Option Slot))
  | [] => some (s, Rc)
  | (p, a) :: rest =>
    match s.H a with
    | some c =>
        retainInto { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
          (upd Rc p (some (a, true))) rest
    | none => none

/-- Resolve argument variables to their addresses in the caller frame. -/
def lookupArgs (R : Var → Option Slot) : List Var → Option (List Addr)
  | [] => some []
  | x :: xs =>
    match R x, lookupArgs R xs with
    | some (a, _), some as => some (a :: as)
    | _, _ => none

def cexec (F : CFnTab) (N : Nat) (s : CSt) : CStmt → List CStmt → CConf
  | .alloc x n, k =>
      .run { s with H := upd s.H s.next (some ⟨1, n, none⟩),
                    R := upd s.R x (some (s.next, true)),
                    next := s.next + 1 } k
  | .dup y x, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c => .run { s with H := upd s.H a (some { c with rc := c.rc + 1 }),
                                  R := upd s.R y (some (a, true)) } k
        | none => .err
      | none => .err
  | .mov y x, k =>
      match s.R x with
      | some (a, true) => .run { s with R := upd (upd s.R x none) y (some (a, true)) } k
      | _ => .err
  | .drop x, k =>
      match s.R x with
      | some (a, true) =>
        match crelease { s with R := upd s.R x none } a with
        | some s' => .run s' k
        | none => .err
      | _ => .err
  | .borrow b x, k =>
      match s.R x with
      | some (a, _) => .run { s with R := upd s.R b (some (a, false)) } k
      | none => .err
  | .endb b, k =>
      match s.R b with
      | some (_, false) => .run { s with R := upd s.R b none } k
      | _ => .err
  | .print x, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c => .run { s with out := c.val :: s.out } k
        | none => .err
      | none => .err
  | .mkClo dst f caps, k =>
      match bindCaps s caps with
      | some (s1, capSlots) =>
          .run { s1 with H := upd s1.H s1.next (some ⟨1, 0, some (f, capSlots)⟩),
                         R := upd s1.R dst (some (s1.next, true)),
                         next := s1.next + 1 } k
      | none => .err
  | .callClo dst clo args, k =>
      match s.R clo with
      | some (a, _) =>
        match s.H a with
        | some c =>
          match c.clo with
          | some (f, caps) =>
            match F f, lookupArgs s.R args with
            | some fd, some argAddrs =>
              let allAddrs := caps.map Prod.fst ++ argAddrs
              if fd.params.length = allAddrs.length then
                match retainInto s (fun _ => none) (fd.params.zip allAddrs) with
                | some (s1, Rc) =>
                    .run { s1 with R := Rc, stk := ⟨s1.R, k, dst⟩ :: s1.stk } fd.body
                | none => .err
              else .abort
            | none, _ => .abort
            | _, none => .err
          | none => .abort
        | none => .err
      | none => .err
  | .ret x, _ =>
      match s.R x with
      | some (a, true) =>
        match s.stk with
        | f :: fs =>
            .run { s with R := upd f.R f.dst (some (a, true)), stk := fs,
                          pend := slots N (upd s.R x none) ++ s.pend } f.k
        | [] =>
            .run { s with R := fun _ => none, pend := slots N s.R ++ s.pend } []
      | _ => .err

def cstep (F : CFnTab) (N : Nat) : CConf → CConf
  | .err => .err
  | .abort => .abort
  | .run s k =>
    match s.pend with
    | (a, true) :: ps =>
      match crelease { s with pend := ps } a with
      | some s' => .run s' k
      | none => .err
    | (_, false) :: ps => .run { s with pend := ps } k
    | [] =>
      match k with
      | [] =>
        match s.stk with
        | [] => .run s []
        | _ :: _ => .err
      | i :: k' => cexec F N s i k'

def cstepN (F : CFnTab) (N : Nat) : Nat → CConf → CConf
  | 0, c => c
  | n + 1, c => cstepN F N n (cstep F N c)

def CSt.init : CSt := ⟨fun _ => none, fun _ => none, [], [], 0, []⟩
def CConf.init (P : List CStmt) : CConf := .run CSt.init P

/-! ## Ownership typing with escaping vs borrowing closures -/

inductive CTy where
  | own                  -- owned heap cell (or escaping closure with only mov/cpy captures)
  | bor (l : Var)        -- elided shared borrow bounded by lender `l`
  | clo (ls : List Var)  -- owned closure env cell that captures `l ∈ ls` by borrow
  deriving DecidableEq

abbrev CCtx := Var → Option CTy

def CCtx.empty : CCtx := fun _ => none
def CCtx.dead  : CCtx := fun _ => some .own

/-- `x` is neither lent to a local borrow nor captured by borrow in a live closure. -/
def CNoBor (Γ : CCtx) (x : Var) : Prop :=
  (∀ y, Γ y ≠ some (.bor x)) ∧ (∀ y ls, Γ y = some (.clo ls) → x ∉ ls)

/-- No local borrow or borrowing closure is live in the frame. -/
def CNoLocalBor (Γ : CCtx) : Prop :=
  (∀ y l, Γ y ≠ some (.bor l)) ∧ (∀ y ls, Γ y ≠ some (.clo ls))

def CUsable (Γ : CCtx) (x : Var) : Prop := Γ x ≠ none

def borLenders : List (Mode × Var) → List Var
  | [] => []
  | (.bor, x) :: rest => x :: borLenders rest
  | (_, _) :: rest => borLenders rest

def movCaps : List (Mode × Var) → List Var
  | [] => []
  | (.mov, x) :: rest => x :: movCaps rest
  | (_, _) :: rest => movCaps rest

def afterCaps : CCtx → List (Mode × Var) → CCtx
  | Γ, [] => Γ
  | Γ, (.mov, x) :: rest => afterCaps (upd Γ x none) rest
  | Γ, (_, _) :: rest => afterCaps Γ rest

/-- Capture list well-formedness, checked left-to-right:
    * `.mov` captures must be `.own` (not a borrowing closure, so bor-captures never escape)
      and not lent;
    * `.cpy` captures must be `.own` or `.bor l` (not `.clo ls`, so bor-captures never escape);
    * `.bor` captures must be `.own` and not moved by a later capture. -/
def CapsOK : CCtx → List (Mode × Var) → Prop
  | _, [] => True
  | Γ, (.mov, x) :: rest =>
      Γ x = some .own ∧ CNoBor Γ x ∧ x ∉ movCaps rest ∧ CapsOK (upd Γ x none) rest
  | Γ, (.cpy, x) :: rest =>
      (Γ x = some .own ∨ ∃ l, Γ x = some (.bor l)) ∧ x ∉ movCaps rest ∧
      (∀ l, Γ x = some (.bor l) → l ∉ movCaps rest) ∧ CapsOK Γ rest
  | Γ, (.bor, x) :: rest =>
      Γ x = some .own ∧ x ∉ movCaps rest ∧ CapsOK Γ rest

def cparamCtx : List Var → CCtx
  | [] => CCtx.empty
  | p :: ps => upd (cparamCtx ps) p (some .own)

inductive CWT (F : CFnTab) (N : Nat) : CCtx → List CStmt → CCtx → Prop where
  | nil {Γ} : CWT F N Γ [] Γ
  | alloc {Γ Γ' x n k} : x < N → Γ x = none →
      CWT F N (upd Γ x (some .own)) k Γ' → CWT F N Γ (.alloc x n :: k) Γ'
  | dup {Γ Γ' x y k} : y < N → Γ y = none → (Γ x = some .own ∨ ∃ l, Γ x = some (.bor l)) →
      CWT F N (upd Γ y (some .own)) k Γ' → CWT F N Γ (.dup y x :: k) Γ'
  | mov {Γ Γ' x y k} : y < N → Γ y = none → Γ x = some .own → CNoBor Γ x →
      CWT F N (upd (upd Γ x none) y (some .own)) k Γ' → CWT F N Γ (.mov y x :: k) Γ'
  | drop {Γ Γ' x k} : (Γ x = some .own ∨ ∃ ls, Γ x = some (.clo ls)) → CNoBor Γ x →
      CWT F N (upd Γ x none) k Γ' → CWT F N Γ (.drop x :: k) Γ'
  | borrow {Γ Γ' b x k} : b < N → Γ b = none → Γ x = some .own →
      CWT F N (upd Γ b (some (.bor x))) k Γ' → CWT F N Γ (.borrow b x :: k) Γ'
  | endb {Γ Γ' b l k} : Γ b = some (.bor l) →
      CWT F N (upd Γ b none) k Γ' → CWT F N Γ (.endb b :: k) Γ'
  | print {Γ Γ' x k} : CUsable Γ x → CWT F N Γ k Γ' → CWT F N Γ (.print x :: k) Γ'
  | mkClo {Γ Γ' dst f caps k} :
      CapsOK Γ caps → dst < N → afterCaps Γ caps dst = none →
      CWT F N (upd (afterCaps Γ caps) dst
        (some (if borLenders caps = [] then CTy.own else CTy.clo (borLenders caps)))) k Γ' →
      CWT F N Γ (.mkClo dst f caps :: k) Γ'
  | callClo {Γ Γ' dst clo args k} :
      dst < N → Γ dst = none → CUsable Γ clo →
      (∀ x ∈ args, Γ x = some .own ∨ ∃ l, Γ x = some (.bor l)) →
      CWT F N (upd Γ dst (some .own)) k Γ' → CWT F N Γ (.callClo dst clo args :: k) Γ'
  | ret {Γ Γ' x k} : Γ x = some .own → CNoLocalBor Γ → CWT F N Γ (.ret x :: k) Γ'

def CFnOK (F : CFnTab) (N : Nat) (fd : CFnDef) : Prop :=
  fd.params.Nodup ∧ (∀ p ∈ fd.params, p < N) ∧ CWT F N (cparamCtx fd.params) fd.body CCtx.dead

def CFnsOK (F : CFnTab) (N : Nat) : Prop := ∀ f fd, F f = some fd → CFnOK F N fd

/-! ## Reference accounting -/

def crcOf (H : Addr → Option CCell) (a : Addr) : Nat :=
  match H a with
  | some c => c.rc
  | none => 0

def ccellRefs (c : CCell) (a : Addr) : Nat := (cloPend c).count (a, true)
def ccellBors (c : CCell) (a : Addr) : Nat := (cloPend c).count (a, false)

def cfldCount (H : Addr → Option CCell) (a : Addr) (p : Addr) : Nat :=
  match H p with
  | some c => ccellRefs c a
  | none => 0

def cborCount (H : Addr → Option CCell) (a : Addr) (p : Addr) : Nat :=
  match H p with
  | some c => ccellBors c a
  | none => 0

def cstkOwners (N : Nat) : List CFrame → Addr → Nat
  | [], _ => 0
  | f :: fs, a => owners N f.R a + cstkOwners N fs a

def cstkBors (N : Nat) : List CFrame → Addr → Nat
  | [], _ => 0
  | f :: fs, a => bors N f.R a + cstkBors N fs a

def capRefs (H : Addr → Option CCell) (n : Nat) (a : Addr) : Nat :=
  sumOver (List.range n) (cfldCount H a)

def capBors (H : Addr → Option CCell) (n : Nat) (a : Addr) : Nat :=
  sumOver (List.range n) (cborCount H a)

/-- Total owning references to `a`: running frame + caller stack + live closure env cells + pending releases. -/
def crefs (N : Nat) (s : CSt) (a : Addr) : Nat :=
  owners N s.R a + cstkOwners N s.stk a + capRefs s.H s.next a + s.pend.count (a, true)

/-- Total non-owning references to `a`: local borrows + stack borrows + env bor-captures + pending no-op markers. -/
def cexc (N : Nat) (s : CSt) (a : Addr) : Nat :=
  bors N s.R a + cstkBors N s.stk a + capBors s.H s.next a + s.pend.count (a, false)


/-! ## Counting lemmas for closure env cells -/

theorem capRefs_upd {n p : Nat} (hp : p < n) (H : Addr → Option CCell) (v : Option CCell) (a : Addr) :
    capRefs (upd H p v) n a + cfldCount H a p = capRefs H n a + cfldCount (upd H p v) a p := by
  have := sumOver_upd (L := List.range n) (List.nodup_range n) (List.mem_range.mpr hp)
    (f := cfldCount H a) (g := cfldCount (upd H p v) a)
    (by intro y hy; simp [cfldCount, upd_other _ _ hy])
  simpa [capRefs] using this

theorem capBors_upd {n p : Nat} (hp : p < n) (H : Addr → Option CCell) (v : Option CCell) (a : Addr) :
    capBors (upd H p v) n a + cborCount H a p = capBors H n a + cborCount (upd H p v) a p := by
  have := sumOver_upd (L := List.range n) (List.nodup_range n) (List.mem_range.mpr hp)
    (f := cborCount H a) (g := cborCount (upd H p v) a)
    (by intro y hy; simp [cborCount, upd_other _ _ hy])
  simpa [capBors] using this

theorem capRefs_congr {n : Nat} {H H' : Addr → Option CCell} {a : Addr}
    (h : ∀ p, p < n → cfldCount H a p = cfldCount H' a p) : capRefs H n a = capRefs H' n a :=
  sumOver_congr (fun p hp => h p (List.mem_range.mp hp))

theorem capBors_congr {n : Nat} {H H' : Addr → Option CCell} {a : Addr}
    (h : ∀ p, p < n → cborCount H a p = cborCount H' a p) : capBors H n a = capBors H' n a :=
  sumOver_congr (fun p hp => h p (List.mem_range.mp hp))

theorem capRefs_succ (H : Addr → Option CCell) (n a : Nat) :
    capRefs H (n + 1) a = capRefs H n a + cfldCount H a n := by
  simp only [capRefs, List.range_succ, sumOver_append, sumOver]; omega

theorem capBors_succ (H : Addr → Option CCell) (n a : Nat) :
    capBors H (n + 1) a = capBors H n a + cborCount H a n := by
  simp only [capBors, List.range_succ, sumOver_append, sumOver]; omega

theorem capRefs_pos {n p : Nat} {H : Addr → Option CCell} {a : Addr}
    (hp : p < n) (h : 1 ≤ cfldCount H a p) : 1 ≤ capRefs H n a := by
  unfold capRefs
  have := sumOver_ge_of_mem (f := cfldCount H a) (List.mem_range.mpr hp)
  omega

theorem crcOf_upd_none (H : Addr → Option CCell) (p a : Addr) :
    crcOf (upd H p none) a = if a = p then 0 else crcOf H a := by
  by_cases e : a = p
  · subst e; simp [crcOf]
  · simp [crcOf, upd_other _ _ e, e]

theorem crcOf_upd_some (H : Addr → Option CCell) (p a : Addr) (c : CCell) :
    crcOf (upd H p (some c)) a = if a = p then c.rc else crcOf H a := by
  by_cases e : a = p
  · subst e; simp [crcOf]
  · simp [crcOf, upd_other _ _ e, e]

theorem cfldCount_upd_same {H : Addr → Option CCell} {p : Addr} {c c' : CCell}
    (hc : H p = some c) (hclo : c'.clo = c.clo) (a q : Addr) :
    cfldCount (upd H p (some c')) a q = cfldCount H a q := by
  by_cases e : q = p
  · subst e; simp [cfldCount, ccellRefs, cloPend, hc, hclo]
  · simp [cfldCount, upd_other _ _ e]

theorem cborCount_upd_same {H : Addr → Option CCell} {p : Addr} {c c' : CCell}
    (hc : H p = some c) (hclo : c'.clo = c.clo) (a q : Addr) :
    cborCount (upd H p (some c')) a q = cborCount H a q := by
  by_cases e : q = p
  · subst e; simp [cborCount, ccellBors, cloPend, hc, hclo]
  · simp [cborCount, upd_other _ _ e]

theorem ind_some_pair (a a' : Addr) (β : Bool) :
    (if some (a, β) = some (a', true) then 1 else 0) = if β = true ∧ a = a' then 1 else 0 := by
  cases β <;> by_cases e : a = a' <;> simp [e]

/-! ## Invariants -/

structure CCtxOK (N : Nat) (Γ : CCtx) (R : Var → Option Slot) : Prop where
  bnd     : ∀ x, N ≤ x → Γ x = none
  ctxNone : ∀ x, Γ x = none → R x = none
  ctxOwn  : ∀ x, Γ x = some .own → ∃ a, R x = some (a, true)
  ctxBor  : ∀ b l, Γ b = some (.bor l) →
              ∃ a, R b = some (a, false) ∧ Γ l = some .own ∧ R l = some (a, true)
  ctxClo  : ∀ x ls, Γ x = some (.clo ls) →
              ∃ a, R x = some (a, true) ∧ (∀ l ∈ ls, Γ l = some .own)

theorem CCtxOK.lt {N Γ R} (h : CCtxOK N Γ R) {x : Var} {sl : Slot} (hx : R x = some sl) : x < N := by
  apply Classical.byContradiction; intro hn
  rw [h.ctxNone x (h.bnd x (by omega))] at hx; cases hx

theorem cnoBor_of_not_own {N Γ R} (_ : CCtxOK N Γ R) {x : Var}
    (hnot : Γ x ≠ some .own) (hctx : CCtxOK N Γ R) : CNoBor Γ x := by
  refine ⟨fun y hy => ?_, fun y ls hy hmem => ?_⟩
  · obtain ⟨_, _, hl, _⟩ := hctx.ctxBor y x hy; exact hnot hl
  · obtain ⟨_, _, hls⟩ := hctx.ctxClo y ls hy; exact hnot (hls x hmem)

theorem CCtxOK.upd_none {N Γ R} (h : CCtxOK N Γ R) {x : Var} (hnb : CNoBor Γ x) :
    CCtxOK N (upd Γ x none) (upd R x none) where
  bnd y hy := by
    by_cases e : y = x
    · subst e; simp
    · rw [upd_other _ _ e]; exact h.bnd y hy
  ctxNone y hy := by
    by_cases e : y = x
    · subst e; simp
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxNone y hy
  ctxOwn y hy := by
    by_cases e : y = x
    · subst e; simp at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxOwn y hy
  ctxBor b l hb := by
    by_cases eb : b = x
    · subst eb; simp at hb
    · rw [upd_other _ _ eb] at hb ⊢
      have hlx : l ≠ x := fun e => by subst e; exact hnb.1 b hb
      obtain ⟨a, h1, h2, h3⟩ := h.ctxBor b l hb
      exact ⟨a, h1, by rw [upd_other _ _ hlx]; exact h2, by rw [upd_other _ _ hlx]; exact h3⟩
  ctxClo y ls hy := by
    by_cases ey : y = x
    · subst ey; simp at hy
    · rw [upd_other _ _ ey] at hy ⊢
      obtain ⟨a, h1, h2⟩ := h.ctxClo y ls hy
      refine ⟨a, h1, fun l hl => ?_⟩
      have hlx : l ≠ x := fun e => by subst e; exact hnb.2 y ls hy hl
      rw [upd_other _ _ hlx]; exact h2 l hl

theorem CCtxOK.upd_own {N Γ R} (h : CCtxOK N Γ R) {x : Var} (hx : x < N)
    (hnb : CNoBor Γ x) (a : Addr) :
    CCtxOK N (upd Γ x (some .own)) (upd R x (some (a, true))) where
  bnd y hy := by rw [upd_other _ _ (by omega)]; exact h.bnd y hy
  ctxNone y hy := by
    by_cases e : y = x
    · subst e; simp at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxNone y hy
  ctxOwn y hy := by
    by_cases e : y = x
    · subst e; exact ⟨a, by simp⟩
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxOwn y hy
  ctxBor b l hb := by
    by_cases eb : b = x
    · subst eb; simp at hb
    · rw [upd_other _ _ eb] at hb ⊢
      have hlx : l ≠ x := fun e => by subst e; exact hnb.1 b hb
      obtain ⟨a', h1, h2, h3⟩ := h.ctxBor b l hb
      exact ⟨a', h1, by rw [upd_other _ _ hlx]; exact h2, by rw [upd_other _ _ hlx]; exact h3⟩
  ctxClo y ls hy := by
    by_cases ey : y = x
    · subst ey; simp at hy
    · rw [upd_other _ _ ey] at hy ⊢
      obtain ⟨a', h1, h2⟩ := h.ctxClo y ls hy
      refine ⟨a', h1, fun l hl => ?_⟩
      have hlx : l ≠ x := fun e => by subst e; exact hnb.2 y ls hy hl
      rw [upd_other _ _ hlx]; exact h2 l hl

theorem CCtxOK.upd_bor {N Γ R} (h : CCtxOK N Γ R) {b x : Var} (hb : b < N)
    (hnb : CNoBor Γ b) (hxb : x ≠ b) (hox : Γ x = some .own) {a : Addr} (hRx : R x = some (a, true)) :
    CCtxOK N (upd Γ b (some (.bor x))) (upd R b (some (a, false))) where
  bnd y hy := by rw [upd_other _ _ (by omega)]; exact h.bnd y hy
  ctxNone y hy := by
    by_cases e : y = b
    · subst e; simp at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxNone y hy
  ctxOwn y hy := by
    by_cases e : y = b
    · subst e; simp at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxOwn y hy
  ctxBor y l hy := by
    by_cases e : y = b
    · subst e; simp at hy; subst hy
      exact ⟨a, by simp, by rw [upd_other _ _ hxb]; exact hox, by rw [upd_other _ _ hxb]; exact hRx⟩
    · rw [upd_other _ _ e] at hy ⊢
      have hlb : l ≠ b := fun h1 => by subst h1; exact hnb.1 y hy
      obtain ⟨a', h1, h2, h3⟩ := h.ctxBor y l hy
      exact ⟨a', h1, by rw [upd_other _ _ hlb]; exact h2, by rw [upd_other _ _ hlb]; exact h3⟩
  ctxClo y ls hy := by
    by_cases ey : y = b
    · subst ey; simp at hy
    · rw [upd_other _ _ ey] at hy ⊢
      obtain ⟨a', h1, h2⟩ := h.ctxClo y ls hy
      refine ⟨a', h1, fun l hl => ?_⟩
      have hlb : l ≠ b := fun h1 => by subst h1; exact hnb.2 y ls hy hl
      rw [upd_other _ _ hlb]; exact h2 l hl

theorem CCtxOK.upd_clo {N Γ R} (h : CCtxOK N Γ R) {x : Var} {ls : List Var} (hx : x < N)
    (hnb : CNoBor Γ x) (hΓx : Γ x = none) (hls : ∀ l ∈ ls, Γ l = some .own) (a : Addr) :
    CCtxOK N (upd Γ x (some (.clo ls))) (upd R x (some (a, true))) where
  bnd y hy := by rw [upd_other _ _ (by omega)]; exact h.bnd y hy
  ctxNone y hy := by
    by_cases e : y = x
    · subst e; simp at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxNone y hy
  ctxOwn y hy := by
    by_cases e : y = x
    · subst e; simp at hy
    · rw [upd_other _ _ e] at hy ⊢; exact h.ctxOwn y hy
  ctxBor b l hb := by
    by_cases eb : b = x
    · subst eb; simp at hb
    · rw [upd_other _ _ eb] at hb ⊢
      have hlx : l ≠ x := fun e => by subst e; exact hnb.1 b hb
      obtain ⟨a', h1, h2, h3⟩ := h.ctxBor b l hb
      exact ⟨a', h1, by rw [upd_other _ _ hlx]; exact h2, by rw [upd_other _ _ hlx]; exact h3⟩
  ctxClo y ls' hy := by
    by_cases ey : y = x
    · subst ey; simp at hy; subst hy
      refine ⟨a, by simp, fun l hl => ?_⟩
      have hlx : l ≠ y := fun e => by have h1 := hls l hl; rw [e, hΓx] at h1; cases h1
      rw [upd_other _ _ hlx]; exact hls l hl
    · rw [upd_other _ _ ey] at hy ⊢
      obtain ⟨a', h1, h2⟩ := h.ctxClo y ls' hy
      refine ⟨a', h1, fun l hl => ?_⟩
      have hlx : l ≠ x := fun e => by subst e; exact hnb.2 y ls' hy hl
      rw [upd_other _ _ hlx]; exact h2 l hl

/-- A live borrowing-closure cell `p` belongs to frame `(Γ, R)` when some `.clo ls`
    local uniquely owns `p` (`rc = 1`) and every `(b, false) ∈ cloPend c` is owned by
    a lender `l ∈ ls` in the same frame. -/
def BorCapFrame (Γ : CCtx) (R : Var → Option Slot) (p : Addr) (c : CCell) : Prop :=
  ∃ x ls, Γ x = some (.clo ls) ∧ R x = some (p, true) ∧
    (∀ y, y ≠ x → R y ≠ some (p, true)) ∧ c.rc = 1 ∧
    (∀ b, (b, false) ∈ cloPend c → ∃ l ∈ ls, Γ l = some .own ∧ R l = some (b, true))

/-- Every live cell with a borrowed capture belongs either to the running frame
    `(Γ, s.R)` or to one of the suspended caller frames in `stkCtxs` (and is not
    owned in any other frame). -/
def BorCapAll (Γ : CCtx) (R : Var → Option Slot) (H : Addr → Option CCell)
    (stkCtxs : List (CCtx × CFrame)) : Prop :=
  ∀ p c, H p = some c → (∃ b, (b, false) ∈ cloPend c) →
    (BorCapFrame Γ R p c ∧ ∀ cf ∈ stkCtxs, ∀ y, cf.2.R y ≠ some (p, true)) ∨
    ((∀ y, R y ≠ some (p, true)) ∧
     ∃ cf ∈ stkCtxs, BorCapFrame cf.1 cf.2.R p c ∧
       ∀ cf' ∈ stkCtxs, cf' ≠ cf → ∀ y, cf'.2.R y ≠ some (p, true))

structure CInv (N : Nat) (Γ : CCtx) (s : CSt) (stkCtxs : List (CCtx × CFrame)) : Prop where
  ctx     : CCtxOK N Γ s.R
  heapBnd : ∀ a, s.next ≤ a → s.H a = none
  rcPos   : ∀ a c, s.H a = some c → 1 ≤ c.rc
  rcEq    : ∀ a, crcOf s.H a = crefs N s a
  mark    : ∀ a, (a, false) ∈ s.pend → 1 ≤ owners N s.R a + cstkOwners N s.stk a
  borCap  : BorCapAll Γ s.R s.H stkCtxs

def ctgt (Γf : CCtx) : List CFrame → CCtx → Prop
  | [], Γe => Γe = Γf ∨ Γe = CCtx.empty
  | _ :: _, Γe => Γe = CCtx.dead

def CFramesOK (F : CFnTab) (N : Nat) (Γf : CCtx) : List CFrame → List (CCtx × CFrame) → Prop
  | [], [] => True
  | f :: fs, (Γ, f') :: cs =>
    f' = f ∧ f.dst < N ∧ Γ f.dst = none ∧
    (∃ Γe, CWT F N (upd Γ f.dst (some .own)) f.k Γe ∧ ctgt Γf fs Γe) ∧
    CCtxOK N Γ f.R ∧ CFramesOK F N Γf fs cs
  | _, _ => False

def CGood (F : CFnTab) (N : Nat) (Γf : CCtx) : CConf → Prop
  | .err => False
  | .abort => True
  | .run s k =>
    ∃ Γ Γe stkCtxs, CWT F N Γ k Γe ∧ ctgt Γf s.stk Γe ∧
      CInv N Γ s stkCtxs ∧ CFramesOK F N Γf s.stk stkCtxs

/-! ## Liveness & frame helpers -/

theorem CInv.live_of_refs {N Γ s cs} (h : CInv N Γ s cs) {a : Addr} (hr : 1 ≤ crefs N s a) :
    ∃ c, s.H a = some c := by
  have := h.rcEq a
  unfold crcOf at this
  cases hc : s.H a with
  | none => simp [hc] at this; omega
  | some c => exact ⟨c, rfl⟩

theorem CInv.live_owner {N Γ s cs} (h : CInv N Γ s cs) {x : Var} {a : Addr}
    (hx : s.R x = some (a, true)) : ∃ c, s.H a = some c := by
  apply h.live_of_refs
  have := owners_pos (h.ctx.lt hx) hx
  unfold crefs; omega

theorem CInv.live_stk {N Γ s cs} (h : CInv N Γ s cs) {a : Addr} (hs : 1 ≤ cstkOwners N s.stk a) :
    ∃ c, s.H a = some c := by
  apply h.live_of_refs; unfold crefs; omega

theorem CInv.live_slot {N Γ s cs} (h : CInv N Γ s cs) {x : Var} {a : Addr} {β : Bool}
    (hx : s.R x = some (a, β)) : ∃ c, s.H a = some c := by
  cases β with
  | true => exact h.live_owner hx
  | false =>
    cases hg : Γ x with
    | none => rw [h.ctx.ctxNone x hg] at hx; cases hx
    | some t =>
      cases t with
      | own => obtain ⟨a', h'⟩ := h.ctx.ctxOwn x hg; rw [h'] at hx; cases hx
      | bor l =>
        obtain ⟨a', h1, _, h3⟩ := h.ctx.ctxBor x l hg
        rw [h1] at hx; cases hx; exact h.live_owner h3
      | clo ls => obtain ⟨a', h', _⟩ := h.ctx.ctxClo x ls hg; rw [h'] at hx; cases hx

theorem CInv.slot {N Γ s cs} (h : CInv N Γ s cs) {x : Var} (hu : CUsable Γ x) :
    ∃ a β c, s.R x = some (a, β) ∧ s.H a = some c := by
  cases hg : Γ x with
  | none => exact absurd hg hu
  | some t =>
    cases t with
    | own =>
      obtain ⟨a, ha⟩ := h.ctx.ctxOwn x hg
      obtain ⟨c, hc⟩ := h.live_owner ha
      exact ⟨a, true, c, ha, hc⟩
    | bor l =>
      obtain ⟨a, ha, _, hl⟩ := h.ctx.ctxBor x l hg
      obtain ⟨c, hc⟩ := h.live_owner hl
      exact ⟨a, false, c, ha, hc⟩
    | clo ls =>
      obtain ⟨a, ha, _⟩ := h.ctx.ctxClo x ls hg
      obtain ⟨c, hc⟩ := h.live_owner ha
      exact ⟨a, true, c, ha, hc⟩

theorem CInv.lt_next {N Γ s cs} (h : CInv N Γ s cs) {a : Addr} {c : CCell} (hc : s.H a = some c) :
    a < s.next := by
  apply Classical.byContradiction; intro hn
  rw [h.heapBnd a (by omega)] at hc; cases hc

theorem CFramesOK.stkOwners_of_mem {F N Γf} :
    ∀ {stk : List CFrame} {cs : List (CCtx × CFrame)}, CFramesOK F N Γf stk cs →
      ∀ cf ∈ cs, ∀ x a, cf.2.R x = some (a, true) → 1 ≤ cstkOwners N stk a
  | [], [], _, _, hc, _, _, _ => by cases hc
  | f :: fs, (Γ, f') :: cs, h, cf, hmem, x, a, hx => by
    obtain ⟨rfl, _, _, _, hctx, hrest⟩ := h
    simp only [cstkOwners]
    cases hmem with
    | head => simp only at hx; have := owners_pos (hctx.lt hx) hx; omega
    | tail _ hm => have := CFramesOK.stkOwners_of_mem hrest cf hm x a hx; omega

theorem CInv.live_cap {F N Γf Γ s cs} (hfr : CFramesOK F N Γf s.stk cs) (h : CInv N Γ s cs)
    {p : Addr} {c : CCell} (hc : s.H p = some c) {b : Addr} {β : Bool} (hm : (b, β) ∈ cloPend c) :
    ∃ cb, s.H b = some cb := by
  cases β with
  | true =>
    apply h.live_of_refs
    have hpos : 0 < (cloPend c).count (b, true) := List.count_pos_iff.mpr hm
    have h1 := capRefs_pos (H := s.H) (a := b) (h.lt_next hc) (by simp only [cfldCount, ccellRefs, hc]; omega)
    unfold crefs; omega
  | false =>
    rcases h.borCap p c hc ⟨b, hm⟩ with ⟨⟨x, ls, _, _, _, _, hbl⟩, _⟩ | ⟨_, cf, hcf, ⟨_, _, _, _, _, _, hbl⟩, _⟩
    · obtain ⟨l, _, _, hRl⟩ := hbl b hm
      exact h.live_owner hRl
    · obtain ⟨l, _, _, hRl⟩ := hbl b hm
      exact h.live_stk (hfr.stkOwners_of_mem cf hcf l b hRl)

theorem CFramesOK.slot_owned {F N Γf} :
    ∀ {stk : List CFrame} {cs : List (CCtx × CFrame)}, CFramesOK F N Γf stk cs →
      ∀ f ∈ stk, ∀ x a β, f.R x = some (a, β) → 1 ≤ cstkOwners N stk a
  | [], [], _, _, hf, _, _, _, _ => by cases hf
  | g :: gs, (Γ, g') :: cs, h, f, hf, x, a, β, hx => by
    obtain ⟨rfl, _, _, _, hctx, hrest⟩ := h
    simp only [cstkOwners]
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
          | clo ls => obtain ⟨a', h', _⟩ := hctx.ctxClo x ls hg; rw [h'] at hx; cases hx
    | tail _ hm => have := CFramesOK.slot_owned hrest f hm x a β hx; omega

theorem cnomark {s : CSt} (hp : s.pend = []) {a : Addr} (h : (a, false) ∈ s.pend) : False := by
  rw [hp] at h; cases h

theorem CInv.borCap_of_mark {F N Γf Γ} {s : CSt} {cs} (hfr : CFramesOK F N Γf s.stk cs)
    (hbc : BorCapAll Γ s.R s.H cs) (hctx : CCtxOK N Γ s.R)
    {p : Addr} {c : CCell} (hc : s.H p = some c) {b : Addr} (hm : (b, false) ∈ cloPend c) :
    1 ≤ owners N s.R b + cstkOwners N s.stk b := by
  rcases hbc p c hc ⟨b, hm⟩ with ⟨⟨_, _, _, _, _, _, hbl⟩, _⟩ | ⟨_, cf, hcf, ⟨_, _, _, _, _, _, hbl⟩, _⟩
  · obtain ⟨l, _, _, hRl⟩ := hbl b hm
    have := owners_pos (hctx.lt hRl) hRl; omega
  · obtain ⟨l, _, _, hRl⟩ := hbl b hm
    have := hfr.stkOwners_of_mem cf hcf l b hRl; omega

/-! ## BorCapAll preservation helpers -/

theorem borCapAll_upd_rc {Γ R H cs} (h : BorCapAll Γ R H cs) {a : Addr} {c : CCell}
    (hc : H a = some c) (hnobor : ∀ b, (b, false) ∉ cloPend c) (rc' : Nat) :
    BorCapAll Γ R (upd H a (some { c with rc := rc' })) cs := by
  intro p c' hp hbm
  by_cases e : p = a
  · subst e; simp at hp; subst hp
    obtain ⟨b, hb⟩ := hbm
    exact absurd hb (hnobor b)
  · rw [upd_other _ _ e] at hp
    exact h p c' hp hbm

theorem borCapAll_upd_none_H {Γ R H cs} (h : BorCapAll Γ R H cs) (a : Addr) :
    BorCapAll Γ R (upd H a none) cs := by
  intro p c' hp hbm
  by_cases e : p = a
  · subst e; simp at hp
  · rw [upd_other _ _ e] at hp
    exact h p c' hp hbm

theorem no_borCap_of_own_raw {Γ R H cs} (hbc : BorCapAll Γ R H cs) {x : Var} {a : Addr}
    (hΓx : Γ x = some .own) (hRx : R x = some (a, true)) {c : CCell} (hc : H a = some c) :
    ∀ b, (b, false) ∉ cloPend c := by
  intro b hb
  rcases hbc a c hc ⟨b, hb⟩ with ⟨⟨y, ls, hΓy, hRy, huniq, _, _⟩, _⟩ | ⟨hno, _⟩
  · have hxy : x ≠ y := by intro e; subst e; rw [hΓx] at hΓy; cases hΓy
    exact huniq x hxy hRx
  · exact hno x hRx

theorem no_borCap_of_own_or_bor_raw {N Γ R H cs} (hctx : CCtxOK N Γ R) (hbc : BorCapAll Γ R H cs)
    {x : Var} {a : Addr} {β : Bool}
    (hΓx : Γ x = some .own ∨ ∃ l, Γ x = some (.bor l))
    (hRx : R x = some (a, β)) {c : CCell} (hc : H a = some c) :
    ∀ b, (b, false) ∉ cloPend c := by
  rcases hΓx with hown | ⟨l, hbor⟩
  · obtain ⟨a', ha'⟩ := hctx.ctxOwn x hown
    rw [ha'] at hRx; cases hRx
    exact no_borCap_of_own_raw hbc hown ha' hc
  · obtain ⟨a', h1, h2, h3⟩ := hctx.ctxBor x l hbor
    rw [h1] at hRx; cases hRx
    exact no_borCap_of_own_raw hbc h2 h3 hc

theorem borCapAll_upd_R_nonclo {Γ R H cs} (h : BorCapAll Γ R H cs)
    {y : Var} (hΓy : Γ y = none) {t : CTy}
    (_ : t = .own ∨ ∃ l, t = .bor l) {sl : Option Slot}
    (hnotbc : ∀ p c, H p = some c → (∃ b, (b, false) ∈ cloPend c) → sl ≠ some (p, true)) :
    BorCapAll (upd Γ y (some t)) (upd R y sl) H cs := by
  intro p c hp hbm
  rcases h p c hp hbm with ⟨⟨x, ls, hΓx, hRx, huniq, hrc, hbl⟩, hstk⟩ | ⟨hno, hstk⟩
  · left
    have hxy : x ≠ y := by intro e; subst e; rw [hΓy] at hΓx; cases hΓx
    refine ⟨⟨x, ls, by rw [upd_other _ _ hxy]; exact hΓx,
      by rw [upd_other _ _ hxy]; exact hRx, ?_, hrc, ?_⟩, hstk⟩
    · intro z hzx
      by_cases e : z = y
      · subst e; simp only [upd_same]; exact hnotbc p c hp hbm
      · rw [upd_other _ _ e]; exact huniq z hzx
    · intro b hb
      obtain ⟨l, hlm, hΓl, hRl⟩ := hbl b hb
      have hly : l ≠ y := by intro e; subst e; rw [hΓy] at hΓl; cases hΓl
      exact ⟨l, hlm, by rw [upd_other _ _ hly]; exact hΓl, by rw [upd_other _ _ hly]; exact hRl⟩
  · right
    refine ⟨fun z => ?_, hstk⟩
    by_cases e : z = y
    · subst e; simp only [upd_same]; exact hnotbc p c hp hbm
    · rw [upd_other _ _ e]; exact hno z

theorem borCapAll_upd_R_none_nonclo {Γ R H cs} (h : BorCapAll Γ R H cs)
    {x : Var} (hnotclo : ∀ ls, Γ x ≠ some (.clo ls)) (hnb : CNoBor Γ x) :
    BorCapAll (upd Γ x none) (upd R x none) H cs := by
  intro p c hp hbm
  rcases h p c hp hbm with ⟨⟨y, ls, hΓy, hRy, huniq, hrc, hbl⟩, hstk⟩ | ⟨hno, hstk⟩
  · left
    have hyx : y ≠ x := by intro e; subst e; exact hnotclo ls hΓy
    refine ⟨⟨y, ls, by rw [upd_other _ _ hyx]; exact hΓy,
      by rw [upd_other _ _ hyx]; exact hRy, ?_, hrc, ?_⟩, hstk⟩
    · intro z hzy
      by_cases e : z = x
      · subst e; simp
      · rw [upd_other _ _ e]; exact huniq z hzy
    · intro b hb
      obtain ⟨l, hlm, hΓl, hRl⟩ := hbl b hb
      have hlx : l ≠ x := by intro e; subst e; exact hnb.2 y ls hΓy hlm
      exact ⟨l, hlm, by rw [upd_other _ _ hlx]; exact hΓl, by rw [upd_other _ _ hlx]; exact hRl⟩
  · right
    refine ⟨fun z => ?_, hstk⟩
    by_cases e : z = x
    · subst e; simp
    · rw [upd_other _ _ e]; exact hno z

/-! ## Release & Retain -/

theorem crelease_ok {N Γ cs} {s : CSt} {a : Addr}
    (hctx : CCtxOK N Γ s.R) (hb : ∀ a, s.next ≤ a → s.H a = none)
    (hpos : ∀ a c, s.H a = some c → 1 ≤ c.rc)
    (hrc : ∀ a', crcOf s.H a' = crefs N s a' + (if a' = a then 1 else 0))
    (hmark : ∀ a, (a, false) ∈ s.pend → 1 ≤ owners N s.R a + cstkOwners N s.stk a)
    (hbc_live : ∀ c, s.H a = some c → ∀ b, (b, false) ∈ cloPend c →
      1 ≤ owners N s.R b + cstkOwners N s.stk b)
    (hbc_rem : ∀ p c, p ≠ a → s.H p = some c → (∃ b, (b, false) ∈ cloPend c) →
      (BorCapFrame Γ s.R p c ∧ ∀ cf ∈ cs, ∀ y, cf.2.R y ≠ some (p, true)) ∨
      ((∀ y, s.R y ≠ some (p, true)) ∧
       ∃ cf ∈ cs, BorCapFrame cf.1 cf.2.R p c ∧
         ∀ cf' ∈ cs, cf' ≠ cf → ∀ y, cf'.2.R y ≠ some (p, true)))
    (hbc_dec : ∀ c, s.H a = some c → ¬ c.rc ≤ 1 → ∀ b, (b, false) ∉ cloPend c) :
    ∃ s', crelease s a = some s' ∧ CInv N Γ s' cs ∧ s'.R = s.R ∧ s'.stk = s.stk ∧
      s'.next = s.next ∧ s'.out = s.out := by
  have hra := hrc a
  rw [if_pos rfl] at hra
  obtain ⟨c, hc⟩ : ∃ c, s.H a = some c := by
    unfold crcOf at hra
    cases e : s.H a with
    | none => simp [e] at hra
    | some c => exact ⟨c, rfl⟩
  have ha : a < s.next := by
    apply Classical.byContradiction; intro hn
    rw [hb a (by omega)] at hc; cases hc
  have hca : c.rc = crefs N s a + 1 := by simp [crcOf, hc] at hra; omega
  unfold crelease
  simp only [hc]
  by_cases hle : c.rc ≤ 1
  · rw [if_pos hle]
    refine ⟨_, rfl, ⟨hctx, ?_, ?_, ?_, ?_, ?_⟩, rfl, rfl, rfl, rfl⟩
    · intro a' h'
      change s.next ≤ a' at h'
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
      show crcOf (upd s.H a none) a' =
        owners N s.R a' + cstkOwners N s.stk a' + capRefs (upd s.H a none) s.next a' +
          (cloPend c ++ s.pend).count (a', true)
      have h1 := hrc a'
      have hf := capRefs_upd ha s.H none a'
      have e1 : cfldCount (upd s.H a none) a' a = 0 := by simp [cfldCount]
      have e2 : cfldCount s.H a' a = ccellRefs c a' := by simp [cfldCount, hc]
      rw [e1, e2] at hf
      rw [List.count_append, crcOf_upd_none]
      unfold crefs at h1 hca
      unfold ccellRefs at hf
      by_cases e : a' = a
      · subst e; simp at h1 ⊢; omega
      · simp [e] at h1 ⊢; omega
    · intro a' h'
      rw [List.mem_append] at h'
      rcases h' with h1 | h2
      · exact hbc_live c hc a' h1
      · exact hmark a' h2
    · intro p c' hp hbm
      change upd s.H a none p = some c' at hp
      by_cases e : p = a
      · subst e; simp at hp
      · rw [upd_other _ _ e] at hp
        exact hbc_rem p c' e hp hbm
  · rw [if_neg hle]
    refine ⟨_, rfl, ⟨hctx, ?_, ?_, ?_, hmark, ?_⟩, rfl, rfl, rfl, rfl⟩
    · intro a' h'
      change s.next ≤ a' at h'
      show upd s.H a _ a' = none
      rw [upd_other _ _ (by omega)]; exact hb a' h'
    · intro a' c' h'
      change upd s.H a _ a' = some c' at h'
      by_cases e : a' = a
      · subst e; simp at h'; subst h'; show 1 ≤ c.rc - 1; omega
      · rw [upd_other _ _ e] at h'; exact hpos a' c' h'
    · intro a'
      show crcOf (upd s.H a _) a' =
        owners N s.R a' + cstkOwners N s.stk a' +
          capRefs (upd s.H a (some { c with rc := c.rc - 1 })) s.next a' + s.pend.count (a', true)
      have hf : capRefs (upd s.H a (some { c with rc := c.rc - 1 })) s.next a' = capRefs s.H s.next a' :=
        capRefs_congr (fun q _ => cfldCount_upd_same (c' := { c with rc := c.rc - 1 }) hc rfl a' q)
      have h1 := hrc a'
      rw [hf, crcOf_upd_some]
      unfold crefs at h1 hca
      by_cases e : a' = a
      · subst e; simp at h1 ⊢; omega
      · simp [e] at h1 ⊢; omega
    · intro p c' hp hbm
      change upd s.H a _ p = some c' at hp
      by_cases e : p = a
      · subst e; simp at hp; subst hp
        obtain ⟨b, hb'⟩ := hbm
        exact absurd hb' (hbc_dec c hc hle b)
      · rw [upd_other _ _ e] at hp
        exact hbc_rem p c' e hp hbm

theorem cinv_retain {N Γ s cs} (hI : CInv N Γ s cs) (hp : s.pend = [])
    {y : Var} {a : Addr} {c : CCell} (hy : y < N) (hΓy : Γ y = none) (hc : s.H a = some c)
    (hnobor : ∀ b, (b, false) ∉ cloPend c) :
    CInv N (upd Γ y (some .own))
      { s with H := upd s.H a (some { c with rc := c.rc + 1 }),
               R := upd s.R y (some (a, true)) } cs := by
  have hRy := hI.ctx.ctxNone y hΓy
  have hnb := cnoBor_of_not_own hI.ctx (x := y) (by simp [hΓy]) hI.ctx
  have ha := hI.lt_next hc
  refine ⟨hI.ctx.upd_own hy hnb a, ?_, ?_, ?_, fun _ h => (cnomark hp h).elim, ?_⟩
  · intro a' h'
    change s.next ≤ a' at h'
    show upd s.H a _ a' = none
    rw [upd_other _ _ (by omega)]; exact hI.heapBnd a' h'
  · intro a' c' h'
    change upd s.H a _ a' = some c' at h'
    by_cases e : a' = a
    · subst e; simp at h'; subst h'; show 1 ≤ c.rc + 1; omega
    · rw [upd_other _ _ e] at h'; exact hI.rcPos a' c' h'
  · intro a'
    show crcOf (upd s.H a (some { c with rc := c.rc + 1 })) a' =
      owners N (upd s.R y (some (a, true))) a' + cstkOwners N s.stk a' +
        capRefs (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' + s.pend.count (a', true)
    have hf : capRefs (upd s.H a (some { c with rc := c.rc + 1 })) s.next a' = capRefs s.H s.next a' :=
      capRefs_congr (fun q _ => cfldCount_upd_same (c' := { c with rc := c.rc + 1 }) hc rfl a' q)
    have ho := owners_upd hy s.R (some (a, true)) a'
    rw [hRy, ind_some_pair] at ho
    have h1 := hI.rcEq a'
    rw [hf, crcOf_upd_some]
    unfold crefs at h1
    by_cases e : a' = a
    · subst e; simp [crcOf, hc] at h1 ho ⊢; omega
    · simp [e, Ne.symm e] at ho ⊢; omega
  · have hbc1 := borCapAll_upd_rc hI.borCap hc hnobor (c.rc + 1)
    exact borCapAll_upd_R_nonclo hbc1 hΓy (Or.inl rfl) (fun p c' hp' ⟨b, hb'⟩ heq => by
      cases heq
      simp at hp'; subst hp'
      exact hnobor b hb')

/-! ## Capture binding and closure call argument retention -/

theorem bindCaps_keep_R : ∀ {caps : List (Mode × Var)} {s s1 : CSt} {capSlots : List Slot},
    bindCaps s caps = some (s1, capSlots) → ∀ {x : Var}, x ∉ movCaps caps → s1.R x = s.R x
  | [], s, s1, capSlots, h, x, _ => by simp [bindCaps] at h; rcases h with ⟨rfl, rfl⟩; rfl
  | (.mov, z) :: rest, s, s1, capSlots, h, x, hnm => by
    simp only [movCaps, List.mem_cons, not_or] at hnm
    simp only [bindCaps] at h
    cases hRz : s.R z with
    | none => simp [hRz] at h
    | some sl =>
      obtain ⟨a, β⟩ := sl
      cases β with
      | false => simp [hRz] at h
      | true =>
        simp only [hRz] at h
        cases hb : bindCaps { s with R := upd s.R z none } rest with
        | none => simp [hb] at h
        | some p =>
          simp only [hb, Option.some.injEq, Prod.mk.injEq] at h
          rcases h with ⟨rfl, rfl⟩
          have := bindCaps_keep_R hb hnm.2
          simpa [upd_other _ _ hnm.1] using this
  | (.cpy, z) :: rest, s, s1, capSlots, h, x, hnm => by
    simp only [bindCaps] at h
    cases hRz : s.R z with
    | none => simp [hRz] at h
    | some sl =>
      obtain ⟨a, β⟩ := sl
      simp only [hRz] at h
      cases hc : s.H a with
      | none => simp [hc] at h
      | some c =>
        simp only [hc] at h
        cases hb : bindCaps { s with H := upd s.H a (some { c with rc := c.rc + 1 }) } rest with
        | none => simp [hb] at h
        | some p =>
          simp only [hb, Option.some.injEq, Prod.mk.injEq] at h
          rcases h with ⟨rfl, rfl⟩
          exact bindCaps_keep_R hb hnm
  | (.bor, z) :: rest, s, s1, capSlots, h, x, hnm => by
    simp only [bindCaps] at h
    cases hRz : s.R z with
    | none => simp [hRz] at h
    | some sl =>
      obtain ⟨a, β⟩ := sl
      simp only [hRz] at h
      cases hb : bindCaps s rest with
      | none => simp [hb] at h
      | some p =>
        simp only [hb, Option.some.injEq, Prod.mk.injEq] at h
        rcases h with ⟨rfl, rfl⟩
        exact bindCaps_keep_R hb hnm

theorem borLenders_afterCaps_own : ∀ (caps : List (Mode × Var)) (Γ : CCtx),
    CapsOK Γ caps → ∀ l ∈ borLenders caps, afterCaps Γ caps l = some .own
  | [], _, _, _, hl => by cases hl
  | (.mov, x) :: rest, Γ, ⟨_, _, _, hrest⟩, l, hl =>
      borLenders_afterCaps_own rest (upd Γ x none) hrest l hl
  | (.cpy, x) :: rest, Γ, ⟨_, _, _, hrest⟩, l, hl =>
      borLenders_afterCaps_own rest Γ hrest l hl
  | (.bor, x) :: rest, Γ, ⟨hox, hnm, hrest⟩, l, hl => by
      simp only [borLenders, List.mem_cons] at hl
      rcases hl with rfl | hl'
      · have keep : ∀ (cs : List (Mode × Var)) (Δ : CCtx), l ∉ movCaps cs → afterCaps Δ cs l = Δ l := by
          intro cs; induction cs with
          | nil => intro Δ _; rfl
          | cons c cs ih =>
            intro Δ hnm'; rcases c with ⟨m, z⟩
            cases m with
            | mov => simp only [movCaps, List.mem_cons, not_or] at hnm'; simp only [afterCaps]; rw [ih _ hnm'.2, upd_other _ _ hnm'.1]
            | cpy => exact ih Δ hnm'
            | bor => exact ih Δ hnm'
        simp only [afterCaps]; rw [keep rest Γ hnm]; exact hox
      · exact borLenders_afterCaps_own rest Γ hrest l hl'

theorem afterCaps_keep {Γ : CCtx} {caps : List (Mode × Var)} {x : Var} (hnm : x ∉ movCaps caps) :
    afterCaps Γ caps x = Γ x := by
  induction caps generalizing Γ with
  | nil => rfl
  | cons c rest ih =>
    rcases c with ⟨m, z⟩
    cases m with
    | mov =>
      simp only [movCaps, List.mem_cons, not_or] at hnm
      simp only [afterCaps]
      rw [ih hnm.2, upd_other _ _ hnm.1]
    | cpy => exact ih hnm
    | bor => exact ih hnm

theorem bindCaps_ok {N : Nat} : ∀ (caps : List (Mode × Var)) (s : CSt) (Γ : CCtx)
    (cs : List (CCtx × CFrame)) (extra : Addr → Nat),
    CCtxOK N Γ s.R → CapsOK Γ caps →
    (∀ a, s.next ≤ a → s.H a = none) → (∀ a c, s.H a = some c → 1 ≤ c.rc) →
    (∀ a, crcOf s.H a = crefs N s a + extra a) →
    BorCapAll Γ s.R s.H cs →
    ∃ s1 capSlots, bindCaps s caps = some (s1, capSlots) ∧
      s1.stk = s.stk ∧ s1.next = s.next ∧ s1.out = s.out ∧ s1.pend = s.pend ∧
      CCtxOK N (afterCaps Γ caps) s1.R ∧
      (∀ a, s1.next ≤ a → s1.H a = none) ∧ (∀ a c, s1.H a = some c → 1 ≤ c.rc) ∧
      (∀ a, crcOf s1.H a = crefs N s1 a + extra a + capSlots.count (a, true)) ∧
      BorCapAll (afterCaps Γ caps) s1.R s1.H cs ∧
      (∀ b, (b, false) ∈ capSlots → ∃ l ∈ borLenders caps,
        afterCaps Γ caps l = some .own ∧ s1.R l = some (b, true))
  | [], s, Γ, cs, extra, hctx, _, hb, hpos, hrc, hbc =>
    ⟨s, [], rfl, rfl, rfl, rfl, rfl, hctx, hb, hpos, fun a => by simp [hrc a], hbc,
     fun _ h => by cases h⟩
  | (.mov, x) :: rest, s, Γ, cs, extra, hctx, ⟨hox, hnb, _, hrest⟩, hb, hpos, hrc, hbc => by
    obtain ⟨a, hRx⟩ := hctx.ctxOwn x hox
    have hxN := hctx.lt hRx
    have hctx1 := hctx.upd_none hnb
    have hbc1 : BorCapAll (upd Γ x none) (upd s.R x none) s.H cs :=
      borCapAll_upd_R_none_nonclo hbc (fun ls h => by rw [hox] at h; cases h) hnb
    let s' : CSt := { s with R := upd s.R x none }
    have hrc' : ∀ a', crcOf s'.H a' = crefs N s' a' + (extra a' + if a' = a then 1 else 0) := by
      intro a'
      have ho := owners_upd hxN s.R none a'
      rw [hRx, ind_some_pair] at ho
      have h1 := hrc a'
      unfold crefs at h1 ⊢; simp only [s'] at ho ⊢
      by_cases e : a' = a
      · subst e; simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
    obtain ⟨s1, sls, hbind, hstk, hnxt, hout, hpnd, hctx2, hb2, hpos2, hrc2, hbc2, hbl2⟩ :=
      bindCaps_ok rest s' (upd Γ x none) cs (fun a' => extra a' + if a' = a then 1 else 0)
        hctx1 hrest hb hpos hrc' hbc1
    refine ⟨s1, (a, true) :: sls, by simp [bindCaps, hRx, s', hbind],
      hstk, hnxt, hout, hpnd, hctx2, hb2, hpos2, ?_, hbc2, ?_⟩
    · intro a'
      have h2 := hrc2 a'
      rw [List.count_cons]
      by_cases e : a' = a
      · subst e; simp at h2 ⊢; omega
      · simp [e, Ne.symm e] at h2 ⊢; omega
    · intro b hm
      simp at hm
      exact hbl2 b hm
  | (.cpy, x) :: rest, s, Γ, cs, extra, hctx, ⟨hox, _, _, hrest⟩, hb, hpos, hrc, hbc => by
    have hlive : ∃ a β c, s.R x = some (a, β) ∧ s.H a = some c := by
      rcases hox with ho | ⟨l, hbl⟩
      · obtain ⟨a, ha⟩ := hctx.ctxOwn x ho
        have hpos_a : 1 ≤ crcOf s.H a := by
          have h1 := hrc a; have h2 := owners_pos (hctx.lt ha) ha; unfold crefs at h1; omega
        unfold crcOf at hpos_a
        cases hc : s.H a with
        | none => simp [hc] at hpos_a
        | some c => exact ⟨a, true, c, ha, hc⟩
      · obtain ⟨a, ha, _, hl⟩ := hctx.ctxBor x l hbl
        have hpos_a : 1 ≤ crcOf s.H a := by
          have h1 := hrc a; have h2 := owners_pos (hctx.lt hl) hl; unfold crefs at h1; omega
        unfold crcOf at hpos_a
        cases hc : s.H a with
        | none => simp [hc] at hpos_a
        | some c => exact ⟨a, false, c, ha, hc⟩
    obtain ⟨a, β, c, hRx, hc⟩ := hlive
    have ha : a < s.next := by
      apply Classical.byContradiction; intro hn; rw [hb a (by omega)] at hc; cases hc
    have hnobor : ∀ b, (b, false) ∉ cloPend c := no_borCap_of_own_or_bor_raw hctx hbc hox hRx hc
    let s' : CSt := { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
    have hb' : ∀ a', s'.next ≤ a' → s'.H a' = none := fun a' h' => by
      change s.next ≤ a' at h'; show upd s.H a _ a' = none; rw [upd_other _ _ (by omega)]; exact hb a' h'
    have hpos' : ∀ a' c', s'.H a' = some c' → 1 ≤ c'.rc := fun a' c' h' => by
      change upd s.H a _ a' = some c' at h'
      by_cases e : a' = a
      · subst e; simp at h'; subst h'; show 1 ≤ c.rc + 1; omega
      · rw [upd_other _ _ e] at h'; exact hpos a' c' h'
    have hrc' : ∀ a', crcOf s'.H a' = crefs N s' a' + (extra a' + if a' = a then 1 else 0) := by
      intro a'
      have hf : capRefs s'.H s.next a' = capRefs s.H s.next a' :=
        capRefs_congr (fun q _ => cfldCount_upd_same (c' := { c with rc := c.rc + 1 }) hc rfl a' q)
      have h1 := hrc a'
      show crcOf (upd s.H a (some { c with rc := c.rc + 1 })) a' = _
      rw [crcOf_upd_some]
      unfold crefs at h1 ⊢; simp only [s'] at hf ⊢; rw [hf]
      by_cases e : a' = a
      · subst e; simp [crcOf, hc] at h1 ⊢; omega
      · simp [e] at h1 ⊢; omega
    have hbc' : BorCapAll Γ s'.R s'.H cs := borCapAll_upd_rc hbc hc hnobor (c.rc + 1)
    obtain ⟨s1, sls, hbind, hstk, hnxt, hout, hpnd, hctx2, hb2, hpos2, hrc2, hbc2, hbl2⟩ :=
      bindCaps_ok rest s' Γ cs (fun a' => extra a' + if a' = a then 1 else 0)
        hctx hrest hb' hpos' hrc' hbc'
    refine ⟨s1, (a, true) :: sls, by simp [bindCaps, hRx, hc, s', hbind],
      hstk, hnxt, hout, hpnd, hctx2, hb2, hpos2, ?_, hbc2, ?_⟩
    · intro a'
      have h2 := hrc2 a'
      rw [List.count_cons]
      by_cases e : a' = a
      · subst e; simp at h2 ⊢; omega
      · simp [e, Ne.symm e] at h2 ⊢; omega
    · intro b hm
      simp at hm
      exact hbl2 b hm
  | (.bor, x) :: rest, s, Γ, cs, extra, hctx, ⟨hox, hnm, hrest⟩, hb, hpos, hrc, hbc => by
    obtain ⟨a, hRx⟩ := hctx.ctxOwn x hox
    obtain ⟨s1, sls, hbind, hstk, hnxt, hout, hpnd, hctx2, hb2, hpos2, hrc2, hbc2, hbl2⟩ :=
      bindCaps_ok rest s Γ cs extra hctx hrest hb hpos hrc hbc
    refine ⟨s1, (a, false) :: sls, by simp [bindCaps, hRx, hbind],
      hstk, hnxt, hout, hpnd, hctx2, hb2, hpos2, ?_, hbc2, ?_⟩
    · intro a'
      rw [List.count_cons]; simp [hrc2 a']
    · intro b hm
      simp only [List.mem_cons, Prod.mk.injEq, and_true] at hm
      rcases hm with rfl | hm'
      · exact ⟨x, by simp [borLenders], by simp only [afterCaps]; rw [afterCaps_keep hnm]; exact hox,
               by rw [bindCaps_keep_R hbind hnm]; exact hRx⟩
      · obtain ⟨l, hlm, h1, h2⟩ := hbl2 b hm'
        exact ⟨l, by simp [borLenders, hlm], h1, h2⟩

/-! ## Retaining closure captures and call arguments into a callee frame -/

theorem lookupArgs_ok {N Γ R H cs} (hctx : CCtxOK N Γ R) (hbc : BorCapAll Γ R H cs)
    (hlive : ∀ x a β, R x = some (a, β) → ∃ c, H a = some c) :
    ∀ (args : List Var), (∀ x ∈ args, Γ x = some .own ∨ ∃ l, Γ x = some (.bor l)) →
      ∃ as, lookupArgs R args = some as ∧ as.length = args.length ∧
        ∀ a ∈ as, ∃ c, H a = some c ∧ ∀ b, (b, false) ∉ cloPend c
  | [], _ => ⟨[], rfl, rfl, fun _ h => by cases h⟩
  | x :: xs, hargs => by
    have hx := hargs x (by simp)
    obtain ⟨a, β, hRx⟩ : ∃ a β, R x = some (a, β) := by
      rcases hx with h | ⟨l, h⟩
      · obtain ⟨a, ha⟩ := hctx.ctxOwn x h; exact ⟨a, true, ha⟩
      · obtain ⟨a, ha, _, _⟩ := hctx.ctxBor x l h; exact ⟨a, false, ha⟩
    obtain ⟨c, hc⟩ := hlive x a β hRx
    have hnobor := no_borCap_of_own_or_bor_raw hctx hbc hx hRx hc
    obtain ⟨as, hlu, hlen, has⟩ := lookupArgs_ok hctx hbc hlive xs (fun z hz => hargs z (by simp [hz]))
    refine ⟨a :: as, by simp [lookupArgs, hRx, hlu], by simp [hlen], fun a' ha' => ?_⟩
    simp only [List.mem_cons] at ha'
    rcases ha' with rfl | hm
    · exact ⟨c, hc, hnobor⟩
    · exact has a' hm

theorem retainInto_ok {N : Nat} : ∀ (ps : List (Var × Addr)) (s : CSt) (Rc : Var → Option Slot)
    (Γ : CCtx) (cs : List (CCtx × CFrame)),
    (ps.map Prod.fst).Nodup → (∀ p ∈ ps, p.1 < N ∧ Rc p.1 = none) →
    (∀ p ∈ ps, ∃ c, s.H p.2 = some c ∧ ∀ b, (b, false) ∉ cloPend c) →
    (∀ a, s.next ≤ a → s.H a = none) → (∀ a c, s.H a = some c → 1 ≤ c.rc) →
    (∀ a, crcOf s.H a = owners N s.R a + owners N Rc a + cstkOwners N s.stk a +
                        capRefs s.H s.next a + s.pend.count (a, true)) →
    BorCapAll Γ s.R s.H cs →
    ∃ s1 Rc1, retainInto s Rc ps = some (s1, Rc1) ∧
      s1.R = s.R ∧ s1.stk = s.stk ∧ s1.next = s.next ∧ s1.out = s.out ∧ s1.pend = s.pend ∧
      (∀ p, p ∉ ps.map Prod.fst → Rc1 p = Rc p) ∧
      (∀ p ∈ ps, ∃ a, Rc1 p.1 = some (a, true)) ∧
      (∀ a, s1.next ≤ a → s1.H a = none) ∧ (∀ a c, s1.H a = some c → 1 ≤ c.rc) ∧
      (∀ a, crcOf s1.H a = owners N s1.R a + owners N Rc1 a + cstkOwners N s1.stk a +
                           capRefs s1.H s1.next a + s1.pend.count (a, true)) ∧
      BorCapAll Γ s1.R s1.H cs
  | [], s, Rc, Γ, cs, _, _, _, hb, hpos, hrc, hbc =>
    ⟨s, Rc, rfl, rfl, rfl, rfl, rfl, rfl, (fun _ _ => rfl), (fun _ h => by cases h), hb, hpos, hrc, hbc⟩
  | (p, a) :: rest, s, Rc, Γ, cs, hnd, hpN, hlive, hb, hpos, hrc, hbc => by
    rw [List.map_cons, List.nodup_cons] at hnd
    obtain ⟨hpLt, hRcp⟩ := hpN (p, a) (by simp)
    obtain ⟨c, hc, hnobor⟩ := hlive (p, a) (by simp)
    have ha : a < s.next := by
      apply Classical.byContradiction; intro hn; rw [hb a (by omega)] at hc; cases hc
    let s' : CSt := { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
    let Rc' : Var → Option Slot := upd Rc p (some (a, true))
    have hpN' : ∀ q ∈ rest, q.1 < N ∧ Rc' q.1 = none := fun q hq => by
      have hne : q.1 ≠ p := fun e => hnd.1 (e ▸ List.mem_map.mpr ⟨q, hq, rfl⟩)
      exact ⟨(hpN q (by simp [hq])).1, by simp [Rc', upd_other _ _ hne, (hpN q (by simp [hq])).2]⟩
    have hlive' : ∀ q ∈ rest, ∃ c', s'.H q.2 = some c' ∧ ∀ b, (b, false) ∉ cloPend c' := fun q hq => by
      obtain ⟨cq, hcq, hnbq⟩ := hlive q (by simp [hq])
      by_cases e : q.2 = a
      · subst e; exact ⟨{ c with rc := c.rc + 1 }, by simp [s'], hnobor⟩
      · exact ⟨cq, by simp [s', upd_other _ _ e, hcq], hnbq⟩
    have hb' : ∀ a', s'.next ≤ a' → s'.H a' = none := fun a' h' => by
      change s.next ≤ a' at h'; show upd s.H a _ a' = none; rw [upd_other _ _ (by omega)]; exact hb a' h'
    have hpos' : ∀ a' c', s'.H a' = some c' → 1 ≤ c'.rc := fun a' c' h' => by
      change upd s.H a _ a' = some c' at h'
      by_cases e : a' = a
      · subst e; simp at h'; subst h'; show 1 ≤ c.rc + 1; omega
      · rw [upd_other _ _ e] at h'; exact hpos a' c' h'
    have hrc' : ∀ a', crcOf s'.H a' = owners N s'.R a' + owners N Rc' a' + cstkOwners N s'.stk a' +
        capRefs s'.H s'.next a' + s'.pend.count (a', true) := by
      intro a'
      have hf : capRefs s'.H s.next a' = capRefs s.H s.next a' :=
        capRefs_congr (fun q _ => cfldCount_upd_same (c' := { c with rc := c.rc + 1 }) hc rfl a' q)
      have ho := owners_upd hpLt Rc (some (a, true)) a'
      rw [hRcp, ind_some_pair] at ho
      have h1 := hrc a'
      show crcOf (upd s.H a (some { c with rc := c.rc + 1 })) a' = _
      rw [crcOf_upd_some]; simp only [s', Rc'] at hf ho ⊢; rw [hf]
      by_cases e : a' = a
      · subst e; simp [crcOf, hc] at h1 ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
    have hbc' : BorCapAll Γ s'.R s'.H cs := borCapAll_upd_rc hbc hc hnobor (c.rc + 1)
    obtain ⟨s1, Rc1, hret, hR1, hstk1, hnxt1, hout1, hpnd1, hkeep, hmem, hb1, hpos1, hrc1, hbc1⟩ :=
      retainInto_ok rest s' Rc' Γ cs hnd.2 hpN' hlive' hb' hpos' hrc' hbc'
    refine ⟨s1, Rc1, by simp [retainInto, hc, s', Rc', hret],
      hR1, hstk1, hnxt1, hout1, hpnd1, ?_, ?_, hb1, hpos1, hrc1, hbc1⟩
    · intro q hq
      simp only [List.map_cons, List.mem_cons, not_or] at hq
      rw [hkeep q hq.2]; simp [Rc', upd_other _ _ hq.1]
    · intro q hq
      simp only [List.mem_cons] at hq
      rcases hq with rfl | hq'
      · exact ⟨a, by rw [hkeep p hnd.1]; simp [Rc']⟩
      · exact hmem q hq'

theorem cctxOK_of_retainInto {N : Nat} {ps : List Var} {as : List Addr} {Rc : Var → Option Slot}
    (hlen : ps.length = as.length) (hpN : ∀ p ∈ ps, p < N)
    (hkeep : ∀ p, p ∉ (ps.zip as).map Prod.fst → Rc p = none)
    (hmem : ∀ q ∈ ps.zip as, ∃ a, Rc q.1 = some (a, true)) :
    CCtxOK N (cparamCtx ps) Rc := by
  have hmap : (ps.zip as).map Prod.fst = ps := List.map_fst_zip _ _ (by omega)
  have hcp_iff : ∀ (l : List Var) x, cparamCtx l x = some .own ↔ x ∈ l := by
    intro l; induction l with
    | nil => intro x; simp [cparamCtx, CCtx.empty]
    | cons p ps' ih =>
      intro x; simp only [cparamCtx, List.mem_cons]
      by_cases e : x = p
      · subst e; simp
      · simp [upd_other _ _ e, e, ih x]
  have hcp_none : ∀ (l : List Var) x, x ∉ l → cparamCtx l x = none := by
    intro l; induction l with
    | nil => intro _ _; rfl
    | cons p ps' ih =>
      intro x hx; simp only [List.mem_cons, not_or] at hx
      simp only [cparamCtx, upd_other _ _ hx.1]; exact ih x hx.2
  have hcp_only : ∀ (l : List Var) x t, cparamCtx l x = some t → t = .own := by
    intro l; induction l with
    | nil => intro x t ht; simp [cparamCtx, CCtx.empty] at ht
    | cons p ps' ih =>
      intro x t ht; simp only [cparamCtx] at ht
      by_cases e : x = p
      · subst e; simp at ht; exact ht.symm
      · rw [upd_other _ _ e] at ht; exact ih x t ht
  refine ⟨?_, ?_, ?_, ?_, ?_⟩
  · intro x hx; apply hcp_none ps; intro hm; have := hpN x hm; omega
  · intro x hx
    apply hkeep; rw [hmap]; intro hm
    rw [(hcp_iff ps x).mpr hm] at hx; cases hx
  · intro x hx
    have hm := (hcp_iff ps x).mp hx
    rw [← hmap, List.mem_map] at hm
    obtain ⟨q, hq, hqe⟩ := hm
    rw [← hqe]; exact hmem q hq
  · intro b l hb; have := hcp_only ps b _ hb; cases this
  · intro x ls hx; have := hcp_only ps x _ hx; cases this

/-! ## Per-instruction preservation (`cexec_good`) and `cstep_good` -/

theorem cexec_good {F N Γf Γ Γe s i k cs} (hF : CFnsOK F N)
    (hk : CWT F N Γ (i :: k) Γe) (ht : ctgt Γf s.stk Γe) (hI : CInv N Γ s cs)
    (hfr : CFramesOK F N Γf s.stk cs) (hp : s.pend = []) :
    CGood F N Γf (cexec F N s i k) := by
  cases hk with
  | @alloc _ _ x n _ hx hΓx hk =>
    have hnb := cnoBor_of_not_own hI.ctx (x := x) (by simp [hΓx]) hI.ctx
    have hRx := hI.ctx.ctxNone x hΓx
    refine ⟨_, _, cs, hk, ht, ⟨hI.ctx.upd_own hx hnb s.next, ?_, ?_, ?_, fun _ h => (cnomark hp h).elim, ?_⟩, hfr⟩
    · intro a h; change s.next + 1 ≤ a at h; show upd s.H s.next _ a = none
      rw [upd_other _ _ (by omega)]; exact hI.heapBnd a (by omega)
    · intro a c h; change upd s.H s.next _ a = some c at h
      by_cases e : a = s.next
      · subst e; simp at h; subst h; simp
      · rw [upd_other _ _ e] at h; exact hI.rcPos a c h
    · intro a'
      show crcOf (upd s.H s.next (some ⟨1, n, none⟩)) a' =
        owners N (upd s.R x (some (s.next, true))) a' + cstkOwners N s.stk a' +
          capRefs (upd s.H s.next (some ⟨1, n, none⟩)) (s.next + 1) a' + s.pend.count (a', true)
      have ho := owners_upd hx s.R (some (s.next, true)) a'
      rw [hRx, ind_some_pair] at ho
      have hfs := capRefs_succ (upd s.H s.next (some ⟨1, n, none⟩)) s.next a'
      have hf0 : cfldCount (upd s.H s.next (some ⟨1, n, none⟩)) a' s.next = 0 := by simp [cfldCount, ccellRefs, cloPend]
      have hfc : capRefs (upd s.H s.next (some ⟨1, n, none⟩)) s.next a' = capRefs s.H s.next a' :=
        capRefs_congr (fun q hq => by simp [cfldCount, upd_other _ _ (show q ≠ s.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hI.rcEq a'
      rw [crcOf_upd_some, hfs]; unfold crefs at h1
      by_cases e : a' = s.next
      · subst e
        have h0 : crcOf s.H s.next = 0 := by simp [crcOf, hI.heapBnd s.next (Nat.le_refl _)]
        simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
    · have hbc1 : BorCapAll Γ s.R (upd s.H s.next (some ⟨1, n, none⟩)) cs := by
        intro p c hp' hbm
        by_cases e : p = s.next
        · subst e; simp at hp'; subst hp'; obtain ⟨b, hb'⟩ := hbm; simp [cloPend] at hb'
        · rw [upd_other _ _ e] at hp'; exact hI.borCap p c hp' hbm
      exact borCapAll_upd_R_nonclo hbc1 hΓx (Or.inl rfl) (fun p c hp' ⟨b, hb'⟩ heq => by
        cases heq; simp at hp'; subst hp'; simp [cloPend] at hb')
  | @dup _ _ x y _ hy hΓy hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ : ∃ a β c, s.R x = some (a, β) ∧ s.H a = some c := by
      rcases hΓx with h | ⟨l, h⟩
      · exact hI.slot (by simp [CUsable, h])
      · exact hI.slot (by simp [CUsable, h])
    have hnobor := no_borCap_of_own_or_bor_raw hI.ctx hI.borCap hΓx hRx hc
    simp only [cexec, hRx, hc]
    exact ⟨_, _, cs, hk, ht, cinv_retain hI hp hy hΓy hc hnobor, hfr⟩
  | @mov _ _ x y _ hy hΓy hΓx hnb hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [cexec, hRx]
    have hxN := hI.ctx.lt hRx
    have ctx1 := hI.ctx.upd_none hnb
    have hΓ1y : upd Γ x none y = none := by by_cases e : y = x <;> simp [upd, e, hΓy]
    have hRy := hI.ctx.ctxNone y hΓy
    have hR1y : upd s.R x none y = none := by by_cases e : y = x <;> simp [upd, e, hRy]
    have hnb1 := cnoBor_of_not_own ctx1 (x := y) (by simp [hΓ1y]) ctx1
    refine ⟨_, _, cs, hk, ht, ⟨ctx1.upd_own hy hnb1 a, hI.heapBnd, hI.rcPos, ?_, fun _ h => (cnomark hp h).elim, ?_⟩, hfr⟩
    · intro a'
      show crcOf s.H a' = owners N (upd (upd s.R x none) y (some (a, true))) a' +
        cstkOwners N s.stk a' + capRefs s.H s.next a' + s.pend.count (a', true)
      have ho1 := owners_upd hxN s.R none a'
      have ho2 := owners_upd hy (upd s.R x none) (some (a, true)) a'
      rw [hRx, ind_some_pair] at ho1
      rw [hR1y, ind_some_pair] at ho2
      have h1 := hI.rcEq a'; unfold crefs at h1
      by_cases e : a = a'
      · subst e; simp at ho1 ho2; omega
      · simp [e] at ho1 ho2; omega
    · have hbc1 := borCapAll_upd_R_none_nonclo hI.borCap (fun ls h => by rw [hΓx] at h; cases h) hnb
      exact borCapAll_upd_R_nonclo hbc1 hΓ1y (Or.inl rfl) (fun p c hp' ⟨b, hb'⟩ heq => by
        cases heq; exact no_borCap_of_own_raw hI.borCap hΓx hRx hp' b hb')
  | @drop _ _ x _ hΓx hnb hk =>
    obtain ⟨a, hRx⟩ : ∃ a, s.R x = some (a, true) := by
      rcases hΓx with h | ⟨ls, h⟩
      · exact hI.ctx.ctxOwn x h
      · obtain ⟨a, ha, _⟩ := hI.ctx.ctxClo x ls h; exact ⟨a, ha⟩
    have hxN := hI.ctx.lt hRx
    have hctx' := hI.ctx.upd_none hnb
    have hrc' : ∀ a', crcOf s.H a' = crefs N { s with R := upd s.R x none } a' + (if a' = a then 1 else 0) := by
      intro a'
      have ho := owners_upd hxN s.R none a'
      rw [hRx, ind_some_pair] at ho
      have h1 := hI.rcEq a'; unfold crefs at h1 ⊢; simp only at ho ⊢
      by_cases e : a' = a
      · subst e; simp at ho ⊢; omega
      · simp [e, Ne.symm e] at ho ⊢; omega
    have hbc_live : ∀ c, s.H a = some c → ∀ b, (b, false) ∈ cloPend c →
        1 ≤ owners N (upd s.R x none) b + cstkOwners N s.stk b := by
      intro c hc b hb'
      rcases hI.borCap a c hc ⟨b, hb'⟩ with ⟨⟨y, ls, hΓy, hRy, huniq, _, hbl⟩, _⟩ | ⟨hno, _⟩
      · obtain ⟨l, hlm, hΓl, hRl⟩ := hbl b hb'
        have hlx : l ≠ x := by
          intro e; subst e
          rcases hΓx with ho | ⟨ls', hcl⟩
          · exact hnb.2 y ls hΓy hlm
          · rw [hΓl] at hcl; cases hcl
        have hRl' : upd s.R x none l = some (b, true) := by rw [upd_other _ _ hlx]; exact hRl
        have := owners_pos (hI.ctx.lt hRl) hRl'; omega
      · exact absurd hRx (hno x)
    have hbc_rem : ∀ p c, p ≠ a → s.H p = some c → (∃ b, (b, false) ∈ cloPend c) →
        (BorCapFrame (upd Γ x none) (upd s.R x none) p c ∧ ∀ cf ∈ cs, ∀ y, cf.2.R y ≠ some (p, true)) ∨
        ((∀ y, upd s.R x none y ≠ some (p, true)) ∧
         ∃ cf ∈ cs, BorCapFrame cf.1 cf.2.R p c ∧
           ∀ cf' ∈ cs, cf' ≠ cf → ∀ y, cf'.2.R y ≠ some (p, true)) := by
      intro p c hpa hp' hbm
      rcases hI.borCap p c hp' hbm with ⟨⟨y, ls, hΓy, hRy, huniq, hrc1, hbl⟩, hstk⟩ | ⟨hno, hstk⟩
      · left
        have hyx : y ≠ x := by intro e; subst e; rw [hRx] at hRy; cases hRy; exact hpa rfl
        refine ⟨⟨y, ls, by rw [upd_other _ _ hyx]; exact hΓy, by rw [upd_other _ _ hyx]; exact hRy, ?_, hrc1, ?_⟩, hstk⟩
        · intro z hzy; by_cases e : z = x
          · subst e; simp
          · rw [upd_other _ _ e]; exact huniq z hzy
        · intro b hb'
          obtain ⟨l, hlm, hΓl, hRl⟩ := hbl b hb'
          have hlx : l ≠ x := by
            intro e; subst e
            rcases hΓx with ho | ⟨ls', hcl⟩
            · exact hnb.2 y ls hΓy hlm
            · rw [hΓl] at hcl; cases hcl
          exact ⟨l, hlm, by rw [upd_other _ _ hlx]; exact hΓl, by rw [upd_other _ _ hlx]; exact hRl⟩
      · right
        refine ⟨fun z => by by_cases e : z = x <;> simp [upd, e, hno z], hstk⟩
    have hbc_dec : ∀ c, s.H a = some c → ¬ c.rc ≤ 1 → ∀ b, (b, false) ∉ cloPend c := by
      intro c hc hgt b hb'
      rcases hI.borCap a c hc ⟨b, hb'⟩ with ⟨⟨_, _, _, _, _, hrc1, _⟩, _⟩ | ⟨hno, _⟩
      · omega
      · exact hno x hRx
    obtain ⟨s', hrel, hI', _, hst, _, _⟩ :=
      crelease_ok (s := { s with R := upd s.R x none }) hctx' hI.heapBnd hI.rcPos hrc'
        (fun _ h => (cnomark hp h).elim) hbc_live hbc_rem hbc_dec
    simp only [cexec, hRx, hrel]
    exact ⟨_, _, cs, hk, hst ▸ ht, hI', hst ▸ hfr⟩
  | @borrow _ _ b x _ hb hΓb hΓx hk =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    simp only [cexec, hRx]
    have hRb := hI.ctx.ctxNone b hΓb
    have hxb : x ≠ b := by intro e; subst e; rw [hΓb] at hΓx; cases hΓx
    have hnb := cnoBor_of_not_own hI.ctx (x := b) (by simp [hΓb]) hI.ctx
    refine ⟨_, _, cs, hk, ht, ⟨hI.ctx.upd_bor hb hnb hxb hΓx hRx, hI.heapBnd, hI.rcPos, ?_,
      fun _ h => (cnomark hp h).elim, ?_⟩, hfr⟩
    · intro a'
      show crcOf s.H a' = owners N (upd s.R b (some (a, false))) a' + cstkOwners N s.stk a' +
        capRefs s.H s.next a' + s.pend.count (a', true)
      have ho := owners_upd hb s.R (some (a, false)) a'
      rw [hRb, ind_some_pair] at ho
      have h1 := hI.rcEq a'; unfold crefs at h1
      simp at ho; omega
    · exact borCapAll_upd_R_nonclo hI.borCap hΓb (Or.inr ⟨x, rfl⟩) (fun _ _ _ _ heq => by cases heq)
  | @endb _ _ b l _ hΓb hk =>
    obtain ⟨a, hRb, _, _⟩ := hI.ctx.ctxBor b l hΓb
    simp only [cexec, hRb]
    have hbN := hI.ctx.lt hRb
    have hnb := cnoBor_of_not_own hI.ctx (x := b) (by simp [hΓb]) hI.ctx
    refine ⟨_, _, cs, hk, ht, ⟨hI.ctx.upd_none hnb, hI.heapBnd, hI.rcPos, ?_,
      fun _ h => (cnomark hp h).elim, ?_⟩, hfr⟩
    · intro a'
      show crcOf s.H a' = owners N (upd s.R b none) a' + cstkOwners N s.stk a' +
        capRefs s.H s.next a' + s.pend.count (a', true)
      have ho := owners_upd hbN s.R none a'
      rw [hRb, ind_some_pair] at ho
      have h1 := hI.rcEq a'; unfold crefs at h1
      simp at ho; omega
    · exact borCapAll_upd_R_none_nonclo hI.borCap (fun ls h => by rw [hΓb] at h; cases h) hnb
  | print hΓx hk =>
    obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hΓx
    simp only [cexec, hRx, hc]
    exact ⟨_, _, cs, hk, ht, ⟨hI.ctx, hI.heapBnd, hI.rcPos, hI.rcEq, hI.mark, hI.borCap⟩, hfr⟩
  | @mkClo _ _ dst f caps _ hcaps hdst hΓd hk =>
    obtain ⟨s1, sls, hbind, hstk, hnxt, hout, hpnd, hctx1, hb1, hpos1, hrc1, hbc1, hbl1⟩ :=
      bindCaps_ok caps s Γ cs (fun _ => 0) hI.ctx hcaps hI.heapBnd hI.rcPos
        (fun a => by simp [hI.rcEq a]) hI.borCap
    simp only [cexec, hbind]
    have hRd := hctx1.ctxNone dst hΓd
    have hnbd := cnoBor_of_not_own hctx1 (x := dst) (by simp [hΓd]) hctx1
    let envCell : CCell := ⟨1, 0, some (f, sls)⟩
    let ty : CTy := if borLenders caps = [] then CTy.own else CTy.clo (borLenders caps)
    have hctx2 : CCtxOK N (upd (afterCaps Γ caps) dst (some ty)) (upd s1.R dst (some (s1.next, true))) := by
      by_cases hbl_nil : borLenders caps = []
      · simp only [ty, hbl_nil, if_true]
        exact hctx1.upd_own hdst hnbd s1.next
      · simp only [ty, hbl_nil, if_false]
        exact hctx1.upd_clo hdst hnbd hΓd (fun l hl => borLenders_afterCaps_own caps Γ hcaps l hl) s1.next
    refine ⟨_, _, cs, hk, hstk ▸ ht, ⟨hctx2, ?_, ?_, ?_, fun _ h => (cnomark (hpnd ▸ hp) h).elim, ?_⟩, hstk ▸ hfr⟩
    · intro a h; change s1.next + 1 ≤ a at h; show upd s1.H s1.next _ a = none
      rw [upd_other _ _ (by omega)]; exact hb1 a (by omega)
    · intro a c h; change upd s1.H s1.next _ a = some c at h
      by_cases e : a = s1.next
      · subst e; simp at h; subst h; simp
      · rw [upd_other _ _ e] at h; exact hpos1 a c h
    · intro a'
      show crcOf (upd s1.H s1.next (some envCell)) a' =
        owners N (upd s1.R dst (some (s1.next, true))) a' + cstkOwners N s1.stk a' +
          capRefs (upd s1.H s1.next (some envCell)) (s1.next + 1) a' + s1.pend.count (a', true)
      have ho := owners_upd hdst s1.R (some (s1.next, true)) a'
      rw [hRd, ind_some_pair] at ho
      have hfs := capRefs_succ (upd s1.H s1.next (some envCell)) s1.next a'
      have hf0 : cfldCount (upd s1.H s1.next (some envCell)) a' s1.next = sls.count (a', true) := by
        simp [cfldCount, ccellRefs, cloPend, envCell]
      have hfc : capRefs (upd s1.H s1.next (some envCell)) s1.next a' = capRefs s1.H s1.next a' :=
        capRefs_congr (fun q hq => by simp [cfldCount, upd_other _ _ (show q ≠ s1.next by omega)])
      rw [hf0, hfc] at hfs
      have h1 := hrc1 a'
      rw [crcOf_upd_some, hfs]; unfold crefs at h1
      by_cases e : a' = s1.next
      · subst e
        have h0 : crcOf s1.H s1.next = 0 := by simp [crcOf, hb1 s1.next (Nat.le_refl _)]
        simp [envCell] at h1 ho ⊢; omega
      · simp [e, Ne.symm e] at h1 ho ⊢; omega
    · intro p c hp' hbm
      change upd s1.H s1.next (some envCell) p = some c at hp'
      by_cases ep : p = s1.next
      · subst ep; simp at hp'; subst hp'
        obtain ⟨b0, hb0⟩ := hbm
        simp only [cloPend, envCell] at hb0
        obtain ⟨l0, hl0, _, _⟩ := hbl1 b0 hb0
        have hbl_ne : borLenders caps ≠ [] := by intro h; rw [h] at hl0; cases hl0
        left
        refine ⟨⟨dst, borLenders caps, by simp [ty, hbl_ne], by simp, ?_, rfl, ?_⟩, ?_⟩
        · intro y hyd hRy
          change upd s1.R dst (some (s1.next, true)) y = some (s1.next, true) at hRy
          rw [upd_other _ _ hyd] at hRy
          have hlt := hctx1.lt hRy
          have hlive_n : crcOf s1.H s1.next ≥ 1 := by
            have h1 := hrc1 s1.next; have h2 := owners_pos hlt hRy; unfold crefs at h1; omega
          simp [crcOf, hb1 s1.next (Nat.le_refl _)] at hlive_n
        · intro b hb'
          simp only [cloPend, envCell] at hb'
          obtain ⟨l, hlm, hΓl, hRl⟩ := hbl1 b hb'
          have hld : l ≠ dst := by intro e; rw [e, hΓd] at hΓl; cases hΓl
          exact ⟨l, hlm, by show upd (afterCaps Γ caps) dst _ l = _; rw [upd_other _ _ hld]; exact hΓl, by show upd s1.R dst _ l = _; rw [upd_other _ _ hld]; exact hRl⟩
        · intro cf hcf y hRy
          have hstk1 := (hstk ▸ hfr).stkOwners_of_mem cf hcf y s1.next hRy
          have hlive_n : crcOf s1.H s1.next ≥ 1 := by
            have h1 := hrc1 s1.next; unfold crefs at h1; omega
          simp [crcOf, hb1 s1.next (Nat.le_refl _)] at hlive_n
      · rw [upd_other _ _ ep] at hp'
        rcases hbc1 p c hp' hbm with ⟨⟨y, ls, hΓy, hRy, huniq, hrc_c, hbl⟩, hstk_p⟩ | ⟨hno, hstk_p⟩
        · left
          have hyd : y ≠ dst := by intro e; rw [e, hΓd] at hΓy; cases hΓy
          refine ⟨⟨y, ls, by show upd (afterCaps Γ caps) dst _ y = _; rw [upd_other _ _ hyd]; exact hΓy, by show upd s1.R dst _ y = _; rw [upd_other _ _ hyd]; exact hRy, ?_, hrc_c, ?_⟩, hstk_p⟩
          · intro z hzy; by_cases e : z = dst
            · rw [e]; simp [Ne.symm ep]
            · show upd s1.R dst _ z ≠ _; rw [upd_other _ _ e]; exact huniq z hzy
          · intro b hb'
            obtain ⟨l, hlm, hΓl, hRl⟩ := hbl b hb'
            have hld : l ≠ dst := by intro e; rw [e, hΓd] at hΓl; cases hΓl
            exact ⟨l, hlm, by show upd (afterCaps Γ caps) dst _ l = _; rw [upd_other _ _ hld]; exact hΓl, by show upd s1.R dst _ l = _; rw [upd_other _ _ hld]; exact hRl⟩
        · right
          refine ⟨fun z => by
            by_cases e : z = dst
            · rw [e]; simp [Ne.symm ep]
            · show upd s1.R dst _ z ≠ _; rw [upd_other _ _ e]; exact hno z, hstk_p⟩
  | @callClo _ _ dst clo args _ hdst hΓd hclo hargs hk =>
    obtain ⟨a, β, c, hRclo, hc⟩ := hI.slot hclo
    obtain ⟨as, hlu, hlen_a, has⟩ := lookupArgs_ok hI.ctx hI.borCap (fun x a β h => hI.live_slot h) args hargs
    simp only [cexec, hRclo, hc]
    cases hcc : c.clo with
    | none => trivial
    | some fc =>
      obtain ⟨f, caps⟩ := fc
      simp only [hlu]
      cases hf : F f with
      | none => trivial
      | some fd =>
        simp only
        by_cases hlen : fd.params.length = (caps.map Prod.fst ++ as).length
        · rw [if_pos hlen]
          obtain ⟨hnd, hpN, hbody⟩ := hF f fd hf
          have hmap : (fd.params.zip (caps.map Prod.fst ++ as)).map Prod.fst = fd.params :=
            List.map_fst_zip _ _ (by omega)
          have hlive_all : ∀ q ∈ fd.params.zip (caps.map Prod.fst ++ as),
              ∃ cq, s.H q.2 = some cq ∧ ∀ b, (b, false) ∉ cloPend cq := by
            intro q hq
            have hq2 := (List.of_mem_zip hq).2
            rw [List.mem_append] at hq2
            rcases hq2 with hc_mem | ha_mem
            · rw [List.mem_map] at hc_mem
              obtain ⟨⟨b, βb⟩, hbm, heqb⟩ := hc_mem
              simp only at heqb; rw [← heqb]
              obtain ⟨cb, hcb⟩ := hI.live_cap hfr hc (by simp only [cloPend, hcc]; exact hbm)
              refine ⟨cb, hcb, fun b' hb' => ?_⟩
              rcases hI.borCap b cb hcb ⟨b', hb'⟩ with ⟨⟨y, ls, hΓy, hRy, huniq, hrc1, _⟩, hstk_y⟩ | ⟨hno, cf, hcf, ⟨y, ls, hΓy, hRy, huniq, hrc1, _⟩, hstk_cf⟩
              · cases βb with
                | true =>
                  have h1 := owners_pos (hI.ctx.lt hRy) hRy
                  have hpos_c : 0 < (cloPend c).count (b, true) := List.count_pos_iff.mpr (by simp [cloPend, hcc, hbm])
                  have h2 := capRefs_pos (H := s.H) (a := b) (hI.lt_next hc) (by simp only [cfldCount, ccellRefs, hc]; omega)
                  have h3 := hI.rcEq b; simp [crcOf, hcb, crefs] at h3; omega
                | false =>
                  rcases hI.borCap a c hc ⟨b, by simp [cloPend, hcc, hbm]⟩ with ⟨⟨_, _, _, _, _, _, hbl⟩, _⟩ | ⟨_, cf', hcf', ⟨_, _, _, _, _, _, hbl⟩, _⟩
                  · obtain ⟨l, _, hΓl, hRl⟩ := hbl b (by simp [cloPend, hcc, hbm])
                    exact no_borCap_of_own_raw hI.borCap hΓl hRl hcb b' hb'
                  · obtain ⟨l, _, _, hRl⟩ := hbl b (by simp [cloPend, hcc, hbm])
                    have h1 := owners_pos (hI.ctx.lt hRy) hRy
                    have h2 := hfr.stkOwners_of_mem cf' hcf' l b hRl
                    have h3 := hI.rcEq b; simp [crcOf, hcb, crefs] at h3; omega
              · cases βb with
                | true =>
                  have h1 := hfr.stkOwners_of_mem cf hcf y b hRy
                  have hpos_c : 0 < (cloPend c).count (b, true) := List.count_pos_iff.mpr (by simp [cloPend, hcc, hbm])
                  have h2 := capRefs_pos (H := s.H) (a := b) (hI.lt_next hc) (by simp only [cfldCount, ccellRefs, hc]; omega)
                  have h3 := hI.rcEq b; simp [crcOf, hcb, crefs] at h3; omega
                | false =>
                  rcases hI.borCap a c hc ⟨b, by simp [cloPend, hcc, hbm]⟩ with ⟨⟨_, _, _, _, _, _, hbl⟩, _⟩ | ⟨_, cf', hcf', ⟨_, _, _, _, _, _, hbl⟩, _⟩
                  · obtain ⟨l, _, _, hRl⟩ := hbl b (by simp [cloPend, hcc, hbm])
                    have h1 := owners_pos (hI.ctx.lt hRl) hRl
                    have h2 := hfr.stkOwners_of_mem cf hcf y b hRy
                    have h3 := hI.rcEq b; simp [crcOf, hcb, crefs] at h3; omega
                  · obtain ⟨l, _, hΓl, hRl⟩ := hbl b (by simp [cloPend, hcc, hbm])
                    by_cases ecf : cf' = cf
                    · subst ecf
                      have hly : l ≠ y := by intro e; subst e; rw [hΓl] at hΓy; cases hΓy
                      exact huniq l hly hRl
                    · exact hstk_cf cf' hcf' ecf l hRl
            · exact has q.2 ha_mem
          obtain ⟨s1, Rc1, hret, hR1, hstk1, hnxt1, hout1, hpnd1, hkeep, hmem, hb1, hpos1, hrc1, hbc1⟩ :=
            retainInto_ok (fd.params.zip (caps.map Prod.fst ++ as)) s (fun _ => none) Γ cs
              (by rw [hmap]; exact hnd)
              (fun q hq => ⟨hpN q.1 (List.of_mem_zip hq).1, rfl⟩)
              hlive_all hI.heapBnd hI.rcPos
              (fun a' => by
                have h1 := hI.rcEq a'; unfold crefs at h1
                have h0 : owners N (fun _ => none) a' = 0 := by simp [owners]
                omega)
              hI.borCap
          simp only [hret]
          have hctx_c : CCtxOK N (cparamCtx fd.params) Rc1 :=
            cctxOK_of_retainInto hlen hpN (fun p hp' => hkeep p hp') hmem
          refine ⟨cparamCtx fd.params, CCtx.dead, (Γ, ⟨s1.R, k, dst⟩) :: cs, hbody, rfl,
            ⟨hctx_c, hb1, hpos1, ?_, fun _ h => (cnomark (hpnd1 ▸ hp) h).elim, ?_⟩, ?_⟩
          · intro a'
            have h1 := hrc1 a'
            show crcOf s1.H a' = owners N Rc1 a' + (owners N s1.R a' + cstkOwners N s1.stk a') +
              capRefs s1.H s1.next a' + s1.pend.count (a', true)
            omega
          · intro p cp hcp hbm
            have hno_Rc : ∀ y, Rc1 y ≠ some (p, true) := by
              intro y hRy
              by_cases hm : y ∈ (fd.params.zip (caps.map Prod.fst ++ as)).map Prod.fst
              · -- y was bound to some q.2 from ps
                have hmem_Rc : ∀ (ps : List (Var × Addr)) (s0 : CSt) (Rc0 : Var → Option Slot),
                    (∀ y, Rc0 y ≠ some (p, true)) → (∀ q ∈ ps, q.2 ≠ p) →
                    ∀ {s' Rc'}, retainInto s0 Rc0 ps = some (s', Rc') → ∀ y, Rc' y ≠ some (p, true) := by
                  intro ps
                  induction ps with
                  | nil => intro s0 Rc0 h0 _ s' Rc' hr; simp [retainInto] at hr; rcases hr with ⟨rfl, rfl⟩; exact h0
                  | cons q qs ih =>
                    intro s0 Rc0 h0 hne s' Rc' hr
                    simp only [retainInto] at hr
                    split at hr <;> try cases hr
                    apply ih _ (upd Rc0 q.1 (some (q.2, true))) ?_ (fun z hz => hne z (by simp [hz])) hr
                    intro z; by_cases e : z = q.1
                    · subst e; simp [hne q (by simp)]
                    · rw [upd_other _ _ e]; exact h0 z
                have hne_p : ∀ q ∈ fd.params.zip (caps.map Prod.fst ++ as), q.2 ≠ p := by
                  intro q hq heq
                  subst heq
                  obtain ⟨cq, hcq, hnbq⟩ := hlive_all q hq
                  -- s1.H q.2 and s.H q.2 have the same cloPend (retainInto only changes rc)
                  have hclo_eq : ∀ (ps : List (Var × Addr)) (s0 : CSt) (Rc0 : Var → Option Slot)
                      {s' Rc'}, retainInto s0 Rc0 ps = some (s', Rc') →
                      ∀ a c0 c', s0.H a = some c0 → s'.H a = some c' → c'.clo = c0.clo := by
                    intro ps
                    induction ps with
                    | nil => intro s0 Rc0 s' Rc' hr a c0 c' h0 h'; simp [retainInto] at hr; rcases hr with ⟨rfl, rfl⟩; rw [h0] at h'; cases h'; rfl
                    | cons z zs ih =>
                      intro s0 Rc0 s' Rc' hr a c0 c' h0 h'
                      simp only [retainInto] at hr
                      split at hr <;> try cases hr
                      rename_i cz hcz
                      by_cases ea : a = z.2
                      · subst ea; rw [h0] at hcz; cases hcz
                        exact ih _ _ hr z.2 { c0 with rc := c0.rc + 1 } c' (by simp) h'
                      · exact ih _ _ hr a c0 c' (by show upd s0.H z.2 _ a = some c0; rw [upd_other _ _ ea]; exact h0) h'
                  have heq_clo := hclo_eq _ s (fun _ => none) hret q.2 cq cp hcq hcp
                  obtain ⟨b0, hb0⟩ := hbm
                  exact hnbq b0 (by unfold cloPend at hb0 ⊢; rw [← heq_clo]; exact hb0)
                exact hmem_Rc _ s (fun _ => none) (fun _ => by simp) hne_p hret y hRy
              · rw [hkeep y hm] at hRy; cases hRy
            right
            refine ⟨hno_Rc, ?_⟩
            rcases hbc1 p cp hcp hbm with ⟨hbcf, hstk_p⟩ | ⟨hno1, cf, hcf, hbcf, hstk_cf⟩
            · refine ⟨(Γ, ⟨s1.R, k, dst⟩), by simp, hbcf, fun cf' hcf' hne => ?_⟩
              simp only [List.mem_cons] at hcf'
              rcases hcf' with rfl | hcf''
              · exact absurd rfl hne
              · exact hstk_p cf' hcf''
            · refine ⟨cf, by simp [hcf], hbcf, fun cf' hcf' hne => ?_⟩
              simp only [List.mem_cons] at hcf'
              rcases hcf' with rfl | hcf''
              · exact hno1
              · exact hstk_cf cf' hcf'' hne
          · exact ⟨rfl, hdst, hΓd, ⟨Γe, hk, hstk1 ▸ ht⟩, hR1 ▸ hI.ctx, hstk1 ▸ hfr⟩
        · rw [if_neg hlen]; trivial
  | @ret _ _ x _ hown hnb =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hown
    have hxN := hI.ctx.lt hRx
    have hno_false : ∀ y a', s.R y ≠ some (a', false) := by
      intro y a' hRy
      cases hg : Γ y with
      | none => rw [hI.ctx.ctxNone y hg] at hRy; cases hRy
      | some t =>
        cases t with
        | own => obtain ⟨a'', h''⟩ := hI.ctx.ctxOwn y hg; rw [h''] at hRy; cases hRy
        | bor l => exact hnb.1 y l hg
        | clo ls => exact hnb.2 y ls hg
    cases hst : s.stk with
    | cons f fs =>
      cases cs with
      | nil => rw [hst] at hfr; exact hfr.elim
      | cons cf cs' =>
        obtain ⟨Γc, f'⟩ := cf
        rw [hst] at hfr
        obtain ⟨heqf, hdN, hΓcd, ⟨Γe', hkf, htf⟩, hctxf, hfr'⟩ := hfr
        subst f'
        simp only [cexec, hRx, hst]
        have hRd := hctxf.ctxNone _ hΓcd
        have hnbd := cnoBor_of_not_own hctxf (x := f.dst) (by simp [hΓcd]) hctxf
        have ho1 := owners_upd hdN f.R (some (a, true))
        refine ⟨upd Γc f.dst (some .own), Γe', cs', hkf, htf,
          ⟨hctxf.upd_own hdN hnbd a, hI.heapBnd, hI.rcPos, ?_, ?_, ?_⟩, hfr'⟩
        · intro a'
          show crcOf s.H a' = owners N (upd f.R f.dst (some (a, true))) a' + cstkOwners N fs a' +
            capRefs s.H s.next a' + (slots N (upd s.R x none) ++ s.pend).count (a', true)
          rw [hp, List.append_nil, count_slots_true]
          have h1 := hI.rcEq a'; unfold crefs at h1
          rw [hst, hp] at h1; simp only [cstkOwners, List.count_nil] at h1
          have ho1' := ho1 a'; rw [hRd, ind_some_pair] at ho1'
          have ho2 := owners_upd hxN s.R none a'; rw [hRx, ind_some_pair] at ho2
          by_cases e : a = a'
          · subst e; simp at ho1' ho2; omega
          · simp [e] at ho1' ho2; omega
        · intro a' h
          change (a', false) ∈ slots N (upd s.R x none) ++ s.pend at h
          rw [hp, List.append_nil, mem_slots] at h
          obtain ⟨y, _, hy⟩ := h
          by_cases e : y = x
          · subst e; simp at hy
          · rw [upd_other _ _ e] at hy; exact (hno_false y a' hy).elim
        · intro p cp hcp hbm
          rcases hI.borCap p cp hcp hbm with ⟨⟨y, ls, hΓy, _, _, _, _⟩, _⟩ | ⟨hno_s, cf0, hcf0, hbcf0, hstk0⟩
          · exact (hnb.2 y ls hΓy).elim
          · have hap : a ≠ p := fun e => by subst e; exact hno_s x hRx
            simp only [List.mem_cons] at hcf0
            rcases hcf0 with rfl | hcf0'
            · left
              obtain ⟨y, ls, hΓy, hRy, huniq, hrc1, hbl⟩ := hbcf0
              dsimp only at hΓy hRy huniq hbl
              have hyd : y ≠ f.dst := by intro e; rw [e, hΓcd] at hΓy; cases hΓy
              refine ⟨⟨y, ls, by show upd Γc f.dst _ y = _; rw [upd_other _ _ hyd]; exact hΓy, by show upd f.R f.dst _ y = _; rw [upd_other _ _ hyd]; exact hRy, ?_, hrc1, ?_⟩, ?_⟩
              · intro z hzy; by_cases e : z = f.dst
                · rw [e]; simp [hap]
                · show upd f.R f.dst _ z ≠ _; rw [upd_other _ _ e]; exact huniq z hzy
              · intro b hb'
                obtain ⟨l, hlm, hΓl, hRl⟩ := hbl b hb'
                have hld : l ≠ f.dst := by intro e; rw [e, hΓcd] at hΓl; cases hΓl
                exact ⟨l, hlm, by show upd Γc f.dst _ l = _; rw [upd_other _ _ hld]; exact hΓl, by show upd f.R f.dst _ l = _; rw [upd_other _ _ hld]; exact hRl⟩
              · intro cf' hcf' z hRz
                by_cases ecf : cf' = (Γc, f)
                · subst ecf
                  have h1 := owners_pos (hctxf.lt hRy) hRy
                  have h2 := hfr'.stkOwners_of_mem (Γc, f) hcf' z p hRz
                  have h3 := hI.rcEq p; unfold crefs crcOf at h3; rw [hcp, hst] at h3; simp only [cstkOwners] at h3
                  omega
                · exact hstk0 cf' (by simp [hcf']) ecf z hRz
            · right
              refine ⟨fun z => by
                by_cases e : z = f.dst
                · rw [e]; simp [hap]
                · show upd f.R f.dst _ z ≠ _; rw [upd_other _ _ e]
                  exact hstk0 (Γc, f) (by simp) (by
                    intro e'; subst e'
                    obtain ⟨y, _, _, hRy, _, hrc1, _⟩ := hbcf0
                    dsimp only at hRy
                    have h1 := owners_pos (hctxf.lt hRy) hRy
                    have h2 := hfr'.stkOwners_of_mem (Γc, f) hcf0' y p hRy
                    have h3 := hI.rcEq p; unfold crefs crcOf at h3; rw [hcp, hst] at h3; simp only [cstkOwners] at h3
                    omega) z,
                cf0, hcf0', hbcf0, fun cf' hcf' hne => hstk0 cf' (by simp [hcf']) hne⟩
    | nil =>
      cases cs with
      | cons _ _ => rw [hst] at hfr; exact hfr.elim
      | nil =>
        simp only [cexec, hRx, hst]
        refine ⟨CCtx.empty, CCtx.empty, [], .nil, Or.inr rfl,
          ⟨CCtxOK.mk (fun _ _ => rfl) (fun _ _ => rfl) (fun _ h => by cases h) (fun _ _ h => by cases h) (fun _ _ h => by cases h),
           hI.heapBnd, hI.rcPos, ?_, ?_, ?_⟩, trivial⟩
        · intro a'
          show crcOf s.H a' = owners N (fun _ => none) a' + cstkOwners N [] a' +
            capRefs s.H s.next a' + (slots N s.R ++ s.pend).count (a', true)
          rw [hp, List.append_nil, count_slots_true]
          have h1 := hI.rcEq a'; unfold crefs at h1
          rw [hst, hp] at h1
          have h0 : owners N (fun _ => none) a' = 0 := by
            unfold owners; rw [List.countP_eq_zero]; intro _ _; simp
          have hc0 : cstkOwners N [] a' = 0 := rfl
          have hnil : ([] : List Slot).count (a', true) = 0 := rfl
          omega
        · intro a' h
          change (a', false) ∈ slots N s.R ++ s.pend at h
          rw [hp, List.append_nil, mem_slots] at h
          obtain ⟨y, _, hy⟩ := h
          exact (hno_false y a' hy).elim
        · intro p cp hcp hbm
          rcases hI.borCap p cp hcp hbm with ⟨⟨y, ls, hΓy, _, _, _, _⟩, _⟩ | ⟨_, cf, hcf, _, _⟩
          · exact (hnb.2 y ls hΓy).elim
          · cases hcf

theorem cstep_good {F N Γf c} (hF : CFnsOK F N) (h : CGood F N Γf c) : CGood F N Γf (cstep F N c) := by
  cases c with
  | err => exact h.elim
  | abort => trivial
  | run s k =>
    obtain ⟨Γ, Γe, cs, hk, ht, hI, hfr⟩ := h
    cases hp : s.pend with
    | cons sl ps =>
      obtain ⟨a, β⟩ := sl
      cases β with
      | true =>
        have hrc' : ∀ a', crcOf s.H a' = crefs N { s with pend := ps } a' + (if a' = a then 1 else 0) := by
          intro a'
          have h1 := hI.rcEq a'; unfold crefs at h1 ⊢
          rw [hp, List.count_cons] at h1
          by_cases e : a' = a
          · subst e; simp at h1 ⊢; omega
          · simp [e, Ne.symm e] at h1 ⊢; omega
        have hbc_live : ∀ c, s.H a = some c → ∀ b, (b, false) ∈ cloPend c →
            1 ≤ owners N s.R b + cstkOwners N s.stk b :=
          fun c hc b hb' => CInv.borCap_of_mark hfr hI.borCap hI.ctx hc hb'
        have hbc_dec : ∀ c, s.H a = some c → ¬ c.rc ≤ 1 → ∀ b, (b, false) ∉ cloPend c := by
          intro c hc hgt b hb'
          rcases hI.borCap a c hc ⟨b, hb'⟩ with ⟨⟨_, _, _, _, _, hrc1, _⟩, _⟩ | ⟨_, _, _, ⟨_, _, _, _, _, hrc1, _⟩, _⟩ <;> omega
        obtain ⟨s', hrel, hI', _, hst, _, _⟩ :=
          crelease_ok (s := { s with pend := ps }) hI.ctx hI.heapBnd hI.rcPos hrc'
            (fun a' h' => hI.mark a' (by rw [hp]; simp [h']))
            hbc_live (fun p cp _ hp' hbm => hI.borCap p cp hp' hbm) hbc_dec
        simp only [cstep, hp, hrel]
        exact ⟨Γ, Γe, cs, hk, hst ▸ ht, hI', hst ▸ hfr⟩
      | false =>
        simp only [cstep, hp]
        refine ⟨Γ, Γe, cs, hk, ht, ⟨hI.ctx, hI.heapBnd, hI.rcPos, ?_, ?_, hI.borCap⟩, hfr⟩
        · intro a'
          have h1 := hI.rcEq a'; unfold crefs at h1 ⊢
          rw [hp, List.count_cons] at h1; simp at h1; exact h1
        · intro a' h'; exact hI.mark a' (by rw [hp]; simp [h'])
    | nil =>
      cases k with
      | nil =>
        cases hst : s.stk with
        | nil => simp only [cstep, hp, hst]; exact ⟨Γ, Γe, cs, hk, hst ▸ ht, hI, hst ▸ hfr⟩
        | cons f fs =>
          cases hk
          rw [hst] at ht; change Γ = CCtx.dead at ht; subst ht
          have := hI.ctx.bnd N (Nat.le_refl _); simp [CCtx.dead] at this
      | cons i k' =>
        simp only [cstep, hp]
        exact cexec_good hF hk ht hI hfr hp

theorem cgood_init {F N Γf P} (hP : CWT F N CCtx.empty P Γf) : CGood F N Γf (CConf.init P) := by
  refine ⟨CCtx.empty, Γf, [], hP, Or.inl rfl, ⟨?_, ?_, ?_, ?_, ?_, ?_⟩, trivial⟩
  · exact CCtxOK.mk (fun _ _ => rfl) (fun _ _ => rfl) (fun _ h => by cases h) (fun _ _ h => by cases h) (fun _ _ h => by cases h)
  · intro _ _; rfl
  · intro _ _ h; cases h
  · intro a; simp [crcOf, crefs, owners, cstkOwners, capRefs, sumOver, CSt.init]
  · intro _ h; cases h
  · intro _ _ h _; cases h

theorem cgood_stepN {F N Γf} (hF : CFnsOK F N) :
    ∀ (n : Nat) {c : CConf}, CGood F N Γf c → CGood F N Γf (cstepN F N n c)
  | 0, _, h => h
  | n + 1, _, h => cgood_stepN hF n (cstep_good hF h)

/-- **INV-1 / THM-1 for Closures:** a well-typed program with closures (captures by
    `bor`/`cpy`/`mov`, environment cells, calls, and drops) never hits a memory error. -/
theorem clo_no_memory_error {F : CFnTab} {N : Nat} {Γf : CCtx} {P : List CStmt}
    (hF : CFnsOK F N) (hP : CWT F N CCtx.empty P Γf) (n : Nat) :
    cstepN F N n (CConf.init P) ≠ CConf.err := by
  intro h
  have hg := cgood_stepN hF n (cgood_init hP)
  rw [h] at hg; exact hg

/-- **Refcount invariant for Closures:** in every reachable state, every live cell's
    `rc` equals the total owning references to it (running frame + caller stack +
    live closure environment cells + pending drop glue), and every slot in every
    frame points at a live cell. -/
theorem clo_rc_invariant {F : CFnTab} {N : Nat} {Γf : CCtx} {P : List CStmt}
    (hF : CFnsOK F N) (hP : CWT F N CCtx.empty P Γf) (n : Nat) {s : CSt} {k : List CStmt}
    (h : cstepN F N n (CConf.init P) = CConf.run s k) :
    (∀ a c, s.H a = some c → c.rc = crefs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧
    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) := by
  have hg := cgood_stepN hF n (cgood_init hP)
  rw [h] at hg
  obtain ⟨_, _, cs, _, _, hI, hfr⟩ := hg
  refine ⟨fun a c hc => ⟨?_, hI.rcPos a c hc⟩, fun x a β hx => hI.live_slot hx,
    fun f hf x a β hx => hI.live_stk (hfr.slot_owned f hf x a β hx)⟩
  have := hI.rcEq a; simp [crcOf, hc] at this; exact this

/-! ## THM-ELISION for Closures (`clo_elision_sound`)

Pure-ARC translation `carcL` / `carcF`: turns `borrow` to `dup`, `endb` to `drop`,
and borrowed captures `(.bor, x)` to copy captures `(.cpy, x)`. We prove that for
every well-typed closure program, every step of the elided machine is matched by
1 or 2 steps of the pure-ARC machine with identical observable output and status
(and no memory error). -/

def carcCap : Mode × Var → Mode × Var
  | (.bor, x) => (.cpy, x)
  | c => c

def carcS : CStmt → CStmt
  | .borrow d x => .dup d x
  | .endb x => .drop x
  | .mkClo d f caps => .mkClo d f (caps.map carcCap)
  | s => s

def carcL (k : List CStmt) : List CStmt := k.map carcS

def carcF (F : CFnTab) : CFnTab :=
  fun f => (F f).map fun fd => { fd with body := carcL fd.body }

def ctr (sl : Slot) : Slot := (sl.1, true)

def ctrCell (c : CCell) (e : Nat) : CCell :=
  { c with rc := c.rc + e, clo := c.clo.map fun fc => (fc.1, fc.2.map ctr) }

def ctrFrame (f : CFrame) : CFrame :=
  { f with R := fun x => (f.R x).map ctr, k := carcL f.k }

theorem cbors_upd {N : Nat} {x : Var} (hx : x < N) (R : Var → Option Slot) (v : Option Slot) (a : Addr) :
    bors N (upd R x v) a + (if R x = some (a, false) then 1 else 0) =
    bors N R a + (if v = some (a, false) then 1 else 0) :=
  bors_upd hx R v a

theorem cbors_pos {N : Nat} {R : Var → Option Slot} {x a : Nat}
    (hx : x < N) (h : R x = some (a, false)) : 1 ≤ bors N R a := by
  unfold bors
  have : 0 < (List.range N).countP (fun y => decide (R y = some (a, false))) :=
    List.countP_pos_iff.mpr ⟨x, List.mem_range.mpr hx, by simp [h]⟩
  omega

theorem ccapBors_upd_same {H : Addr → Option CCell} {n a : Nat} (ha : a < n) (c1 c2 : CCell)
    (hclo : c1.clo = c2.clo) (h0 : H a = some c1) (a' : Addr) :
    capBors (upd H a (some c2)) n a' = capBors H n a' := by
  apply capBors_congr; intro p _
  by_cases ep : p = a
  · subst ep; simp [cborCount, ccellBors, h0, cloPend, hclo]
  · simp [cborCount, upd_other _ _ ep]

theorem ccapBors_upd_none {H : Addr → Option CCell} {n a : Nat} (ha : a < n) (c : CCell)
    (h0 : H a = some c) (a' : Addr) :
    capBors (upd H a none) n a' + (cloPend c).count (a', false) = capBors H n a' := by
  have h1 := capBors_upd ha H none a'
  simp only [cborCount, ccellBors, h0, upd_same] at h1; omega

theorem ccapBors_alloc {H : Addr → Option CCell} {n : Nat} (c : CCell) (a' : Addr) :
    capBors (upd H n (some c)) (n + 1) a' = capBors H n a' + (cloPend c).count (a', false) := by
  rw [capBors_succ]
  have h1 : capBors (upd H n (some c)) n a' = capBors H n a' := by
    apply capBors_congr; intro p hp
    have hpn : p ≠ n := by omega
    simp [cborCount, upd_other _ _ hpn]
  rw [h1]; simp [cborCount, ccellBors]

theorem ccapBors_pos {H : Addr → Option CCell} {n a : Nat} (h : 1 ≤ capBors H n a) :
    ∃ p < n, ∃ c, H p = some c ∧ (a, false) ∈ cloPend c := by
  unfold capBors at h
  have : ∀ l : List Nat, 1 ≤ sumOver l (cborCount H a) →
      ∃ p ∈ l, ∃ c, H p = some c ∧ (a, false) ∈ cloPend c := by
    intro l; induction l with
    | nil => simp [sumOver]
    | cons x xs ih =>
      intro hl; simp only [sumOver] at hl
      cases hx : H x with
      | none =>
        simp [cborCount, hx] at hl; obtain ⟨p, hp, c, hcp, hm⟩ := ih (by omega)
        exact ⟨p, List.Mem.tail _ hp, c, hcp, hm⟩
      | some c =>
        simp only [cborCount, ccellBors, hx] at hl
        by_cases hc : 1 ≤ (cloPend c).count (a, false)
        · exact ⟨x, by simp, c, hx, List.count_pos_iff.mp (by omega)⟩
        · obtain ⟨p, hp, c', hcp, hm⟩ := ih (by omega)
          exact ⟨p, List.Mem.tail _ hp, c', hcp, hm⟩
  obtain ⟨p, hp, c, hcp, hm⟩ := this (List.range n) h
  exact ⟨p, List.mem_range.mp hp, c, hcp, hm⟩

theorem cstkBors_pos {N : Nat} {stk : List CFrame} {a : Addr}
    (h : 1 ≤ cstkBors N stk a) : ∃ f ∈ stk, ∃ x, x < N ∧ f.R x = some (a, false) := by
  induction stk with
  | nil => simp [cstkBors] at h
  | cons f fs ih =>
    simp only [cstkBors] at h
    by_cases hf : 1 ≤ bors N f.R a
    · obtain ⟨x, hx, hfx⟩ := List.countP_pos_iff.mp (show 0 < bors N f.R a by omega)
      simp only [List.mem_range, decide_eq_true_eq] at hx hfx
      exact ⟨f, by simp, x, hx, hfx⟩
    · obtain ⟨g, hg, x, hx, hgx⟩ := ih (by omega)
      exact ⟨g, List.Mem.tail _ hg, x, hx, hgx⟩

theorem cexc_zero {F N Γf Γ cs} {s : CSt} {a : Addr}
    (hctx : CCtxOK N Γ s.R) (hbc : BorCapAll Γ s.R s.H cs)
    (hmark : ∀ a, (a, false) ∈ s.pend → 1 ≤ owners N s.R a + cstkOwners N s.stk a)
    (hfr : CFramesOK F N Γf s.stk cs)
    (h0 : owners N s.R a + cstkOwners N s.stk a = 0) : cexc N s a = 0 := by
  have hb : bors N s.R a = 0 := by
    unfold bors; rw [List.countP_eq_zero]
    intro x _ hx; simp only [decide_eq_true_eq] at hx
    cases hg : Γ x with
    | none => rw [hctx.ctxNone x hg] at hx; cases hx
    | some t =>
      cases t with
      | own => obtain ⟨a', ha'⟩ := hctx.ctxOwn x hg; rw [ha'] at hx; cases hx
      | bor l =>
        obtain ⟨a', h1, _, h3⟩ := hctx.ctxBor x l hg
        rw [h1] at hx; cases hx
        have := owners_pos (hctx.lt h3) h3; omega
      | clo ls => obtain ⟨a', ha', _⟩ := hctx.ctxClo x ls hg; rw [ha'] at hx; cases hx
  have hs : cstkBors N s.stk a = 0 := by
    apply Classical.byContradiction; intro hn
    obtain ⟨f, hf, x, _, hfx⟩ := cstkBors_pos (show 1 ≤ cstkBors N s.stk a by omega)
    have := hfr.slot_owned f hf x a false hfx
    omega
  have hc : capBors s.H s.next a = 0 := by
    apply Classical.byContradiction; intro hn
    obtain ⟨p, _, cp, hcp, hbm⟩ := ccapBors_pos (show 1 ≤ capBors s.H s.next a by omega)
    have := CInv.borCap_of_mark hfr hbc hctx hcp hbm
    omega
  have hp : s.pend.count (a, false) = 0 := by
    apply Classical.byContradiction; intro hn
    have := hmark a (List.count_pos_iff.mp (by omega))
    omega
  unfold cexc; omega

structure CSimSt (N : Nat) (s t : CSt) : Prop where
  next : t.next = s.next
  out : t.out = s.out
  pend : t.pend = s.pend.map ctr
  R : ∀ x, t.R x = (s.R x).map ctr
  stk : t.stk = s.stk.map ctrFrame
  H : ∀ a, t.H a = (s.H a).map fun c => ctrCell c (cexc N s a)

def CSimConf (N : Nat) : CConf → CConf → Prop
  | .run s k, .run t l => CSimSt N s t ∧ l = carcL k
  | .abort, .abort => True
  | .err, .err => True
  | _, _ => False

theorem CSimConf.obs_eq {N c d} (h : CSimConf N c d) : d.obs = c.obs := by
  cases c <;> cases d <;> try exact h.elim
  · rename_i s k t l
    obtain ⟨hS, rfl⟩ := h
    cases k <;> cases hp : s.pend <;> simp [CConf.obs, hS.out, hS.pend, hp, carcL]
  · rfl
  · rfl

theorem cstepN_add {F N m n c} : cstepN F N (m + n) c = cstepN F N n (cstepN F N m c) := by
  induction m generalizing c with
  | zero => simp [cstepN]
  | succ m ih => simp [Nat.succ_add, cstepN, ih]

theorem slots_map_ctr {N : Nat} {R : Var → Option Slot}
    (hno : ∀ y a, R y ≠ some (a, false)) :
    slots N (fun x => (R x).map ctr) = (slots N R).map ctr := by
  unfold slots
  induction List.range N with
  | nil => rfl
  | cons x xs ih =>
    simp only [List.filterMap_cons]
    cases hx : R x with
    | none => simp [ih]
    | some sl =>
      obtain ⟨a, β⟩ := sl
      cases β with
      | true => simp [ctr, ih]
      | false => exact (hno x a hx).elim

theorem capsOK_lt {N : Nat} :
    ∀ (caps : List (Mode × Var)) (Γ : CCtx),
      (∀ x, N ≤ x → Γ x = none) → CapsOK Γ caps → ∀ m x, (m, x) ∈ caps → x < N := by
  intro caps
  induction caps with
  | nil => intro _ _ _ _ _ h; cases h
  | cons cap rest ih =>
    intro Γ hbnd hcaps m' y hm
    rcases cap with ⟨m, x⟩
    simp only [List.mem_cons, Prod.mk.injEq] at hm
    cases m with
    | mov =>
      obtain ⟨hΓx, _, _, hrest⟩ := hcaps
      rcases hm with ⟨_, rfl⟩ | hm'
      · apply Classical.byContradiction; intro hn; rw [hbnd y (by omega)] at hΓx; cases hΓx
      · exact ih (upd Γ x none) (fun z hz => by
          by_cases e : z = x
          · subst e; simp
          · show upd Γ x none z = none; rw [upd_other _ _ e]; exact hbnd z hz) hrest m' y hm'
    | cpy =>
      obtain ⟨hox, _, _, hrest⟩ := hcaps
      rcases hm with ⟨_, rfl⟩ | hm'
      · apply Classical.byContradiction; intro hn
        rcases hox with ho | ⟨l, hbl⟩ <;> rw [hbnd y (by omega)] at * <;> cases ‹_›
      · exact ih Γ hbnd hrest m' y hm'
    | bor =>
      obtain ⟨hΓx, _, hrest⟩ := hcaps
      rcases hm with ⟨_, rfl⟩ | hm'
      · apply Classical.byContradiction; intro hn; rw [hbnd y (by omega)] at hΓx; cases hΓx
      · exact ih Γ hbnd hrest m' y hm'

theorem crelease_sim {N : Nat} {s s' t : CSt} {a : Addr} {c : CCell}
    (hbnd : ∀ a', s.next ≤ a' → s.H a' = none)
    (hS : CSimSt N s t) (hc : s.H a = some c)
    (hb : c.rc ≤ 1 → cexc N s a = 0)
    (hr : crelease s a = some s') :
    ∃ t', crelease t a = some t' ∧ CSimSt N s' t' := by
  have ha : a < s.next := by
    apply Classical.byContradiction; intro hn; rw [hbnd a (by omega)] at hc; cases hc
  have hct : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
  unfold crelease at hr ⊢
  simp only [hc] at hr
  simp only [hct]
  by_cases hle : c.rc ≤ 1
  · have h0 := hb hle
    rw [if_pos hle] at hr; cases hr
    rw [if_pos (by simp [ctrCell]; omega)]
    have hE : ∀ a', cexc N { s with H := upd s.H a none, pend := cloPend c ++ s.pend } a' = cexc N s a' := by
      intro a'; unfold cexc; simp only [List.count_append]
      have hcb := ccapBors_upd_none ha c hc a'
      omega
    refine ⟨_, rfl, hS.next, hS.out, ?_, hS.R, hS.stk, ?_⟩
    · show cloPend (ctrCell c (cexc N s a)) ++ t.pend = (cloPend c ++ s.pend).map ctr
      rw [List.map_append, hS.pend]
      congr 1; unfold cloPend ctrCell; cases c.clo <;> simp
    · intro a'; rw [hE a']
      by_cases e : a' = a
      · subst e; simp
      · show upd t.H a none a' = (upd s.H a none a').map _
        rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'
  · rw [if_neg hle] at hr; cases hr
    rw [if_neg (by simp [ctrCell]; omega)]
    have hE : ∀ a', cexc N { s with H := upd s.H a (some { c with rc := c.rc - 1 }) } a' = cexc N s a' := by
      intro a'; unfold cexc
      rw [ccapBors_upd_same ha c { c with rc := c.rc - 1 } rfl hc a']
    refine ⟨_, rfl, hS.next, hS.out, hS.pend, hS.R, hS.stk, ?_⟩
    intro a'; rw [hE a']
    by_cases e : a' = a
    · subst e; simp only [upd_same, Option.map_some', Option.some.injEq, ctrCell]
      congr 1; omega
    · show upd t.H a _ a' = (upd s.H a _ a').map _
      rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'

theorem bindCaps_sim {N : Nat} :
    ∀ (caps : List (Mode × Var)) (s t s1 : CSt) (sls : List Slot)
      (extra : Addr → Nat),
      (∀ x, t.R x = (s.R x).map ctr) →
      (∀ a, t.H a = (s.H a).map fun c => ctrCell c (cexc N s a + extra a)) →
      t.next = s.next → t.out = s.out → t.pend = s.pend.map ctr →
      t.stk = s.stk.map ctrFrame →
      (∀ a c, s.H a = some c → a < s.next) →
      (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) →
      (∀ m x, (m, x) ∈ caps → x < N) →
      bindCaps s caps = some (s1, sls) →
      ∃ t1, bindCaps t (caps.map carcCap) = some (t1, sls.map ctr) ∧
        (∀ x, t1.R x = (s1.R x).map ctr) ∧
        (∀ a, t1.H a = (s1.H a).map fun c => ctrCell c (cexc N s1 a + extra a + sls.count (a, false))) ∧
        t1.next = s1.next ∧ t1.out = s1.out ∧ t1.pend = s1.pend.map ctr ∧
        t1.stk = s1.stk.map ctrFrame := by
  intro caps
  induction caps with
  | nil =>
    intro s t s1 sls extra hR hH hnxt hout hpnd hstk _ _ _ hbind
    simp only [bindCaps, Option.some.injEq, Prod.mk.injEq] at hbind
    obtain ⟨rfl, rfl⟩ := hbind
    exact ⟨t, rfl, hR, fun a => by simpa using hH a, hnxt, hout, hpnd, hstk⟩
  | cons cap rest ih =>
    intro s t s1 sls extra hR hH hnxt hout hpnd hstk hbnd hlive hcapsN hbind
    rcases cap with ⟨m, x⟩
    have hxN : x < N := hcapsN m x (by simp)
    have hrestN : ∀ m' y, (m', y) ∈ rest → y < N := fun m' y hm => hcapsN m' y (List.Mem.tail _ hm)
    cases m with
    | mov =>
      simp only [bindCaps] at hbind
      cases hRx : s.R x with
      | none => simp [hRx] at hbind
      | some sl =>
        obtain ⟨a, β⟩ := sl
        cases β with
        | false => simp [hRx] at hbind
        | true =>
          simp only [hRx] at hbind
          cases hrec : bindCaps { s with R := upd s.R x none } rest with
          | none => simp [hrec] at hbind
          | some p =>
            obtain ⟨s', sls'⟩ := p
            simp only [hrec, Option.some.injEq, Prod.mk.injEq] at hbind
            obtain ⟨rfl, rfl⟩ := hbind
            have htRx : t.R x = some (a, true) := by rw [hR x, hRx]; rfl
            have hE : ∀ a', cexc N { s with R := upd s.R x none } a' = cexc N s a' := by
              intro a'; unfold cexc
              have h1 := cbors_upd hxN s.R none a'; rw [hRx] at h1; simp only [Option.some.injEq, Prod.mk.injEq, Bool.true_eq_false, and_false, ↓reduceIte, reduceCtorEq, Nat.add_zero] at h1; simp only [h1]
            obtain ⟨t1, ht1, hR1, hH1, hnxt1, hout1, hpnd1, hstk1⟩ :=
              ih { s with R := upd s.R x none } { t with R := upd t.R x none } s' sls' extra
                (fun y => by
                  by_cases e : y = x
                  · subst e; simp
                  · simp [upd_other _ _ e, hR y])
                (fun a' => by rw [hE a']; exact hH a')
                hnxt hout hpnd hstk hbnd
                (fun y b β' hy => by
                  by_cases e : y = x
                  · subst e; simp at hy
                  · change upd s.R x none y = some (b, β') at hy; rw [upd_other _ _ e] at hy; exact hlive y b β' hy)
                hrestN hrec
            refine ⟨t1, ?_, hR1, ?_, hnxt1, hout1, hpnd1, hstk1⟩
            · simp [carcCap, bindCaps, htRx, ht1, ctr]
            · intro a'; simpa [List.count_cons] using hH1 a'
    | cpy =>
      simp only [bindCaps] at hbind
      cases hRx : s.R x with
      | none => simp [hRx] at hbind
      | some sl =>
        obtain ⟨a, β⟩ := sl
        simp only [hRx] at hbind
        cases hc : s.H a with
        | none => simp [hc] at hbind
        | some c =>
          simp only [hc] at hbind
          cases hrec : bindCaps { s with H := upd s.H a (some { c with rc := c.rc + 1 }) } rest with
          | none => simp [hrec] at hbind
          | some p =>
            obtain ⟨s', sls'⟩ := p
            simp only [hrec, Option.some.injEq, Prod.mk.injEq] at hbind
            obtain ⟨rfl, rfl⟩ := hbind
            have htRx : t.R x = some (a, true) := by rw [hR x, hRx]; rfl
            have htc : t.H a = some (ctrCell c (cexc N s a + extra a)) := by rw [hH a, hc]; rfl
            have ha := hbnd a c hc
            have hE : ∀ a', cexc N { s with H := upd s.H a (some { c with rc := c.rc + 1 }) } a' = cexc N s a' := by
              intro a'; unfold cexc; rw [ccapBors_upd_same ha c { c with rc := c.rc + 1 } rfl hc a']
            obtain ⟨t1, ht1, hR1, hH1, hnxt1, hout1, hpnd1, hstk1⟩ :=
              ih { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
                { t with H := upd t.H a (some { ctrCell c (cexc N s a + extra a) with rc := (ctrCell c (cexc N s a + extra a)).rc + 1 }) }
                s' sls' extra hR
                (fun a' => by
                  rw [hE a']
                  by_cases e : a' = a
                  · subst e; simp only [upd_same, Option.map_some', Option.some.injEq, ctrCell]; congr 1; omega
                  · show upd t.H a _ a' = (upd s.H a _ a').map _; rw [upd_other _ _ e, upd_other _ _ e]; exact hH a')
                hnxt hout hpnd hstk
                (fun a' c' h' => by
                  by_cases e : a' = a
                  · subst e; exact ha
                  · change upd s.H a _ a' = some c' at h'; rw [upd_other _ _ e] at h'; exact hbnd a' c' h')
                (fun y b β' hy => by
                  obtain ⟨cb, hcb⟩ := hlive y b β' hy
                  by_cases e : b = a
                  · subst e; exact ⟨{ c with rc := c.rc + 1 }, by simp⟩
                  · exact ⟨cb, by show upd s.H a _ b = _; rw [upd_other _ _ e]; exact hcb⟩)
                hrestN hrec
            refine ⟨t1, ?_, hR1, ?_, hnxt1, hout1, hpnd1, hstk1⟩
            · simp [carcCap, bindCaps, htRx, htc, ht1, ctr]
            · intro a'; simpa [List.count_cons] using hH1 a'
    | bor =>
      simp only [bindCaps] at hbind
      cases hRx : s.R x with
      | none => simp [hRx] at hbind
      | some sl =>
        obtain ⟨a, β⟩ := sl
        simp only [hRx] at hbind
        cases hrec : bindCaps s rest with
        | none => simp [hrec] at hbind
        | some p =>
          obtain ⟨s', sls'⟩ := p
          simp only [hrec, Option.some.injEq, Prod.mk.injEq] at hbind
          obtain ⟨rfl, rfl⟩ := hbind
          obtain ⟨c, hc⟩ := hlive x a β hRx
          have htRx : t.R x = some (a, true) := by rw [hR x, hRx]; rfl
          have htc : t.H a = some (ctrCell c (cexc N s a + extra a)) := by rw [hH a, hc]; rfl
          let extra' : Addr → Nat := fun a' => extra a' + if a' = a then 1 else 0
          obtain ⟨t1, ht1, hR1, hH1, hnxt1, hout1, hpnd1, hstk1⟩ :=
            ih s { t with H := upd t.H a (some { ctrCell c (cexc N s a + extra a) with rc := (ctrCell c (cexc N s a + extra a)).rc + 1 }) }
              s' sls' extra' hR
              (fun a' => by
                by_cases e : a' = a
                · subst e; simp only [upd_same, hc, Option.map_some', Option.some.injEq, ctrCell, extra', if_pos rfl]; congr 1
                · show upd t.H a _ a' = _; rw [upd_other _ _ e, hH a']; simp [extra', e])
              hnxt hout hpnd hstk hbnd hlive hrestN hrec
          refine ⟨t1, ?_, hR1, ?_, hnxt1, hout1, hpnd1, hstk1⟩
          · simp [carcCap, bindCaps, htRx, htc, ht1, ctr]
          · intro a'; rw [hH1 a']
            congr 1; funext c'; simp only [ctrCell, extra', List.count_cons]
            by_cases e : a' = a
            · subst e; simp; omega
            · simp [e, Ne.symm e]

theorem lookupArgs_sim {R1 R2 : Var → Option Slot} (hR : ∀ x, R2 x = (R1 x).map ctr) :
    ∀ (args : List Var) (as : List Addr),
      lookupArgs R1 args = some as → lookupArgs R2 args = some as := by
  intro args
  induction args with
  | nil => intro as h; exact h
  | cons x xs ih =>
    intro as h; simp only [lookupArgs] at h ⊢
    cases hx : R1 x with
    | none => simp [hx] at h
    | some sl =>
      simp only [hx, hR x, Option.map_some', ctr] at h ⊢
      cases hrec : lookupArgs R1 xs with
      | none => simp [hrec] at h
      | some bs => simp [hrec, ih bs hrec] at h ⊢; exact h

theorem retainInto_sim {N : Nat} :
    ∀ (ps : List (Var × Addr)) (s t s1 : CSt) (Rc1 Rc2 : Var → Option Slot) (Rc1' : Var → Option Slot),
      (∀ x, Rc2 x = (Rc1 x).map ctr) →
      CSimSt N s t →
      (∀ a c, s.H a = some c → a < s.next) →
      retainInto s Rc1 ps = some (s1, Rc1') →
      ∃ t1 Rc2', retainInto t Rc2 ps = some (t1, Rc2') ∧
        (∀ x, Rc2' x = (Rc1' x).map ctr) ∧ CSimSt N s1 t1 := by
  intro ps
  induction ps with
  | nil =>
    intro s t s1 Rc1 Rc2 Rc1' hRc hS _ hr
    simp only [retainInto, Option.some.injEq, Prod.mk.injEq] at hr
    obtain ⟨rfl, rfl⟩ := hr
    exact ⟨t, Rc2, rfl, hRc, hS⟩
  | cons p rest ih =>
    intro s t s1 Rc1 Rc2 Rc1' hRc hS hbnd hr
    obtain ⟨v, a⟩ := p
    simp only [retainInto] at hr
    cases hc : s.H a with
    | none => simp [hc] at hr
    | some c =>
      simp only [hc] at hr
      have ha := hbnd a c hc
      have htc : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
      have hE : ∀ a', cexc N { s with H := upd s.H a (some { c with rc := c.rc + 1 }) } a' = cexc N s a' := by
        intro a'; unfold cexc; rw [ccapBors_upd_same ha c { c with rc := c.rc + 1 } rfl hc a']
      have hS' : CSimSt N { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
          { t with H := upd t.H a (some { ctrCell c (cexc N s a) with rc := (ctrCell c (cexc N s a)).rc + 1 }) } :=
        ⟨hS.next, hS.out, hS.pend, hS.R, hS.stk, fun a' => by
          rw [hE a']
          by_cases e : a' = a
          · subst e; simp only [upd_same, Option.map_some', Option.some.injEq, ctrCell]; congr 1; omega
          · show upd t.H a _ a' = (upd s.H a _ a').map _; rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'⟩
      obtain ⟨t1, Rc2', hret, hRc', hS1⟩ :=
        ih _ _ s1 (upd Rc1 v (some (a, true))) (upd Rc2 v (some (a, true))) Rc1'
          (fun x => by
            by_cases e : x = v
            · subst e; simp [ctr]
            · simp [upd_other _ _ e, hRc x])
          hS'
          (fun a' c' h' => by
            by_cases e : a' = a
            · subst e; exact ha
            · change upd s.H a _ a' = some c' at h'; rw [upd_other _ _ e] at h'; exact hbnd a' c' h')
          hr
      exact ⟨t1, Rc2', by simp [retainInto, htc, hret], hRc', hS1⟩

theorem csim_step {F N Γf c d} (hF : CFnsOK F N) (hg : CGood F N Γf c) (hS : CSimConf N c d) :
    ∃ m, CSimConf N (cstep F N c) (cstepN (carcF F) N m d) := by
  cases c with
  | err => exact hg.elim
  | abort =>
    cases d <;> try exact hS.elim
    exact ⟨1, by simp [cstepN, cstep, CSimConf]⟩
  | run s k =>
    cases d <;> try exact hS.elim
    rename_i t l
    obtain ⟨hS, rfl⟩ := hS
    obtain ⟨Γ, Γe, cs, hk, ht, hI, hfr⟩ := hg
    cases hp : s.pend with
    | cons sl ps =>
      obtain ⟨a, β⟩ := sl
      have htp : t.pend = (a, true) :: ps.map ctr := by rw [hS.pend, hp]; rfl
      cases β with
      | true =>
        have hlive : ∃ c, s.H a = some c := by
          have h1 := hI.rcEq a; unfold crefs at h1; rw [hp, List.count_cons] at h1; simp at h1
          unfold crcOf at h1; cases hc : s.H a with | none => simp [hc] at h1; omega | some c => exact ⟨c, rfl⟩
        obtain ⟨c, hc⟩ := hlive
        have hrc_s' : ∀ a', crcOf s.H a' = crefs N { s with pend := ps } a' + (if a' = a then 1 else 0) := by
          intro a'; have h1 := hI.rcEq a'; unfold crefs at h1 ⊢; rw [hp, List.count_cons] at h1
          by_cases e : a' = a
          · subst e; simp at h1 ⊢; omega
          · simp [e, Ne.symm e] at h1 ⊢; omega
        have hb0 : c.rc ≤ 1 → cexc N { s with pend := ps } a = 0 := by
          intro hle
          have h1 := hrc_s' a; simp only [crcOf, hc, crefs, ↓reduceIte] at h1
          exact cexc_zero (s := { s with pend := ps }) hI.ctx hI.borCap (fun a' h' => hI.mark a' (by rw [hp]; simp [h'])) hfr (by dsimp only; omega)
        have hE_eq : ∀ a', cexc N { s with pend := ps } a' = cexc N s a' := by
          intro a'; unfold cexc; rw [hp, List.count_cons]; simp
        have hS' : CSimSt N { s with pend := ps } { t with pend := ps.map ctr } :=
          ⟨hS.next, hS.out, rfl, hS.R, hS.stk, fun a' => by rw [hE_eq a']; exact hS.H a'⟩
        have hrel_s : ∃ s', crelease { s with pend := ps } a = some s' := by
          unfold crelease; simp [hc]; split <;> exact ⟨_, rfl⟩
        obtain ⟨s', hs'⟩ := hrel_s
        obtain ⟨t', ht', hSt'⟩ := crelease_sim (s := { s with pend := ps }) hI.heapBnd hS' hc hb0 hs'
        refine ⟨1, ?_⟩
        simp only [cstepN, cstep, hp, htp, hs', ht', CSimConf]
        exact ⟨hSt', trivial⟩
      | false =>
        have hown : 1 ≤ owners N s.R a + cstkOwners N s.stk a := hI.mark a (by rw [hp]; simp)
        have hlive : ∃ c, s.H a = some c := by
          have h1 := hI.rcEq a; unfold crefs crcOf at h1
          cases hc : s.H a with | none => simp [hc] at h1; omega | some c => exact ⟨c, rfl⟩
        obtain ⟨c, hc⟩ := hlive
        have hpos := hI.rcPos a c hc
        have ha : a < s.next := by
          apply Classical.byContradiction; intro hn; rw [hI.heapBnd a (by omega)] at hc; cases hc
        have hct : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
        have hexc : 1 ≤ cexc N s a := by unfold cexc; rw [hp, List.count_cons]; simp; omega
        have hE : ∀ a', cexc N { s with pend := ps } a' + (if a' = a then 1 else 0) = cexc N s a' := by
          intro a'; unfold cexc; rw [hp, List.count_cons]
          by_cases e : a' = a
          · subst e; simp; omega
          · simp [e, Ne.symm e]
        refine ⟨1, ?_⟩
        simp only [cstepN, cstep, hp, htp, crelease, hct]
        rw [if_neg (by simp [ctrCell]; omega)]
        refine ⟨⟨hS.next, hS.out, rfl, hS.R, hS.stk, fun a' => ?_⟩, rfl⟩
        have hEa := hE a'
        by_cases e : a' = a
        · subst e; simp only [↓reduceIte] at hEa; simp only [upd_same, hc, Option.map_some', Option.some.injEq, ctrCell]; congr 1; omega
        · simp only [e, ↓reduceIte, Nat.add_zero] at hEa
          show upd t.H a _ a' = (s.H a').map _
          rw [upd_other _ _ e, hS.H a']; congr 1; funext c'; simp only [ctrCell]; congr 1; omega
    | nil =>
      have htp : t.pend = [] := by rw [hS.pend, hp]; rfl
      cases k with
      | nil =>
        cases hst : s.stk with
        | nil =>
          have htst : t.stk = [] := by rw [hS.stk, hst]; rfl
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, hst, htst, carcL, List.map_nil, CSimConf]
          exact ⟨hS, trivial⟩
        | cons f fs =>
          cases hk; rw [hst] at ht; change Γ = CCtx.dead at ht; subst ht
          have := hI.ctx.bnd N (Nat.le_refl _); simp [CCtx.dead] at this
      | cons i k' =>
        cases hk with
        | @alloc _ _ dst v _ hdst hΓd hk' =>
          have hE : ∀ a', cexc N { s with H := upd s.H s.next (some ⟨1, v, none⟩), R := upd s.R dst (some (s.next, true)), pend := [], next := s.next + 1 } a' = cexc N s a' := by
            intro a'; unfold cexc; dsimp only; rw [hp]
            have h1 := cbors_upd hdst s.R (some (s.next, true)) a'
            rw [hI.ctx.ctxNone dst hΓd] at h1; simp at h1
            have h2 := ccapBors_alloc (H := s.H) (n := s.next) ⟨1, v, none⟩ a'
            simp [cloPend] at h2; omega
          have hE_n : cexc N s s.next = 0 := by
            apply cexc_zero hI.ctx hI.borCap hI.mark hfr
            have h1 := hI.rcEq s.next; simp [crcOf, hI.heapBnd s.next (Nat.le_refl _), crefs] at h1; omega
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, CSimConf]
          refine ⟨⟨by simp [hS.next], hS.out, rfl, fun x => by
              by_cases e : x = dst
              · subst e; simp [ctr, hS.next]
              · simp [upd_other _ _ e, hS.R x],
            hS.stk, fun a' => ?_⟩, trivial⟩
          rw [hE a']
          by_cases e : a' = s.next
          · subst e; simp [hS.next, ctrCell, hE_n]
          · show upd t.H t.next _ a' = (upd s.H s.next _ a').map _
            rw [hS.next, upd_other _ _ e, upd_other _ _ e]; exact hS.H a'
        | @dup _ _ x dst _ hdst hΓd hox hk' =>
          obtain ⟨a, β, c, hRx, hc⟩ := hI.slot (x := x) (by rcases hox with h | ⟨l, h⟩ <;> simp [CUsable, h])
          have ha : a < s.next := by
            apply Classical.byContradiction; intro hn; rw [hI.heapBnd a (by omega)] at hc; cases hc
          have htRx : t.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
          have htc : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
          have hE : ∀ a', cexc N { s with H := upd s.H a (some { c with rc := c.rc + 1 }), R := upd s.R dst (some (a, true)), pend := [] } a' = cexc N s a' := by
            intro a'; unfold cexc; dsimp only; rw [hp]
            have h1 := cbors_upd hdst s.R (some (a, true)) a'
            rw [hI.ctx.ctxNone dst hΓd] at h1; simp at h1
            rw [ccapBors_upd_same ha c { c with rc := c.rc + 1 } rfl hc a']; omega
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRx, hc, htRx, htc, CSimConf]
          refine ⟨⟨hS.next, hS.out, rfl, fun y => by
              by_cases e : y = dst
              · subst e; simp [ctr]
              · simp [upd_other _ _ e, hS.R y],
            hS.stk, fun a' => ?_⟩, trivial⟩
          rw [hE a']
          by_cases e : a' = a
          · subst e; simp only [upd_same, Option.map_some', Option.some.injEq, ctrCell]; congr 1; omega
          · show upd t.H a _ a' = (upd s.H a _ a').map _
            rw [upd_other _ _ e, upd_other _ _ e]; exact hS.H a'
        | @mov _ _ x dst _ hdst hΓd hΓx _ hk' =>
          obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
          have hxN := hI.ctx.lt hRx
          have htRx : t.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
          have hE : ∀ a', cexc N { s with R := upd (upd s.R x none) dst (some (a, true)), pend := [] } a' = cexc N s a' := by
            intro a'; unfold cexc; dsimp only; rw [hp]
            have h1 := cbors_upd hxN s.R none a'; rw [hRx] at h1; simp at h1
            have h2 := cbors_upd hdst (upd s.R x none) (some (a, true)) a'
            have hdx : dst ≠ x := fun e => by rw [e, hΓx] at hΓd; cases hΓd
            rw [upd_other _ _ hdx, hI.ctx.ctxNone dst hΓd] at h2; simp at h2; omega
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRx, htRx, CSimConf]
          refine ⟨⟨hS.next, hS.out, rfl, fun y => by
              by_cases ed : y = dst
              · subst ed; simp [ctr]
              · by_cases ex : y = x
                · subst ex; simp [upd_other _ _ ed]
                · simp [upd_other _ _ ed, upd_other _ _ ex, hS.R y],
            hS.stk, fun a' => by rw [hE a']; exact hS.H a'⟩, trivial⟩
        | @drop _ _ x _ hΓx hnb hk' =>
          have hown : ∃ a, s.R x = some (a, true) := by
            rcases hΓx with h | ⟨ls, h⟩
            · exact hI.ctx.ctxOwn x h
            · obtain ⟨a, ha, _⟩ := hI.ctx.ctxClo x ls h; exact ⟨a, ha⟩
          obtain ⟨a, hRx⟩ := hown
          obtain ⟨c, hc⟩ := hI.live_slot hRx
          have hxN := hI.ctx.lt hRx
          have htRx : t.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
          have hE : ∀ a', cexc N { s with R := upd s.R x none, pend := [] } a' = cexc N s a' := by
            intro a'; unfold cexc; dsimp only; rw [hp]
            have h1 := cbors_upd hxN s.R none a'; rw [hRx] at h1; simp at h1; omega
          have hS' : CSimSt N { s with R := upd s.R x none, pend := [] } { t with R := upd t.R x none, pend := [] } :=
            ⟨hS.next, hS.out, rfl, fun y => by
                by_cases e : y = x
                · subst e; simp
                · simp [upd_other _ _ e, hS.R y],
              hS.stk, fun a' => by rw [hE a']; exact hS.H a'⟩
          have hb0 : c.rc ≤ 1 → cexc N { s with R := upd s.R x none, pend := [] } a = 0 := by
            intro hle
            have h1 := hI.rcEq a; unfold crcOf crefs at h1; rw [hc] at h1; dsimp only at h1
            have ho := owners_upd hxN s.R none a; rw [hRx, ind_some_pair] at ho; simp at ho
            have h0 : owners N (upd s.R x none) a + cstkOwners N s.stk a = 0 := by omega
            have hb_z : bors N (upd s.R x none) a = 0 := by
              unfold bors; rw [List.countP_eq_zero]; intro z _ hz; simp only [decide_eq_true_eq] at hz
              have hzx : z ≠ x := fun e => by subst e; simp at hz
              rw [upd_other _ _ hzx] at hz
              cases hg : Γ z with
              | none => rw [hI.ctx.ctxNone z hg] at hz; cases hz
              | some ty =>
                cases ty with
                | own => obtain ⟨b, hb⟩ := hI.ctx.ctxOwn z hg; rw [hb] at hz; cases hz
                | bor l =>
                  obtain ⟨b, hb1, _, hb3⟩ := hI.ctx.ctxBor z l hg
                  rw [hb1] at hz; cases hz
                  have hlx : l ≠ x := fun e => by subst e; exact hnb.1 z hg
                  have hRl : upd s.R x none l = some (a, true) := by rw [upd_other _ _ hlx]; exact hb3
                  have := owners_pos (hI.ctx.lt hb3) hRl; omega
                | clo ls => obtain ⟨b, hb, _⟩ := hI.ctx.ctxClo z ls hg; rw [hb] at hz; cases hz
            have hs_z : cstkBors N s.stk a = 0 := by
              apply Classical.byContradiction; intro hn
              obtain ⟨f, hf, z, _, hfz⟩ := cstkBors_pos (show 1 ≤ cstkBors N s.stk a by omega)
              have := hfr.slot_owned f hf z a false hfz; omega
            have hc_z : capBors s.H s.next a = 0 := by
              apply Classical.byContradiction; intro hn
              obtain ⟨p, _, cp, hcp, hbm⟩ := ccapBors_pos (show 1 ≤ capBors s.H s.next a by omega)
              rcases hI.borCap p cp hcp ⟨a, hbm⟩ with ⟨⟨y, ls, hΓy, _, _, _, hbl⟩, _⟩ | ⟨_, cf, hcf, ⟨y, ls, _, _, _, _, hbl⟩, _⟩
              · obtain ⟨l, hlm, _, hRl⟩ := hbl a hbm
                have hlx : l ≠ x := fun e => by rw [e] at hlm; exact hnb.2 y ls hΓy hlm
                have hRl' : upd s.R x none l = some (a, true) := by rw [upd_other _ _ hlx]; exact hRl
                have := owners_pos (hI.ctx.lt hRl) hRl'; omega
              · obtain ⟨l, _, _, hRl⟩ := hbl a hbm
                have := hfr.stkOwners_of_mem cf hcf l a hRl; omega
            unfold cexc; dsimp only; rw [hb_z, hs_z, hc_z]; rfl
          have hrel_s : ∃ s', crelease { s with R := upd s.R x none, pend := [] } a = some s' := by
            unfold crelease; simp [hc]; split <;> exact ⟨_, rfl⟩
          obtain ⟨s', hs'⟩ := hrel_s
          obtain ⟨t', ht', hSt'⟩ := crelease_sim (s := { s with R := upd s.R x none, pend := [] }) hI.heapBnd hS' hc hb0 hs'
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRx, htRx, hs', ht', CSimConf]
          exact ⟨hSt', trivial⟩
        | @borrow _ _ dst x _ hdst hΓd hΓx hk' =>
          obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
          obtain ⟨c, hc⟩ := hI.live_slot hRx
          have ha : a < s.next := by
            apply Classical.byContradiction; intro hn; rw [hI.heapBnd a (by omega)] at hc; cases hc
          have htRx : t.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
          have htc : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
          have hE : ∀ a', cexc N { s with R := upd s.R dst (some (a, false)), pend := [] } a' = cexc N s a' + (if a' = a then 1 else 0) := by
            intro a'; unfold cexc; dsimp only; rw [hp]
            have h1 := cbors_upd hdst s.R (some (a, false)) a'
            rw [hI.ctx.ctxNone dst hΓd] at h1
            by_cases e : a' = a
            · subst e; simp at h1 ⊢; omega
            · simp [e, Ne.symm e] at h1 ⊢; omega
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRx, htRx, htc, CSimConf]
          refine ⟨⟨hS.next, hS.out, rfl, fun y => by
              by_cases e : y = dst
              · subst e; simp [ctr]
              · simp [upd_other _ _ e, hS.R y],
            hS.stk, fun a' => ?_⟩, trivial⟩
          rw [hE a']
          by_cases e : a' = a
          · subst e; simp only [upd_same, hc, Option.map_some', Option.some.injEq, ctrCell, if_pos rfl]; congr 1
          · show upd t.H a _ a' = (s.H a').map _
            rw [upd_other _ _ e, hS.H a']; simp [e]
        | @endb _ _ x l _ hΓx hk' =>
          obtain ⟨a, hRx, _, _⟩ := hI.ctx.ctxBor x l hΓx
          obtain ⟨c, hc⟩ := hI.live_slot hRx
          have hxN := hI.ctx.lt hRx
          have hpos := hI.rcPos a c hc
          have htRx : t.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
          have htc : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
          have hexc : 1 ≤ cexc N s a := by
            unfold cexc; have := cbors_pos hxN hRx; omega
          have hE : ∀ a', cexc N { s with R := upd s.R x none, pend := [] } a' + (if a' = a then 1 else 0) = cexc N s a' := by
            intro a'; unfold cexc; dsimp only; rw [hp]
            have h1 := cbors_upd hxN s.R none a'; rw [hRx] at h1
            by_cases e : a' = a
            · subst e; simp at h1 ⊢; omega
            · simp [e, Ne.symm e] at h1 ⊢; omega
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRx, htRx, crelease, htc]
          rw [if_neg (by simp [ctrCell]; omega)]
          dsimp only [CSimConf]
          refine ⟨⟨hS.next, hS.out, rfl, fun y => by
              by_cases e : y = x
              · subst e; simp
              · simp [upd_other _ _ e, hS.R y],
            hS.stk, fun a' => ?_⟩, rfl⟩
          have hEa := hE a'
          by_cases e : a' = a
          · subst e; simp only [↓reduceIte] at hEa; simp only [upd_same, hc, Option.map_some', Option.some.injEq, ctrCell]; congr 1; omega
          · simp only [e, ↓reduceIte, Nat.add_zero] at hEa
            show upd t.H a _ a' = (s.H a').map _
            rw [upd_other _ _ e, hS.H a']; congr 1; funext c'; simp only [ctrCell]; congr 1; omega
        | @print _ _ x _ hox hk' =>
          obtain ⟨a, β, c, hRx, hc⟩ := hI.slot hox
          have htRx : t.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
          have htc : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRx, hc, htRx, htc, ctrCell, CSimConf]
          exact ⟨⟨hS.next, by simp [hS.out], rfl, hS.R, hS.stk, fun a' => by rw [← hp]; exact hS.H a'⟩, trivial⟩
        | @mkClo _ _ dst f caps _ hcaps hdst hΓd hk' =>
          obtain ⟨s1, sls, hbind, hstk1, hnxt1, hout1, hpnd1, hctx1, hb1, _, hrc1, hbc1, hbl1⟩ :=
            bindCaps_ok caps s Γ cs (fun _ => 0) hI.ctx hcaps hI.heapBnd hI.rcPos (fun a => by simp [hI.rcEq a]) hI.borCap
          have hcapsN := capsOK_lt caps Γ hI.ctx.bnd hcaps
          obtain ⟨t1, ht1, hR1, hH1, htnxt1, htout1, htpnd1, htstk1⟩ :=
            bindCaps_sim caps s t s1 sls (fun _ => 0) hS.R (fun a => by simpa using hS.H a)
              hS.next hS.out hS.pend hS.stk
              (fun a c hc => by apply Classical.byContradiction; intro hn; rw [hI.heapBnd a (by omega)] at hc; cases hc)
              (fun x a β h => hI.live_slot h) hcapsN hbind
          let envCell : CCell := { rc := 1, val := 0, clo := some (f, sls) }
          have hE : ∀ a', cexc N { s1 with H := upd s1.H s1.next (some envCell), R := upd s1.R dst (some (s1.next, true)), next := s1.next + 1 } a' =
              cexc N s1 a' + sls.count (a', false) := by
            intro a'; unfold cexc; dsimp only
            have h1 := cbors_upd hdst s1.R (some (s1.next, true)) a'
            rw [hctx1.ctxNone dst hΓd] at h1
            simp only [Option.some.injEq, Prod.mk.injEq, Bool.true_eq_false, and_false, ↓reduceIte, reduceCtorEq, Nat.add_zero] at h1
            have h2 := ccapBors_alloc (H := s1.H) (n := s1.next) envCell a'
            simp only [cloPend, envCell] at h2; rw [h2]; omega
          have hE_n : cexc N s1 s1.next + sls.count (s1.next, false) = 0 := by
            have h1 := hrc1 s1.next; simp [crcOf, hb1 s1.next (Nat.le_refl _), crefs] at h1
            have hfr1 : CFramesOK F N Γf s1.stk cs := hstk1 ▸ hfr
            have hcexc0 : cexc N s1 s1.next = 0 :=
              cexc_zero hctx1 hbc1 (fun a' h' => by rw [hpnd1, hp] at h'; cases h') hfr1 (by omega)
            have hsls0 : sls.count (s1.next, false) = 0 := by
              rw [List.count_eq_zero]; intro hm
              obtain ⟨l, _, _, hRl⟩ := hbl1 s1.next hm
              have := owners_pos (hctx1.lt hRl) hRl; omega
            omega
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hbind, ht1, CSimConf]
          refine ⟨⟨by simp [htnxt1], htout1, htpnd1, fun y => by
              by_cases e : y = dst
              · subst e; simp [ctr, htnxt1]
              · simp [upd_other _ _ e, hR1 y],
            htstk1, fun a' => ?_⟩, trivial⟩
          rw [hE a']
          by_cases e : a' = s1.next
          · subst e; simp [htnxt1, ctrCell, envCell, hE_n]
          · show upd t1.H t1.next _ a' = (upd s1.H s1.next _ a').map _
            rw [htnxt1, upd_other _ _ e, upd_other _ _ e]; simpa using hH1 a'
        | @callClo _ _ dst clo args _ hdst hΓd hclo hargs hk' =>
          obtain ⟨a, β, c, hRclo, hc⟩ := hI.slot hclo
          obtain ⟨as, hlu, _, _⟩ := lookupArgs_ok hI.ctx hI.borCap (fun x a β h => hI.live_slot h) args hargs
          have htRclo : t.R clo = some (a, true) := by rw [hS.R clo, hRclo]; rfl
          have htc : t.H a = some (ctrCell c (cexc N s a)) := by rw [hS.H a, hc]; rfl
          have htlu := lookupArgs_sim hS.R args as hlu
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRclo, hc, htRclo, htc, hlu, htlu]
          cases hcc : c.clo with
          | none => simp [hcc, ctrCell, CSimConf]
          | some fc =>
            obtain ⟨f, caps⟩ := fc
            simp only [hcc, ctrCell, Option.map_some', carcF]
            cases hf : F f with
            | none => simp [hf, CSimConf]
            | some fd =>
              simp only [hf, Option.map_some']
              have hmap_fst : (caps.map ctr).map Prod.fst = caps.map Prod.fst := by
                rw [List.map_map]; congr 1
              rw [hmap_fst]
              by_cases hlen : fd.params.length = (caps.map Prod.fst ++ as).length
              · rw [if_pos hlen, if_pos hlen]
                cases hret : retainInto s (fun _ => none) (fd.params.zip (caps.map Prod.fst ++ as)) with
                | none =>
                  -- impossible because cexec_good succeeds, but even simpler: use retainInto_sim only on some, or prove it's some!
                  -- We already know cexec_good gave CGood for cexec, which is not err!
                  have hgood := cexec_good hF (CWT.callClo hdst hΓd hclo hargs hk') ht hI hfr hp
                  simp only [cexec, hRclo, hc, hcc, hlu, hf, hlen, ↓reduceIte, hret, CGood] at hgood
                | some p =>
                  obtain ⟨s1, Rc1⟩ := p
                  obtain ⟨t1, Rc2, htret, hRc, hS1⟩ := retainInto_sim (fd.params.zip (caps.map Prod.fst ++ as)) s t s1 (fun _ => none) (fun _ => none) Rc1
                    (fun _ => rfl) hS (fun a' c' hc' => by apply Classical.byContradiction; intro hn; rw [hI.heapBnd a' (by omega)] at hc'; cases hc') hret
                  simp only [htret, CSimConf]
                  have hE : ∀ a', cexc N { s1 with R := Rc1, stk := ⟨s1.R, k', dst⟩ :: s1.stk } a' = cexc N s1 a' := by
                    intro a'; unfold cexc; simp only [cstkBors]
                    have h0 : bors N Rc1 a' = 0 := by
                      unfold bors; rw [List.countP_eq_zero]; intro y _ hy; simp only [decide_eq_true_eq] at hy
                      have hno : ∀ ps s0 Rc0 s2 Rc2', (∀ z b, Rc0 z ≠ some (b, false)) →
                          retainInto s0 Rc0 ps = some (s2, Rc2') → ∀ z b, Rc2' z ≠ some (b, false) := by
                        intro ps; induction ps with
                        | nil => intro s0 Rc0 s2 Rc2' hn hr; simp [retainInto] at hr; obtain ⟨_, rfl⟩ := hr; exact hn
                        | cons p0 ps0 ih0 =>
                          intro s0 Rc0 s2 Rc2' hn hr; simp only [retainInto] at hr
                          cases hc0 : s0.H p0.2 with | none => simp [hc0] at hr | some cc =>
                          simp only [hc0] at hr
                          exact ih0 _ _ _ _ (fun z b => by
                            by_cases e : z = p0.1
                            · subst e; simp
                            · show upd Rc0 p0.1 _ z ≠ _; rw [upd_other _ _ e]; exact hn z b) hr
                      exact hno _ s (fun _ => none) s1 Rc1 (fun _ _ => by simp) hret y a' hy
                    omega
                  refine ⟨⟨hS1.next, hS1.out, hS1.pend, hRc, ?_, fun a' => by rw [hE a']; exact hS1.H a'⟩, trivial⟩
                  show ⟨t1.R, carcL k', dst⟩ :: t1.stk = (⟨s1.R, k', dst⟩ :: s1.stk).map ctrFrame
                  simp only [List.map_cons, ctrFrame, hS1.stk, List.cons.injEq, and_true]
                  congr 1; funext x; exact hS1.R x
              · rw [if_neg hlen, if_neg hlen]; simp [CSimConf]
        | @ret _ _ x _ hΓx hnb =>
          obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
          have hxN := hI.ctx.lt hRx
          have htRx : t.R x = some (a, true) := by rw [hS.R x, hRx]; rfl
          have hno_false : ∀ y a', s.R y ≠ some (a', false) := by
            intro y a' hy
            cases hg : Γ y with
            | none => rw [hI.ctx.ctxNone y hg] at hy; cases hy
            | some ty =>
              cases ty with
              | own => obtain ⟨b, hb⟩ := hI.ctx.ctxOwn y hg; rw [hb] at hy; cases hy
              | bor l => exact hnb.1 y l hg
              | clo ls => exact hnb.2 y ls hg
          have hcb0 : ∀ a', bors N s.R a' = 0 := by
            intro a'; unfold bors; rw [List.countP_eq_zero]; intro y _ hy
            simp only [decide_eq_true_eq] at hy; exact hno_false y a' hy
          have hno_upd : ∀ y a', upd s.R x none y ≠ some (a', false) := by
            intro y a'
            by_cases e : y = x
            · subst e; simp
            · rw [upd_other _ _ e]; exact hno_false y a'
          refine ⟨1, ?_⟩
          simp only [cstepN, cstep, hp, htp, carcL, List.map_cons, carcS, cexec, hRx, htRx]
          cases hst : s.stk with
          | cons f fs =>
            have htst : t.stk = ctrFrame f :: fs.map ctrFrame := by rw [hS.stk, hst]; rfl
            simp only [htst, ctrFrame, CSimConf]
            have hdN : f.dst < N := by
              cases cs with
              | nil => rw [hst] at hfr; exact hfr.elim
              | cons cf cs' => rw [hst] at hfr; exact hfr.2.1
            have hRfd : f.R f.dst = none := by
              cases cs with
              | nil => rw [hst] at hfr; exact hfr.elim
              | cons cf cs' =>
                rw [hst] at hfr; obtain ⟨rfl, _, hΓcd, _, hctxf, _⟩ := hfr
                exact hctxf.ctxNone _ hΓcd
            have hE : ∀ a', cexc N { s with R := upd f.R f.dst (some (a, true)), stk := fs, pend := slots N (upd s.R x none) ++ [] } a' = cexc N s a' := by
              intro a'; unfold cexc; dsimp only; rw [hst, hp]; simp only [cstkBors, List.append_nil, hcb0 a', Nat.zero_add]
              have h1 := cbors_upd hdN f.R (some (a, true)) a'; rw [hRfd] at h1; simp at h1
              have h2 : (slots N (upd s.R x none)).count (a', false) = 0 := by
                rw [List.count_eq_zero, mem_slots]; rintro ⟨y, _, hy⟩; exact hno_upd y a' hy
              simp [h2]; omega
            refine ⟨⟨hS.next, hS.out, ?_, fun y => by
                by_cases e : y = f.dst
                · subst e; simp [ctr]
                · simp [upd_other _ _ e],
              rfl, fun a' => by rw [hE a']; exact hS.H a'⟩, trivial⟩
            show slots N (upd t.R x none) ++ [] = (slots N (upd s.R x none) ++ []).map ctr
            rw [List.append_nil, List.append_nil]
            have hfun : upd t.R x none = fun y => (upd s.R x none y).map ctr := by
              funext y; by_cases e : y = x
              · subst e; simp
              · simp [upd_other _ _ e, hS.R y]
            rw [hfun]; exact slots_map_ctr hno_upd
          | nil =>
            have htst : t.stk = [] := by rw [hS.stk, hst]; rfl
            simp only [htst, CSimConf]
            have hE : ∀ a', cexc N { s with R := fun _ => none, stk := [], pend := slots N s.R ++ [] } a' = cexc N s a' := by
              intro a'; unfold cexc; dsimp only; rw [hst, hp]; simp only [List.append_nil, hcb0 a']
              have h1 : bors N (fun _ => none) a' = 0 := by unfold bors; rw [List.countP_eq_zero]; intro _ _; simp
              have h2 : (slots N s.R).count (a', false) = 0 := by
                rw [List.count_eq_zero, mem_slots]; rintro ⟨y, _, hy⟩; exact hno_false y a' hy
              simp [h1, h2]
            refine ⟨⟨hS.next, hS.out, ?_, fun _ => rfl, rfl, fun a' => by rw [hE a']; exact hS.H a'⟩, rfl⟩
            show slots N t.R ++ [] = (slots N s.R ++ []).map ctr
            rw [List.append_nil, List.append_nil]
            have hfun : t.R = fun y => (s.R y).map ctr := funext hS.R
            rw [hfun]; exact slots_map_ctr hno_false

theorem csim_stepN {F N Γf} (hF : CFnsOK F N) :
    ∀ (n : Nat) {c d}, CGood F N Γf c → CSimConf N c d →
      ∃ m, CSimConf N (cstepN F N n c) (cstepN (carcF F) N m d)
  | 0, _, _, _, hS => ⟨0, hS⟩
  | n + 1, _, _, hg, hS => by
    obtain ⟨m1, hS1⟩ := csim_step hF hg hS
    obtain ⟨m2, hS2⟩ := csim_stepN hF n (cstep_good hF hg) hS1
    refine ⟨m1 + m2, ?_⟩
    show CSimConf N (cstepN F N n (cstep F N _)) (cstepN (carcF F) N (m1 + m2) _)
    rw [cstepN_add]
    exact hS2

/-- **THM-ELISION for Closures:** eliding retain/release on borrows and borrowed
    closure captures does not change observable output or termination status, and
    the pure-ARC version never hits a memory error either. -/
theorem clo_elision_sound {F : CFnTab} {N : Nat} {Γf : CCtx} {P : List CStmt}
    (hF : CFnsOK F N) (hP : CWT F N CCtx.empty P Γf) (n : Nat) :
    ∃ m, (cstepN (carcF F) N m (CConf.init (carcL P))).obs = (cstepN F N n (CConf.init P)).obs ∧
         cstepN (carcF F) N m (CConf.init (carcL P)) ≠ .err := by
  have hS0 : CSimConf N (CConf.init P) (CConf.init (carcL P)) := by
    refine ⟨⟨rfl, rfl, rfl, fun _ => rfl, rfl, fun _ => rfl⟩, rfl⟩
  obtain ⟨m, hSm⟩ := csim_stepN hF n (cgood_init hP) hS0
  refine ⟨m, hSm.obs_eq, fun herr => ?_⟩
  rw [herr] at hSm
  have hne := clo_no_memory_error hF hP n
  cases hc : cstepN F N n (CConf.init P) with
  | err => exact hne hc
  | abort => rw [hc] at hSm; exact hSm
  | run _ _ => rw [hc] at hSm; exact hSm

/-! ## Non-vacuity examples and negative rejections -/

/-- Closure body: takes 1 captured value (param 0) and 1 call argument (param 1),
    prints both, and returns param 1 (releasing param 0 via `ret`). -/
def cloFnTab : CFnTab
  | 0 => some ⟨[0, 1], [.print 0, .print 1, .ret 1]⟩
  | _ => none

theorem cloFnTab_ok : CFnsOK cloFnTab 4 := by
  intro f fd hf
  cases f with
  | zero =>
    simp [cloFnTab] at hf; subst hf
    refine ⟨by decide, fun p hp => by simp at hp; omega, ?_⟩
    apply CWT.print (by unfold CUsable; decide)
    apply CWT.print (by unfold CUsable; decide)
    apply CWT.ret (by decide)
    refine ⟨fun y l hy => ?_, fun y ls hy => ?_⟩
    · by_cases h0 : y = 0 <;> by_cases h1 : y = 1 <;> simp [cparamCtx, upd, CCtx.empty, h0, h1] at hy
    · by_cases h0 : y = 0 <;> by_cases h1 : y = 1 <;> simp [cparamCtx, upd, CCtx.empty, h0, h1] at hy
  | succ _ => simp [cloFnTab] at hf

/-- Program 1: closure capturing by `.bor` (zero-RC capture), called twice,
    then dropped before the lender `x` is dropped. -/
def cloBorProg : List CStmt :=
  [ .alloc 0 42
  , .mkClo 1 0 [(.bor, 0)]
  , .alloc 2 7
  , .callClo 3 1 [2]
  , .drop 3
  , .callClo 3 1 [2]
  , .drop 3
  , .drop 2
  , .drop 1
  , .drop 0
  ]

private def checkNoBor (N : Nat) (Γ : CCtx) (x : Var) : Bool :=
  (List.range N).all fun y =>
    match Γ y with
    | some (.bor l) => l != x
    | some (.clo ls) => decide (x ∉ ls)
    | _ => true

private theorem cnobor_of_check {N : Nat} {Γ : CCtx} {x : Var}
    (hc : checkNoBor N Γ x = true) (hbnd : ∀ z, N ≤ z → Γ z = none) : CNoBor Γ x := by
  simp only [checkNoBor, List.all_eq_true] at hc
  refine ⟨fun b hb => ?_, fun y ls hy hmem => ?_⟩
  · by_cases h : b < N
    · have := hc b (List.mem_range.mpr h); rw [hb] at this; simp at this
    · rw [hbnd b (by omega)] at hb; cases hb
  · by_cases h : y < N
    · have := hc y (List.mem_range.mpr h); rw [hy] at this
      simp only [decide_eq_true_eq] at this
      exact this hmem
    · rw [hbnd y (by omega)] at hy; cases hy

theorem cloBorProg_wt : ∃ Γf, CWT cloFnTab 4 CCtx.empty cloBorProg Γf := by
  constructor
  apply CWT.alloc (by decide) rfl
  apply CWT.mkClo (by refine ⟨rfl, by decide, trivial⟩) (by decide) (by decide)
  apply CWT.alloc (by decide) (by decide)
  apply CWT.callClo (by decide) (by decide) (by unfold CUsable; decide) (fun x hx => by simp at hx; subst hx; exact Or.inl (by decide))
  apply CWT.drop (Or.inl (by decide)) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  apply CWT.callClo (by decide) (by decide) (by unfold CUsable; decide) (fun x hx => by simp at hx; subst hx; exact Or.inl (by decide))
  apply CWT.drop (Or.inl (by decide)) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  apply CWT.drop (Or.inl (by decide)) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  apply CWT.drop (Or.inr ⟨[0], by decide⟩) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  apply CWT.drop (Or.inl (by decide)) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  exact CWT.nil

/-- Program 2: escaping closure capturing by `.mov` (moving `x` into the closure
    environment so the closure has type `.own` and can survive). -/
def cloMovProg : List CStmt :=
  [ .alloc 0 99
  , .mkClo 1 0 [(.mov, 0)]
  , .alloc 2 5
  , .callClo 3 1 [2]
  , .drop 3
  , .drop 2
  , .drop 1
  ]

theorem cloMovProg_wt : ∃ Γf, CWT cloFnTab 4 CCtx.empty cloMovProg Γf := by
  constructor
  apply CWT.alloc (by decide) rfl
  apply CWT.mkClo (by refine ⟨rfl, cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, show z ≠ 0 by omega]), by decide, trivial⟩) (by decide) (by decide)
  apply CWT.alloc (by decide) (by decide)
  apply CWT.callClo (by decide) (by decide) (by unfold CUsable; decide) (fun x hx => by simp at hx; subst hx; exact Or.inl (by decide))
  apply CWT.drop (Or.inl (by decide)) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  apply CWT.drop (Or.inl (by decide)) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  apply CWT.drop (Or.inl (by decide)) (cnobor_of_check (N := 4) (by decide) (fun z hz => by simp [upd, CCtx.empty, afterCaps, borLenders, show z ≠ 0 by omega, show z ≠ 1 by omega, show z ≠ 2 by omega, show z ≠ 3 by omega]))
  exact CWT.nil

/-- Negative test 1: dropping lender `0` while closure `1` holds a `.bor` capture
    of `0` is rejected by `CWT`. -/
def cloDropLenderBad : List CStmt :=
  [ .alloc 0 42
  , .mkClo 1 0 [(.bor, 0)]
  , .drop 0
  , .drop 1
  ]

theorem clo_drop_lender_rejected : ¬ ∃ Γf, CWT cloFnTab 4 CCtx.empty cloDropLenderBad Γf := by
  rintro ⟨Γf, h⟩
  cases h with | alloc _ _ h =>
  cases h with | mkClo _ _ _ h =>
  cases h with | drop _ hnb _ =>
  exact hnb.2 1 [0] (by decide) (by simp)

/-- Negative test 2: returning a `.bor`-capturing closure is rejected by `CWT`. -/
def cloEscapeBorBad : List CStmt :=
  [ .alloc 0 42
  , .mkClo 1 0 [(.bor, 0)]
  , .ret 1
  ]

theorem clo_escape_bor_rejected : ¬ ∃ Γf, CWT cloFnTab 4 CCtx.empty cloEscapeBorBad Γf := by
  rintro ⟨Γf, h⟩
  cases h with | alloc _ _ h =>
  cases h with | mkClo _ _ _ h =>
  cases h with | ret hown _ =>
  simp [afterCaps, borLenders, upd] at hown

end Tauraro.Closures
