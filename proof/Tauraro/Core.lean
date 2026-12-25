/-
  Tauraro memory-safety core (gap G-50): syntax, machine, ownership typing.

  A first-order, MIR-like calculus over a refcounted heap, with functions.
  * every heap cell carries a reference count `rc`, an integer payload `val`
    and one owning field `fld` (a container slot / class field);
  * locals hold a *slot* `(addr, owned)`; `owned = false` is a non-owning
    reference (an elided local borrow, or a borrowed parameter);
  * `dup`/`drop` are the explicit retain/release of the ARC floor, `mov` is an
    ownership transfer, `borrow`/`endb` open and close a region-bound borrow,
    `store` transfers a value into a field (old field value released),
    `load` reads a field with a retain;
  * `dropf x` is the conditional (drop-flag) release: it releases `x` if `x`
    still holds its value and does nothing if `x` was moved. The drop flag is
    the presence of the slot (`R x = none` = flag `moved`);
  * `call dst f args` calls `f`; each parameter is declared `bor` (borrowed:
    the callee gets a non-owning slot, the caller keeps its count), `mov`
    (consumed: ownership is transferred, the caller's slot dies) or `cpy`
    (by-value ARC: the call retains, both own a count). `ret x` returns the
    owned value of `x` to the caller's `dst`. At `ret`, from any depth of
    nesting inside the body, every other live slot of the callee frame is
    put on the pending list (the cleanup chain): owned slots are released,
    non-owning slots are no-op markers;
  * releasing a cell to zero frees it and schedules the release of its owned
    field (drop glue) on the pending list, processed by later machine steps.

  Every heap access that hits a freed address, and every release of a freed
  address, steps to the distinguished configuration `err`. Addresses are
  never reused (monotone allocator), so a stale pointer always hits a freed
  address: `err` is reached exactly on a use-after-free or double free (or a
  malformed slot / call, which the typing also excludes).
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

/-- Parameter-passing mode (the compiler's per-parameter ownership summary). -/
inductive Mode where
  | bor   -- borrowed: callee gets a non-owning slot, no count changes
  | cpy   -- by value under the ARC floor: the call retains, caller keeps its count
  | mov   -- consumed: ownership transfers, the caller's slot dies
  deriving DecidableEq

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
  | dropf  (x : Var)                    -- if flag(x) = live then release x; x dead
  | nop                                 -- control-flow join point (no effect)
  | call   (dst : Var) (f : Nat) (args : List Var) -- dst := f(args)
  | ret    (x : Var)                    -- return x (owned); clean up the frame

/-- A function: parameter variables with their modes, and a body. -/
structure FnDef where
  params : List (Var × Mode)
  body   : List Stmt

/-- The program's function table. -/
abbrev FnTab := Nat → Option FnDef

/-! ## Machine -/

structure Cell where
  rc  : Nat
  val : Nat
  fld : Option Addr

/-- A local slot: address and owned? -/
abbrev Slot := Addr × Bool

/-- A suspended caller frame: its locals, its continuation, and the local that
    receives the returned value. -/
structure Frame where
  R   : Var → Option Slot
  k   : List Stmt
  dst : Var

structure St where
  H    : Addr → Option Cell          -- heap (none = free / never allocated)
  R    : Var → Option Slot           -- locals of the running frame
  stk  : List Frame                  -- suspended callers (innermost first)
  pend : List Slot                   -- pending releases: (a, true) = release a,
                                     -- (a, false) = no-op marker (cleanup of a
                                     -- non-owning slot)
  next : Addr                        -- allocator frontier (never reused)
  out  : List Nat                    -- observable trace (reversed)

inductive Conf where
  | run   (s : St) (k : List Stmt)
  | err                              -- memory error (UAF / double free) or malformed
  | abort                            -- defined runtime stop (load of empty field)

/-- Pending entries for the drop glue of a freed cell. -/
def gluePend (c : Cell) : List Slot := c.fld.toList.map (fun b => (b, true))

/-- Release one count on `a`; free on reaching zero, scheduling the release of
    the owned field. `none` = release of a freed cell (double free). -/
def release (s : St) (a : Addr) : Option St :=
  match s.H a with
  | none => none
  | some c =>
    if c.rc ≤ 1 then
      some { s with H := upd s.H a none, pend := gluePend c ++ s.pend }
    else
      some { s with H := upd s.H a (some { c with rc := c.rc - 1 }) }

/-- The live slots of a frame of `N` locals, in variable order. -/
def slots (N : Nat) (R : Var → Option Slot) : List Slot := (List.range N).filterMap R

/-- Argument passing: bind parameters in order, updating the caller's state
    (consumed arguments leave the caller; copied arguments are retained) and
    building the callee's locals. `none` = malformed argument. -/
def bindArgs (s : St) (Rc : Var → Option Slot) : List ((Var × Mode) × Var) →
    Option (St × (Var → Option Slot))
  | [] => some (s, Rc)
  | ((p, m), x) :: rest =>
    match m, s.R x with
    | .mov, some (a, true) =>
        bindArgs { s with R := upd s.R x none } (upd Rc p (some (a, true))) rest
    | .cpy, some (a, _) =>
        match s.H a with
        | some c => bindArgs { s with H := upd s.H a (some { c with rc := c.rc + 1 }) }
                      (upd Rc p (some (a, true))) rest
        | none => none
    | .bor, some (a, _) => bindArgs s (upd Rc p (some (a, false))) rest
    | _, _ => none

def exec (F : FnTab) (N : Nat) (s : St) : Stmt → List Stmt → Conf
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
                                  pend := gluePend c ++ s.pend } k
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
        | some c => .run s (if c.val ≠ 0 then s1 ++ (.nop :: k) else s2 ++ (.nop :: k))
        | none => .err
      | none => .err
  | .loop x body, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c => .run s (if c.val ≠ 0 then body ++ (.loop x body :: k) else k)
        | none => .err
      | none => .err
  | .dropf x, k =>
      match s.R x with
      | some (a, true) =>
        match release { s with R := upd s.R x none } a with
        | some s' => .run s' k
        | none => .err
      | none => .run s k
      | some (_, false) => .err
  | .nop, k => .run s k
  | .call dst f args, k =>
      match F f with
      | some fd =>
        if fd.params.length = args.length then
          match bindArgs s (fun _ => none) (fd.params.zip args) with
          | some (s1, Rc) =>
              .run { s1 with R := Rc, stk := ⟨s1.R, k, dst⟩ :: s1.stk } fd.body
          | none => .err
        else .err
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

/-- One machine step. Pending releases run before the next statement. Falling
    off the end of a function body (no `ret`) is malformed. -/
def step (F : FnTab) (N : Nat) : Conf → Conf
  | .err => .err
  | .abort => .abort
  | .run s k =>
    match s.pend with
    | (a, true) :: ps =>
      match release { s with pend := ps } a with
      | some s' => .run s' k
      | none => .err
    | (_, false) :: ps => .run { s with pend := ps } k
    | [] =>
      match k with
      | [] =>
        match s.stk with
        | [] => .run s []
        | _ :: _ => .err
      | i :: k' => exec F N s i k'

def stepN (F : FnTab) (N : Nat) : Nat → Conf → Conf
  | 0, c => c
  | n + 1, c => stepN F N n (step F N c)

def St.init : St := ⟨fun _ => none, fun _ => none, [], [], 0, []⟩

def Conf.init (P : List Stmt) : Conf := .run St.init P

/-! ## Ownership typing (the ARC floor + region-checked borrows + calls) -/

inductive Ty where
  | own              -- holds a count
  | bor (l : Var)    -- elided local borrow whose region is bounded by lender `l`
  | par              -- borrowed parameter (lender lives in a caller frame)
  | may              -- maybe moved: holds a count iff its drop flag is `live`
  deriving DecidableEq

abbrev Ctx := Var → Option Ty

def Ctx.empty : Ctx := fun _ => none

/-- The output context of a function body: unreachable (every path must end
    in `ret`; `nil` at this context is impossible since it violates `CtxOK.bnd`). -/
def Ctx.dead : Ctx := fun _ => some .own

/-- `x` is not currently lent out. -/
def NoBor (Γ : Ctx) (x : Var) : Prop := ∀ y, Γ y ≠ some (.bor x)

/-- `x` can be read (it holds a definite reference). -/
def Usable (Γ : Ctx) (x : Var) : Prop := Γ x ≠ none ∧ Γ x ≠ some .may

/-- Context weakening at a join: a definitely-moved or definitely-live local
    may become maybe-moved (its release becomes conditional on its flag). -/
def Sub (Γ1 Γ2 : Ctx) : Prop :=
  ∀ x, Γ1 x = Γ2 x ∨ (Γ2 x = some .may ∧ (Γ1 x = none ∨ Γ1 x = some .own))

/-- Maybe-moved locals are in range and never lent. -/
def MayOK (N : Nat) (Γ : Ctx) : Prop := ∀ x, Γ x = some .may → x < N ∧ NoBor Γ x

/-- Context of a callee body: parameters typed by mode, in binding order. -/
def modeTy : Mode → Ty
  | .bor => .par
  | _ => .own

def paramCtxAux : Ctx → List (Var × Mode) → Ctx
  | Δ, [] => Δ
  | Δ, (p, m) :: ps => paramCtxAux (upd Δ p (some (modeTy m))) ps

def paramCtx (ps : List (Var × Mode)) : Ctx := paramCtxAux Ctx.empty ps

/-- Variables consumed by a call. -/
def movArgs : List ((Var × Mode) × Var) → List Var
  | [] => []
  | ((_, m), x) :: rest => if m = .mov then x :: movArgs rest else movArgs rest

/-- Caller context after the call (consumed arguments removed). -/
def afterArgs : Ctx → List ((Var × Mode) × Var) → Ctx
  | Γ, [] => Γ
  | Γ, ((_, m), x) :: rest => afterArgs (if m = .mov then upd Γ x none else Γ) rest

/-- Argument well-formedness, checked left to right (as bound): every argument
    is usable; a consumed argument is owning and not lent; no argument (nor the
    lender of a borrowed argument) is consumed by a later argument. -/
def ArgsOK : Ctx → List ((Var × Mode) × Var) → Prop
  | _, [] => True
  | Γ, ((_, m), x) :: rest =>
      Usable Γ x ∧ (m = .mov → Γ x = some .own ∧ NoBor Γ x) ∧ x ∉ movArgs rest ∧
      (∀ l, Γ x = some (.bor l) → l ∉ movArgs rest) ∧
      ArgsOK (if m = .mov then upd Γ x none else Γ) rest

/-- `WT F N Γ k Γ'`: the statement list `k`, started with ownership context `Γ`,
    is well-typed and ends with context `Γ'`. All variables are `< N`. -/
inductive WT (F : FnTab) (N : Nat) : Ctx → List Stmt → Ctx → Prop where
  | nil {Γ} : WT F N Γ [] Γ
  | alloc {Γ Γ' x n k} : x < N → Γ x = none →
      WT F N (upd Γ x (some .own)) k Γ' → WT F N Γ (.alloc x n :: k) Γ'
  | dup {Γ Γ' x y k} : y < N → Γ y = none → Usable Γ x →
      WT F N (upd Γ y (some .own)) k Γ' → WT F N Γ (.dup y x :: k) Γ'
  | mov {Γ Γ' x y k} : y < N → Γ y = none → Γ x = some .own → NoBor Γ x →
      WT F N (upd (upd Γ x none) y (some .own)) k Γ' → WT F N Γ (.mov y x :: k) Γ'
  | drop {Γ Γ' x k} : Γ x = some .own → NoBor Γ x →
      WT F N (upd Γ x none) k Γ' → WT F N Γ (.drop x :: k) Γ'
  | borrow {Γ Γ' b x k} : b < N → Γ b = none → Γ x = some .own →
      WT F N (upd Γ b (some (.bor x))) k Γ' → WT F N Γ (.borrow b x :: k) Γ'
  | endb {Γ Γ' b l k} : Γ b = some (.bor l) →
      WT F N (upd Γ b none) k Γ' → WT F N Γ (.endb b :: k) Γ'
  | print {Γ Γ' x k} : Usable Γ x → WT F N Γ k Γ' → WT F N Γ (.print x :: k) Γ'
  | write {Γ Γ' x n k} : Γ x = some .own → NoBor Γ x →
      WT F N Γ k Γ' → WT F N Γ (.write x n :: k) Γ'
  | store {Γ Γ' x y k} : Γ x = some .own → NoBor Γ x → Γ y = some .own → NoBor Γ y →
      WT F N (upd Γ y none) k Γ' → WT F N Γ (.store x y :: k) Γ'
  | load {Γ Γ' x y k} : y < N → Γ y = none → Usable Γ x →
      WT F N (upd Γ y (some .own)) k Γ' → WT F N Γ (.load y x :: k) Γ'
  | ite {Γ Γ1 Γ2 Γj Γ' x s1 s2 k} : Usable Γ x → WT F N Γ s1 Γ1 → WT F N Γ s2 Γ2 →
      Sub Γ1 Γj → Sub Γ2 Γj → MayOK N Γj →
      WT F N Γj k Γ' → WT F N Γ (.ite x s1 s2 :: k) Γ'
  | loop {Γ Γi Γb Γ' x body k} : Sub Γ Γi → MayOK N Γi → Usable Γi x →
      WT F N Γi body Γb → Sub Γb Γi →
      WT F N Γi k Γ' → WT F N Γ (.loop x body :: k) Γ'
  | dropf {Γ Γ' x k} : (Γ x = none ∨ Γ x = some .own ∨ Γ x = some .may) → NoBor Γ x →
      WT F N (upd Γ x none) k Γ' → WT F N Γ (.dropf x :: k) Γ'
  | nop {Γ Γ2 Γ' k} : Sub Γ Γ2 → MayOK N Γ2 →
      WT F N Γ2 k Γ' → WT F N Γ (.nop :: k) Γ'
  | call {Γ Γ' dst f args k} (fd : FnDef) : F f = some fd →
      fd.params.length = args.length → ArgsOK Γ (fd.params.zip args) →
      dst < N → afterArgs Γ (fd.params.zip args) dst = none →
      WT F N (upd (afterArgs Γ (fd.params.zip args)) dst (some .own)) k Γ' →
      WT F N Γ (.call dst f args :: k) Γ'
  | ret {Γ Γ' x k} : Γ x = some .own → (∀ y l, Γ y ≠ some (.bor l)) →
      WT F N Γ (.ret x :: k) Γ'

theorem WT.append {F N Γ Γ1 Γ'} {s k : List Stmt} (h1 : WT F N Γ s Γ1) (h2 : WT F N Γ1 k Γ') :
    WT F N Γ (s ++ k) Γ' := by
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
  | ite a b c d e f _ _ _ ih => exact .ite a b c d e f (ih h2)
  | loop a b c d e _ _ ih => exact .loop a b c d e (ih h2)
  | dropf a b _ ih => exact .dropf a b (ih h2)
  | nop a b _ ih => exact .nop a b (ih h2)
  | call fd a b c d e _ ih => exact .call fd a b c d e (ih h2)
  | ret a b => exact .ret a b

/-- A function is well-formed: distinct in-range parameters, and a body that
    is well-typed from the parameter context and returns on every path. -/
def FnOK (F : FnTab) (N : Nat) (fd : FnDef) : Prop :=
  (fd.params.map Prod.fst).Nodup ∧ (∀ p ∈ fd.params, p.1 < N) ∧
  WT F N (paramCtx fd.params) fd.body Ctx.dead

def FnsOK (F : FnTab) (N : Nat) : Prop := ∀ f fd, F f = some fd → FnOK F N fd

/-! ## Reference accounting -/

def rcOf (H : Addr → Option Cell) (a : Addr) : Nat :=
  match H a with
  | some c => c.rc
  | none => 0

def hasFld (H : Addr → Option Cell) (a : Addr) (p : Addr) : Bool :=
  match H p with
  | some c => decide (c.fld = some a)
  | none => false

/-- Owning locals (of one frame) that hold `a`. -/
def owners (N : Nat) (R : Var → Option Slot) (a : Addr) : Nat :=
  (List.range N).countP (fun x => decide (R x = some (a, true)))

/-- Non-owning locals (of one frame) that hold `a`. -/
def bors (N : Nat) (R : Var → Option Slot) (a : Addr) : Nat :=
  (List.range N).countP (fun x => decide (R x = some (a, false)))

/-- Owning / non-owning locals of the suspended frames that hold `a`. -/
def stkOwners (N : Nat) : List Frame → Addr → Nat
  | [], _ => 0
  | f :: fs, a => owners N f.R a + stkOwners N fs a

def stkBors (N : Nat) : List Frame → Addr → Nat
  | [], _ => 0
  | f :: fs, a => bors N f.R a + stkBors N fs a

/-- Live heap fields that hold `a`. -/
def fields (H : Addr → Option Cell) (n : Nat) (a : Addr) : Nat :=
  (List.range n).countP (hasFld H a)

/-- All owning references to `a`: owning locals of every frame + live fields +
    in-flight releases. -/
def refs (N : Nat) (s : St) (a : Addr) : Nat :=
  owners N s.R a + stkOwners N s.stk a + fields s.H s.next a + s.pend.count (a, true)

/-- Agreement between the static context and one frame's locals. -/
structure CtxOK (N : Nat) (Γ : Ctx) (R : Var → Option Slot) : Prop where
  bnd     : ∀ x, N ≤ x → Γ x = none
  ctxNone : ∀ x, Γ x = none → R x = none
  ctxOwn  : ∀ x, Γ x = some .own → ∃ a, R x = some (a, true)
  ctxBor  : ∀ b l, Γ b = some (.bor l) →
              ∃ a, R b = some (a, false) ∧ Γ l = some .own ∧ R l = some (a, true)
  ctxMay  : ∀ x, Γ x = some .may → R x = none ∨ ∃ a, R x = some (a, true)

/-- Borrowed parameters point at cells owned by a suspended caller frame. -/
def ParOK (N : Nat) (Γ : Ctx) (R : Var → Option Slot) (below : List Frame) : Prop :=
  ∀ x, Γ x = some .par → ∃ a, R x = some (a, false) ∧ 1 ≤ stkOwners N below a

/-- The ownership invariant (`Inv` of 12_formal_core.md §4, THM-1 proof sketch)
    for the running frame and the heap: every cell's count equals the number of
    owning references to it (owning locals of all frames + live fields +
    in-flight releases); every borrow's lender is a live owner; every pending
    no-op marker points at a cell still owned by some frame. -/
structure Inv (N : Nat) (Γ : Ctx) (s : St) : Prop where
  ctx     : CtxOK N Γ s.R
  par     : ParOK N Γ s.R s.stk
  heapBnd : ∀ a, s.next ≤ a → s.H a = none
  rcPos   : ∀ a c, s.H a = some c → 1 ≤ c.rc
  rcEq    : ∀ a, rcOf s.H a = refs N s a
  mark    : ∀ a, (a, false) ∈ s.pend → 1 ≤ owners N s.R a + stkOwners N s.stk a

/-- Required final context of the running frame: the program's final context
    (or empty, after a `ret` from the bottom frame) at the bottom; unreachable
    inside a function body. -/
def tgt (Γf : Ctx) : List Frame → Ctx → Prop
  | [], Γe => Γe = Γf ∨ Γe = Ctx.empty
  | _ :: _, Γe => Γe = Ctx.dead

/-- Typing of the suspended frames: each continuation is well-typed from its
    context with the return slot bound, and its locals agree with its context. -/
def FramesOK (F : FnTab) (N : Nat) (Γf : Ctx) : List Frame → Prop
  | [] => True
  | f :: fs =>
    (∃ Γ Γe, f.dst < N ∧ Γ f.dst = none ∧ WT F N (upd Γ f.dst (some .own)) f.k Γe ∧
      tgt Γf fs Γe ∧ CtxOK N Γ f.R ∧ ParOK N Γ f.R fs) ∧ FramesOK F N Γf fs

end Tauraro
