/-
  Tauraro memory-safety core (gap G-50): syntax, machine, ownership typing.

  A first-order, MIR-like calculus over a refcounted heap.
  * every heap cell carries a reference count `rc`, an integer payload `val`
    and one owning field `fld` (a container slot / class field);
  * locals hold a *slot* `(addr, owned)`; `owned = false` is an elided borrow
    (no count held);
  * `dup`/`drop` are the explicit retain/release of the ARC floor, `mov` is an
    ownership transfer, `borrow`/`endb` open and close a region-bound borrow,
    `store` transfers a value into a field (old field value released),
    `load` reads a field with a retain;
  * releasing a cell to zero frees it and schedules the release of its owned
    field (drop glue) on a pending list, processed by later machine steps.

  Every heap access that hits a freed address, and every release of a freed
  address, steps to the distinguished configuration `err`. Addresses are
  never reused (monotone allocator), so a stale pointer always hits a freed
  address: `err` is reached exactly on a use-after-free or double free.
-/
namespace Tauraro

/-- Variables and addresses are naturals (notations, so `omega` sees `Nat`). -/
notation "Var" => Nat
notation "Addr" => Nat

/-- Point update of a function. -/
def upd {α β : Type} [DecidableEq α] (f : α → β) (x : α) (v : β) : α → β :=
  fun y => if y = x then v else f y

@[simp] theorem upd_same {α β : Type} [DecidableEq α] (f : α → β) (x : α) (v : β) :
    upd f x v x = v := by simp [upd]

theorem upd_apply {α β : Type} [DecidableEq α] (f : α → β) (x : α) (v : β) (y : α) :
    upd f x v y = if y = x then v else f y := rfl

theorem upd_other {α β : Type} [DecidableEq α] (f : α → β) {x y : α} (v : β) (h : y ≠ x) :
    upd f x v y = f y := by simp [upd, h]

/-! ## Syntax -/

inductive Stmt where
  | alloc  (x : Var) (n : Nat)          -- x := new cell(val = n), rc = 1, x owns it
  | dup    (y x : Var)                  -- y := x with retain (ARC aliasing bind)
  | mov    (y x : Var)                  -- y := move x (transfer, no count change)
  | drop   (x : Var)                    -- release x; x dead
  | borrow (b x : Var)                  -- b := &x (elided borrow: no count)
  | endb   (b : Var)                    -- end of b's region
  | print  (x : Var)                    -- observable read of x's payload
  | write  (x : Var) (n : Nat)          -- x.val := n
  | store  (x y : Var)                  -- x.fld := move y (old field value released)
  | load   (y x : Var)                  -- y := x.fld with retain (aborts if empty)
  | ite    (x : Var) (s1 s2 : List Stmt) -- if x.val ≠ 0 then s1 else s2
  | loop   (x : Var) (body : List Stmt)  -- while x.val ≠ 0 do body

/-! ## Machine -/

structure Cell where
  rc  : Nat
  val : Nat
  fld : Option Addr

structure St where
  H    : Addr → Option Cell          -- heap (none = free / never allocated)
  R    : Var → Option (Addr × Bool)  -- locals: (address, owned?)
  pend : List Addr                   -- pending releases (drop glue in flight)
  next : Addr                        -- allocator frontier (never reused)
  out  : List Nat                    -- observable trace (reversed)

inductive Conf where
  | run   (s : St) (k : List Stmt)
  | err                              -- memory error (UAF / double free)
  | abort                            -- defined runtime stop (load of empty field)

/-- Release one count on `a`; free on reaching zero, scheduling the release of
    the owned field. `none` = release of a freed cell (double free). -/
def release (s : St) (a : Addr) : Option St :=
  match s.H a with
  | none => none
  | some c =>
    if c.rc ≤ 1 then
      some { s with H := upd s.H a none, pend := c.fld.toList ++ s.pend }
    else
      some { s with H := upd s.H a (some { c with rc := c.rc - 1 }) }

def exec (s : St) : Stmt → List Stmt → Conf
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
        match release { s with R := upd s.R x none } a with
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
  | .write x n, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c => .run { s with H := upd s.H a (some { c with val := n }) } k
        | none => .err
      | none => .err
  | .store x y, k =>
      match s.R x, s.R y with
      | some (a, _), some (b, true) =>
        match s.H a with
        | some c => .run { s with H := upd s.H a (some { c with fld := some b }),
                                  R := upd s.R y none,
                                  pend := c.fld.toList ++ s.pend } k
        | none => .err
      | _, _ => .err
  | .load y x, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c =>
          match c.fld with
          | some b =>
            match s.H b with
            | some cb => .run { s with H := upd s.H b (some { cb with rc := cb.rc + 1 }),
                                       R := upd s.R y (some (b, true)) } k
            | none => .err
          | none => .abort
        | none => .err
      | none => .err
  | .ite x s1 s2, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c => .run s (if c.val ≠ 0 then s1 ++ k else s2 ++ k)
        | none => .err
      | none => .err
  | .loop x body, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c => .run s (if c.val ≠ 0 then body ++ (.loop x body :: k) else k)
        | none => .err
      | none => .err

/-- One machine step. Pending drop-glue releases run before the next statement. -/
def step : Conf → Conf
  | .err => .err
  | .abort => .abort
  | .run s k =>
    match s.pend with
    | a :: ps =>
      match release { s with pend := ps } a with
      | some s' => .run s' k
      | none => .err
    | [] =>
      match k with
      | [] => .run s []
      | i :: k' => exec s i k'

def stepN : Nat → Conf → Conf
  | 0, c => c
  | n + 1, c => stepN n (step c)

def St.init : St := ⟨fun _ => none, fun _ => none, [], 0, []⟩

def Conf.init (P : List Stmt) : Conf := .run St.init P

/-- A configuration that has finished normally. -/
def Conf.Final : Conf → Prop
  | .run s k => k = [] ∧ s.pend = []
  | _ => False

/-! ## Ownership typing (the ARC floor + region-checked borrows) -/

inductive Ty where
  | own              -- holds a count
  | bor (l : Var)    -- elided borrow whose region is bounded by lender `l`
  deriving DecidableEq

abbrev Ctx := Var → Option Ty

def Ctx.empty : Ctx := fun _ => none

/-- `x` is not currently lent out. -/
def NoBor (Γ : Ctx) (x : Var) : Prop := ∀ y, Γ y ≠ some (.bor x)

/-- `WT N Γ k Γ'`: the statement list `k`, started with ownership context `Γ`,
    is well-typed and ends with context `Γ'`. All variables are `< N`. -/
inductive WT (N : Nat) : Ctx → List Stmt → Ctx → Prop where
  | nil {Γ} : WT N Γ [] Γ
  | alloc {Γ Γ' x n k} : x < N → Γ x = none →
      WT N (upd Γ x (some .own)) k Γ' → WT N Γ (.alloc x n :: k) Γ'
  | dup {Γ Γ' x y k} : y < N → Γ y = none → Γ x ≠ none →
      WT N (upd Γ y (some .own)) k Γ' → WT N Γ (.dup y x :: k) Γ'
  | mov {Γ Γ' x y k} : y < N → Γ y = none → Γ x = some .own → NoBor Γ x →
      WT N (upd (upd Γ x none) y (some .own)) k Γ' → WT N Γ (.mov y x :: k) Γ'
  | drop {Γ Γ' x k} : Γ x = some .own → NoBor Γ x →
      WT N (upd Γ x none) k Γ' → WT N Γ (.drop x :: k) Γ'
  | borrow {Γ Γ' b x k} : b < N → Γ b = none → Γ x = some .own →
      WT N (upd Γ b (some (.bor x))) k Γ' → WT N Γ (.borrow b x :: k) Γ'
  | endb {Γ Γ' b l k} : Γ b = some (.bor l) →
      WT N (upd Γ b none) k Γ' → WT N Γ (.endb b :: k) Γ'
  | print {Γ Γ' x k} : Γ x ≠ none → WT N Γ k Γ' → WT N Γ (.print x :: k) Γ'
  | write {Γ Γ' x n k} : Γ x = some .own → NoBor Γ x →
      WT N Γ k Γ' → WT N Γ (.write x n :: k) Γ'
  | store {Γ Γ' x y k} : Γ x = some .own → NoBor Γ x → Γ y = some .own → NoBor Γ y →
      WT N (upd Γ y none) k Γ' → WT N Γ (.store x y :: k) Γ'
  | load {Γ Γ' x y k} : y < N → Γ y = none → Γ x ≠ none →
      WT N (upd Γ y (some .own)) k Γ' → WT N Γ (.load y x :: k) Γ'
  | ite {Γ Γ1 Γ' x s1 s2 k} : Γ x ≠ none → WT N Γ s1 Γ1 → WT N Γ s2 Γ1 →
      WT N Γ1 k Γ' → WT N Γ (.ite x s1 s2 :: k) Γ'
  | loop {Γ Γ' x body k} : Γ x ≠ none → WT N Γ body Γ →
      WT N Γ k Γ' → WT N Γ (.loop x body :: k) Γ'

theorem WT.append {N Γ Γ1 Γ'} {s k : List Stmt} (h1 : WT N Γ s Γ1) (h2 : WT N Γ1 k Γ') :
    WT N Γ (s ++ k) Γ' := by
  induction h1 with
  | nil => exact h2
  | alloc a b _ ih => exact .alloc a b (ih h2)
  | dup a b c _ ih => exact .dup a b c (ih h2)
  | mov a b c d _ ih => exact .mov a b c d (ih h2)
  | drop a b _ ih => exact .drop a b (ih h2)
  | borrow a b c _ ih => exact .borrow a b c (ih h2)
  | endb a _ ih => exact .endb a (ih h2)
  | print a _ ih => exact .print a (ih h2)
  | write a b _ ih => exact .write a b (ih h2)
  | store a b c d _ ih => exact .store a b c d (ih h2)
  | load a b c _ ih => exact .load a b c (ih h2)
  | ite a b c _ _ _ ih => exact .ite a b c (ih h2)
  | loop a b _ _ ih => exact .loop a b (ih h2)

/-! ## Reference accounting -/

def rcOf (H : Addr → Option Cell) (a : Addr) : Nat :=
  match H a with
  | some c => c.rc
  | none => 0

def hasFld (H : Addr → Option Cell) (a : Addr) (p : Addr) : Bool :=
  match H p with
  | some c => decide (c.fld = some a)
  | none => false

/-- Owning locals that hold `a`. -/
def owners (N : Nat) (R : Var → Option (Addr × Bool)) (a : Addr) : Nat :=
  (List.range N).countP (fun x => decide (R x = some (a, true)))

/-- Borrowing (non-owning) locals that hold `a`. -/
def bors (N : Nat) (R : Var → Option (Addr × Bool)) (a : Addr) : Nat :=
  (List.range N).countP (fun x => decide (R x = some (a, false)))

/-- Live heap fields that hold `a`. -/
def fields (H : Addr → Option Cell) (n : Nat) (a : Addr) : Nat :=
  (List.range n).countP (hasFld H a)

/-- All owning references to `a`: owning locals + live fields + in-flight releases. -/
def refs (N : Nat) (s : St) (a : Addr) : Nat :=
  owners N s.R a + fields s.H s.next a + s.pend.count a

/-- Agreement between the static context and the machine's locals. -/
structure CtxOK (N : Nat) (Γ : Ctx) (R : Var → Option (Addr × Bool)) : Prop where
  bnd     : ∀ x, N ≤ x → Γ x = none
  ctxNone : ∀ x, Γ x = none → R x = none
  ctxOwn  : ∀ x, Γ x = some .own → ∃ a, R x = some (a, true)
  ctxBor  : ∀ b l, Γ b = some (.bor l) →
              ∃ a, R b = some (a, false) ∧ Γ l = some .own ∧ R l = some (a, true)

/-- The ownership invariant (`Inv` of 12_formal_core.md §4, THM-1 proof sketch):
    every cell's count equals the number of owning references to it
    (owning locals + live fields + in-flight releases); every borrow's lender
    is a live owner of the same cell. -/
structure Inv (N : Nat) (Γ : Ctx) (s : St) : Prop where
  ctx     : CtxOK N Γ s.R
  heapBnd : ∀ a, s.next ≤ a → s.H a = none
  rcPos   : ∀ a c, s.H a = some c → 1 ≤ c.rc
  rcEq    : ∀ a, rcOf s.H a = refs N s a

end Tauraro
