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
    field (drop glue) on the pending list, processed by later machine steps;
  * non-local exits: entering a loop pushes a loop-end marker `lend x body`
    after its body (the back edge). `brk ds` / `cont ds` run the flag-guarded
    releases `dropf d` of the exited scope's locals `ds`, then jump past /
    to the innermost marker (`atLend`). `raise e x` is the error exit of a
    `throws` function: `e := Err(move x)` (a fresh cell whose field owns the
    payload) and `ret e`. `qm r` (`r?`) returns `r` if it is an error and
    goes on otherwise. The typing indexes statement lists by the stack of
    enclosing loop invariants, so that an exit's releases are checked to
    bring the frame exactly to the loop's invariant context.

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
  | brk    (ds : List Var)              -- break: flag-guarded release of `ds`, leave the loop
  | cont   (ds : List Var)              -- continue: flag-guarded release of `ds`, re-test
  | lend   (x : Var) (body : List Stmt) -- end of a loop iteration (back edge; inserted by
                                        -- the machine when a loop is entered, never typed
                                        -- in source): the exit target of `brk` / `cont`
  | raise  (e x : Var)                  -- e := Err(move x) (fresh cell, tag 1, field = x);
                                        -- return e (error exit of a `throws` function)
  | qm     (r : Var)                    -- `r?`: if r is an Err (val ≠ 0) return r, else go on
  | lnew   (x : Var)                    -- x := new empty list cell, rc = 1, x owns it
  | lpush  (x y : Var)                  -- x.append(move y) (ownership transfers into list)
  | lget   (y x i : Var)                -- y := x[i] with retain (aborts if out of bounds)
  | lset   (x i y : Var)                -- x[i] := move y (old element released; aborts if OOB)
  | lpop   (y x : Var)                  -- y := x.pop() (ownership transfers out; aborts if empty)
  | dnew   (x : Var)                    -- x := new empty dict cell, rc = 1, x owns it
  | dset   (d k v : Var)                -- d[move k] := move v (old (k,v) released if key existed)
  | dget   (y d k : Var)                -- y := d[k] with retain (aborts if key missing)
  | ddel   (y d k : Var)                -- y := d.pop(k) (value moves to y, old key released; aborts if missing)
  | snew   (x : Var)                    -- x := new empty set cell, rc = 1, x owns it
  | sadd   (x y : Var)                  -- x.add(move y) (drops y if duplicate key tag)
  | sdel   (x k : Var)                  -- x.discard(k) (drops matching element if present)
  | shas   (y x k : Var)                -- y := (k in x) (fresh cell with val 1/0)
  | mborrow (b x : Var)                 -- b := &mut x (exclusive mutable borrow: no count)
  | mwrite  (b : Var) (n : Nat)         -- *b := n (write through active mutable borrow)
  | endmb   (b : Var)                   -- end of b's exclusive mutable borrow region

/-- Loop-end markers (`lend`) in a continuation. -/
def Stmt.isLend : Stmt → Bool
  | .lend _ _ => true
  | _ => false

/-- The suffix of a continuation that starts at its first loop-end marker
    (`[]` if there is none): the innermost enclosing loop. -/
def atLend : List Stmt → List Stmt
  | [] => []
  | s :: k => if s.isLend then s :: k else atLend k

/-- No loop-end marker at the top level of the list. -/
def noLend : List Stmt → Bool
  | [] => true
  | s :: k => !s.isLend && noLend k

/-- A function: parameter variables with their modes, and a body. -/
structure FnDef where
  params : List (Var × Mode)
  body   : List Stmt

/-- The program's function table. -/
abbrev FnTab := Nat → Option FnDef

/-! ## Machine -/

structure Cell where
  rc       : Nat
  val      : Nat
  fld      : Option Addr
  elems    : List Addr := []
  entries  : List (Nat × Addr × Addr) := []   -- owned (keyTag, keyAddr, valAddr) dict entries
  setElems : List (Nat × Addr) := []          -- owned (elemTag, elemAddr) set elements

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

/-- Pending entry for a cell's single owning field. -/
def fldPend (c : Cell) : List Slot := c.fld.toList.map (fun b => (b, true))

/-- Pending entries for a cell's owned list elements. -/
def elemsPend (c : Cell) : List Slot := c.elems.map (fun b => (b, true))

/-- Owned addresses held by dict entries (both keys and values). -/
def entryAddrs (es : List (Nat × Addr × Addr)) : List Addr :=
  es.flatMap (fun e => [e.2.1, e.2.2])

/-- Owned addresses held by set elements. -/
def setAddrs (ss : List (Nat × Addr)) : List Addr :=
  ss.map Prod.snd

/-- Look up the first dict entry matching key tag `kt`. -/
def dictFind (kt : Nat) : List (Nat × Addr × Addr) → Option (Addr × Addr)
  | [] => none
  | (t, ka, va) :: rest => if t == kt then some (ka, va) else dictFind kt rest

/-- Remove the first dict entry matching key tag `kt`, returning `(removed?, remaining)`. -/
def dictRemove (kt : Nat) : List (Nat × Addr × Addr) → Option (Addr × Addr) × List (Nat × Addr × Addr)
  | [] => (none, [])
  | (t, ka, va) :: rest =>
    if t == kt then (some (ka, va), rest)
    else
      let (r, rest') := dictRemove kt rest
      (r, (t, ka, va) :: rest')

/-- Membership test on set elements by tag `et`. -/
def setHas (et : Nat) : List (Nat × Addr) → Bool
  | [] => false
  | (t, _) :: rest => if t == et then true else setHas et rest

/-- Remove the first set element matching tag `et`, returning `(removed?, remaining)`. -/
def setRemove (et : Nat) : List (Nat × Addr) → Option Addr × List (Nat × Addr)
  | [] => (none, [])
  | (t, ea) :: rest =>
    if t == et then (some ea, rest)
    else
      let (r, rest') := setRemove et rest
      (r, (t, ea) :: rest')

/-- Pending entries for a cell's owned dict entries (keys + values). -/
def entriesPend (c : Cell) : List Slot := (entryAddrs c.entries).map (fun b => (b, true))

/-- Pending entries for a cell's owned set elements. -/
def setPend (c : Cell) : List Slot := (setAddrs c.setElems).map (fun b => (b, true))

/-- Pending entries for the drop glue of a freed cell (field + list + dict + set). -/
def gluePend (c : Cell) : List Slot := fldPend c ++ elemsPend c ++ entriesPend c ++ setPend c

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
      .run { s with H := upd s.H s.next (some ⟨1, n, none, [], [], []⟩),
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
                                  pend := fldPend c ++ s.pend } k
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
        | some c => .run s (if c.val ≠ 0 then body ++ (.lend x body :: k) else k)
        | none => .err
      | none => .err
  | .lend x body, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c => .run s (if c.val ≠ 0 then body ++ (.lend x body :: k) else k)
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
  | .brk ds, k =>
      match atLend k with
      | _ :: k' => .run s (ds.map .dropf ++ .nop :: k')
      | [] => .err
  | .cont ds, k =>
      match atLend k with
      | m :: k' => .run s (ds.map .dropf ++ .nop :: m :: k')
      | [] => .err
  | .raise e x, k => .run s (.alloc e 1 :: .store e x :: .ret e :: k)
  | .qm r, k =>
      match s.R r with
      | some (a, _) =>
        match s.H a with
        | some c => .run s (if c.val ≠ 0 then .ret r :: k else k)
        | none => .err
      | none => .err
  | .lnew x, k =>
      .run { s with H := upd s.H s.next (some ⟨1, 0, none, [], [], []⟩),
                    R := upd s.R x (some (s.next, true)),
                    next := s.next + 1 } k
  | .lpush x y, k =>
      match s.R x, s.R y with
      | some (a, _), some (b, true) =>
        match s.H a with
        | some c => .run { s with H := upd s.H a (some { c with elems := c.elems ++ [b] }),
                                  R := upd s.R y none } k
        | none => .err
      | _, _ => .err
  | .lget y x i, k =>
      match s.R x, s.R i with
      | some (a, _), some (ai, _) =>
        match s.H a, s.H ai with
        | some c, some ci =>
          match c.elems[ci.val]? with
          | some b =>
            match s.H b with
            | some cb => .run { s with H := upd s.H b (some { cb with rc := cb.rc + 1 }),
                                       R := upd s.R y (some (b, true)) } k
            | none => .err
          | none => .abort
        | _, _ => .err
      | _, _ => .err
  | .lset x i y, k =>
      match s.R x, s.R i, s.R y with
      | some (a, _), some (ai, _), some (b, true) =>
        match s.H a, s.H ai with
        | some c, some ci =>
          match c.elems[ci.val]? with
          | some old =>
            .run { s with H := upd s.H a (some { c with elems := c.elems.set ci.val b }),
                          R := upd s.R y none,
                          pend := (old, true) :: s.pend } k
          | none => .abort
        | _, _ => .err
      | _, _, _ => .err
  | .lpop y x, k =>
      match s.R x with
      | some (a, _) =>
        match s.H a with
        | some c =>
          match c.elems.getLast? with
          | some b =>
            .run { s with H := upd s.H a (some { c with elems := c.elems.dropLast }),
                          R := upd s.R y (some (b, true)) } k
          | none => .abort
        | none => .err
      | none => .err
  | .dnew x, k =>
      .run { s with H := upd s.H s.next (some ⟨1, 0, none, [], [], []⟩),
                    R := upd s.R x (some (s.next, true)),
                    next := s.next + 1 } k
  | .dset d kv vv, k =>
      match s.R d, s.R kv, s.R vv with
      | some (ad, _), some (ak, true), some (av, true) =>
        match s.H ad, s.H ak with
        | some cd, some ck =>
          let (old?, es') := dictRemove ck.val cd.entries
          let dropOld : List Slot := match old? with
            | some (ok, ov) => [(ok, true), (ov, true)]
            | none => []
          .run { s with H := upd s.H ad (some { cd with entries := (ck.val, ak, av) :: es' }),
                        R := upd (upd s.R kv none) vv none,
                        pend := dropOld ++ s.pend } k
        | _, _ => .err
      | _, _, _ => .err
  | .dget y d kv, k =>
      match s.R d, s.R kv with
      | some (ad, _), some (ak, _) =>
        match s.H ad, s.H ak with
        | some cd, some ck =>
          match dictFind ck.val cd.entries with
          | some (_, av) =>
            match s.H av with
            | some cv => .run { s with H := upd s.H av (some { cv with rc := cv.rc + 1 }),
                                       R := upd s.R y (some (av, true)) } k
            | none => .err
          | none => .abort
        | _, _ => .err
      | _, _ => .err
  | .ddel y d kv, k =>
      match s.R d, s.R kv with
      | some (ad, _), some (ak, _) =>
        match s.H ad, s.H ak with
        | some cd, some ck =>
          match dictRemove ck.val cd.entries with
          | (some (ok, ov), es') =>
            .run { s with H := upd s.H ad (some { cd with entries := es' }),
                          R := upd s.R y (some (ov, true)),
                          pend := (ok, true) :: s.pend } k
          | (none, _) => .abort
        | _, _ => .err
      | _, _ => .err
  | .snew x, k =>
      .run { s with H := upd s.H s.next (some ⟨1, 0, none, [], [], []⟩),
                    R := upd s.R x (some (s.next, true)),
                    next := s.next + 1 } k
  | .sadd x y, k =>
      match s.R x, s.R y with
      | some (ax, _), some (ay, true) =>
        match s.H ax, s.H ay with
        | some cx, some cy =>
          if setHas cy.val cx.setElems then
            .run { s with R := upd s.R y none,
                          pend := (ay, true) :: s.pend } k
          else
            .run { s with H := upd s.H ax (some { cx with setElems := (cy.val, ay) :: cx.setElems }),
                          R := upd s.R y none } k
        | _, _ => .err
      | _, _ => .err
  | .sdel x kv, k =>
      match s.R x, s.R kv with
      | some (ax, _), some (ak, _) =>
        match s.H ax, s.H ak with
        | some cx, some ck =>
          match setRemove ck.val cx.setElems with
          | (some oa, ss') =>
            .run { s with H := upd s.H ax (some { cx with setElems := ss' }),
                          pend := (oa, true) :: s.pend } k
          | (none, _) => .run s k
        | _, _ => .err
      | _, _ => .err
  | .shas y x kv, k =>
      match s.R x, s.R kv with
      | some (ax, _), some (ak, _) =>
        match s.H ax, s.H ak with
        | some cx, some ck =>
          let hit := if setHas ck.val cx.setElems then 1 else 0
          .run { s with H := upd s.H s.next (some ⟨1, hit, none, [], [], []⟩),
                        R := upd s.R y (some (s.next, true)),
                        next := s.next + 1 } k
        | _, _ => .err
      | _, _ => .err
  | .mborrow b x, k =>
      match s.R x with
      | some (a, true) =>
        match s.H a with
        | some _ => .run { s with R := upd s.R b (some (a, false)) } k
        | none => .err
      | _ => .err
  | .mwrite b n, k =>
      match s.R b with
      | some (a, _) =>
        match s.H a with
        | some c => .run { s with H := upd s.H a (some { c with val := n }) } k
        | none => .err
      | none => .err
  | .endmb b, k =>
      match s.R b with
      | some (_, false) => .run { s with R := upd s.R b none } k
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
  | bor  (l : Var)   -- elided shared local borrow whose region is bounded by lender `l`
  | mbor (l : Var)   -- elided exclusive mutable borrow of lender `l` (suspends `l`)
  | par              -- borrowed parameter (lender lives in a caller frame)
  | may              -- maybe moved: holds a count iff its drop flag is `live`
  deriving DecidableEq

abbrev Ctx := Var → Option Ty

def Ctx.empty : Ctx := fun _ => none

/-- The output context of a function body: unreachable (every path must end
    in `ret`; `nil` at this context is impossible since it violates `CtxOK.bnd`). -/
def Ctx.dead : Ctx := fun _ => some .own

/-- `x` is not currently exclusively mutably borrowed. -/
def NoMutBor (Γ : Ctx) (x : Var) : Prop := ∀ y, Γ y ≠ some (.mbor x)

/-- `x` is not currently lent out (neither shared nor mutably borrowed). -/
def NoBor (Γ : Ctx) (x : Var) : Prop := ∀ y, Γ y ≠ some (.bor x) ∧ Γ y ≠ some (.mbor x)

/-- No local borrow (shared or mutable) is live anywhere in `Γ`. -/
def NoLocalBor (Γ : Ctx) : Prop := ∀ y l, Γ y ≠ some (.bor l) ∧ Γ y ≠ some (.mbor l)

/-- `x` can be read (it holds a definite reference and is not suspended by an active `mbor`). -/
def Usable (Γ : Ctx) (x : Var) : Prop := Γ x ≠ none ∧ Γ x ≠ some .may ∧ NoMutBor Γ x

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
      (∀ l, (Γ x = some (.bor l) ∨ Γ x = some (.mbor l)) → l ∉ movArgs rest) ∧
      ArgsOK (if m = .mov then upd Γ x none else Γ) rest

/-- Clear a list of locals (the context after their flag-guarded releases). -/
def clr (Γ : Ctx) : List Var → Ctx
  | [] => Γ
  | d :: ds => clr (upd Γ d none) ds

/-- `WTL F N L Γ k Γ'`: the statement list `k`, started with ownership context
    `Γ`, is well-typed and ends with context `Γ'`. All variables are `< N`.
    `L` is the stack of the enclosing loops' invariant contexts (innermost
    first): the context in which `break` / `continue` must reach the loop exit
    / the loop test, after their own releases. -/
inductive WTL (F : FnTab) (N : Nat) : List Ctx → Ctx → List Stmt → Ctx → Prop where
  | nil {L Γ} : WTL F N L Γ [] Γ
  | alloc {L Γ Γ' x n k} : x < N → Γ x = none →
      WTL F N L (upd Γ x (some .own)) k Γ' → WTL F N L Γ (.alloc x n :: k) Γ'
  | dup {L Γ Γ' x y k} : y < N → Γ y = none → Usable Γ x →
      WTL F N L (upd Γ y (some .own)) k Γ' → WTL F N L Γ (.dup y x :: k) Γ'
  | mov {L Γ Γ' x y k} : y < N → Γ y = none → Γ x = some .own → NoBor Γ x →
      WTL F N L (upd (upd Γ x none) y (some .own)) k Γ' → WTL F N L Γ (.mov y x :: k) Γ'
  | drop {L Γ Γ' x k} : Γ x = some .own → NoBor Γ x →
      WTL F N L (upd Γ x none) k Γ' → WTL F N L Γ (.drop x :: k) Γ'
  | borrow {L Γ Γ' b x k} : b < N → Γ b = none → Γ x = some .own → NoMutBor Γ x →
      WTL F N L (upd Γ b (some (.bor x))) k Γ' → WTL F N L Γ (.borrow b x :: k) Γ'
  | endb {L Γ Γ' b l k} : Γ b = some (.bor l) →
      WTL F N L (upd Γ b none) k Γ' → WTL F N L Γ (.endb b :: k) Γ'
  | print {L Γ Γ' x k} : Usable Γ x → WTL F N L Γ k Γ' → WTL F N L Γ (.print x :: k) Γ'
  | write {L Γ Γ' x n k} : Γ x = some .own → NoBor Γ x →
      WTL F N L Γ k Γ' → WTL F N L Γ (.write x n :: k) Γ'
  | store {L Γ Γ' x y k} : Γ x = some .own → NoBor Γ x → Γ y = some .own → NoBor Γ y →
      WTL F N L (upd Γ y none) k Γ' → WTL F N L Γ (.store x y :: k) Γ'
  | load {L Γ Γ' x y k} : y < N → Γ y = none → Usable Γ x →
      WTL F N L (upd Γ y (some .own)) k Γ' → WTL F N L Γ (.load y x :: k) Γ'
  | ite {L Γ Γ1 Γ2 Γj Γ' x s1 s2 k} : Usable Γ x → WTL F N L Γ s1 Γ1 → WTL F N L Γ s2 Γ2 →
      Sub Γ1 Γj → Sub Γ2 Γj → MayOK N Γj →
      WTL F N L Γj k Γ' → WTL F N L Γ (.ite x s1 s2 :: k) Γ'
  | loop {L Γ Γi Γb Γ' x body k} : Sub Γ Γi → MayOK N Γi → Usable Γi x →
      WTL F N (Γi :: L) Γi body Γb → Sub Γb Γi →
      WTL F N L Γi k Γ' → WTL F N L Γ (.loop x body :: k) Γ'
  | dropf {L Γ Γ' x k} : (Γ x = none ∨ Γ x = some .own ∨ Γ x = some .may) → NoBor Γ x →
      WTL F N L (upd Γ x none) k Γ' → WTL F N L Γ (.dropf x :: k) Γ'
  | nop {L Γ Γ2 Γ' k} : Sub Γ Γ2 → MayOK N Γ2 →
      WTL F N L Γ2 k Γ' → WTL F N L Γ (.nop :: k) Γ'
  | call {L Γ Γ' dst f args k} (fd : FnDef) : F f = some fd →
      fd.params.length = args.length → ArgsOK Γ (fd.params.zip args) →
      dst < N → afterArgs Γ (fd.params.zip args) dst = none →
      WTL F N L (upd (afterArgs Γ (fd.params.zip args)) dst (some .own)) k Γ' →
      WTL F N L Γ (.call dst f args :: k) Γ'
  | ret {L Γ Γ' x k} : Γ x = some .own → NoLocalBor Γ → noLend k = true →
      WTL F N L Γ (.ret x :: k) Γ'
  /-- `break ds`: no live local borrow; the released locals are not borrowed
      parameters; after releasing `ds`, the context weakens to the loop's
      invariant `Γi` (so every owning local that is dead after the loop is in
      `ds`). The rest of the loop body is dead code. -/
  | brk {L Γi Γ Γ' ds k} : NoLocalBor Γ → (∀ d ∈ ds, Γ d ≠ some .par) →
      Sub (clr Γ ds) Γi → noLend k = true → WTL F N (Γi :: L) Γ (.brk ds :: k) Γ'
  | cont {L Γi Γ Γ' ds k} : NoLocalBor Γ → (∀ d ∈ ds, Γ d ≠ some .par) →
      Sub (clr Γ ds) Γi → noLend k = true → WTL F N (Γi :: L) Γ (.cont ds :: k) Γ'
  /-- `raise e x`: the payload `x` is owned and not lent (it is moved into the
      fresh error cell `e`); as for `ret`, no local borrow is live. -/
  | raise {L Γ Γ' e x k} : e < N → Γ e = none → Γ x = some .own →
      NoLocalBor Γ → noLend k = true → WTL F N L Γ (.raise e x :: k) Γ'
  /-- `r?`: `r` is owned (it is returned on the error path) and no local borrow
      is live (the error path is a `ret`); on the Ok path nothing changes. -/
  | qm {L Γ Γ' r k} : Γ r = some .own → NoLocalBor Γ →
      WTL F N L Γ k Γ' → WTL F N L Γ (.qm r :: k) Γ'
  | lnew {L Γ Γ' x k} : x < N → Γ x = none →
      WTL F N L (upd Γ x (some .own)) k Γ' → WTL F N L Γ (.lnew x :: k) Γ'
  | lpush {L Γ Γ' x y k} : Γ x = some .own → NoBor Γ x → Γ y = some .own → NoBor Γ y →
      WTL F N L (upd Γ y none) k Γ' → WTL F N L Γ (.lpush x y :: k) Γ'
  | lget {L Γ Γ' y x i k} : y < N → Γ y = none → Usable Γ x → Usable Γ i →
      WTL F N L (upd Γ y (some .own)) k Γ' → WTL F N L Γ (.lget y x i :: k) Γ'
  | lset {L Γ Γ' x i y k} : Γ x = some .own → NoBor Γ x → Usable Γ i →
      Γ y = some .own → NoBor Γ y →
      WTL F N L (upd Γ y none) k Γ' → WTL F N L Γ (.lset x i y :: k) Γ'
  | lpop {L Γ Γ' y x k} : y < N → Γ y = none → Γ x = some .own → NoBor Γ x →
      WTL F N L (upd Γ y (some .own)) k Γ' → WTL F N L Γ (.lpop y x :: k) Γ'
  | dnew {L Γ Γ' x k} : x < N → Γ x = none →
      WTL F N L (upd Γ x (some .own)) k Γ' → WTL F N L Γ (.dnew x :: k) Γ'
  | dset {L Γ Γ' d kv vv k} : Γ d = some .own → NoBor Γ d →
      Γ kv = some .own → NoBor Γ kv → Γ vv = some .own → NoBor Γ vv →
      d ≠ kv → d ≠ vv → kv ≠ vv →
      WTL F N L (upd (upd Γ kv none) vv none) k Γ' → WTL F N L Γ (.dset d kv vv :: k) Γ'
  | dget {L Γ Γ' y d kv k} : y < N → Γ y = none → Usable Γ d → Usable Γ kv →
      WTL F N L (upd Γ y (some .own)) k Γ' → WTL F N L Γ (.dget y d kv :: k) Γ'
  | ddel {L Γ Γ' y d kv k} : y < N → Γ y = none → Γ d = some .own → NoBor Γ d → Usable Γ kv →
      WTL F N L (upd Γ y (some .own)) k Γ' → WTL F N L Γ (.ddel y d kv :: k) Γ'
  | snew {L Γ Γ' x k} : x < N → Γ x = none →
      WTL F N L (upd Γ x (some .own)) k Γ' → WTL F N L Γ (.snew x :: k) Γ'
  | sadd {L Γ Γ' x y k} : Γ x = some .own → NoBor Γ x → Γ y = some .own → NoBor Γ y → x ≠ y →
      WTL F N L (upd Γ y none) k Γ' → WTL F N L Γ (.sadd x y :: k) Γ'
  | sdel {L Γ Γ' x kv k} : Γ x = some .own → NoBor Γ x → Usable Γ kv →
      WTL F N L Γ k Γ' → WTL F N L Γ (.sdel x kv :: k) Γ'
  | shas {L Γ Γ' y x kv k} : y < N → Γ y = none → Usable Γ x → Usable Γ kv →
      WTL F N L (upd Γ y (some .own)) k Γ' → WTL F N L Γ (.shas y x kv :: k) Γ'
  | mborrow {L Γ Γ' b x k} : b < N → Γ b = none → Γ x = some .own → NoBor Γ x →
      WTL F N L (upd Γ b (some (.mbor x))) k Γ' → WTL F N L Γ (.mborrow b x :: k) Γ'
  | mwrite {L Γ Γ' b l n k} : Γ b = some (.mbor l) →
      WTL F N L Γ k Γ' → WTL F N L Γ (.mwrite b n :: k) Γ'
  | endmb {L Γ Γ' b l k} : Γ b = some (.mbor l) →
      WTL F N L (upd Γ b none) k Γ' → WTL F N L Γ (.endmb b :: k) Γ'

/-- Typing outside any loop (function bodies, the main program). -/
abbrev WT (F : FnTab) (N : Nat) : Ctx → List Stmt → Ctx → Prop := WTL F N []

/-- A typed list has no loop-end marker at its top level. -/
theorem WTL.noLend {F N L Γ Γ'} {k : List Stmt} (h : WTL F N L Γ k Γ') : noLend k = true := by
  induction h <;> simp_all [_root_.Tauraro.noLend, Stmt.isLend]

theorem noLend_append {a b : List Stmt} (ha : noLend a = true) (hb : noLend b = true) :
    noLend (a ++ b) = true := by
  induction a with
  | nil => exact hb
  | cons s ss ih => simp only [noLend, Bool.and_eq_true] at ha ⊢; exact ⟨ha.1, ih ha.2⟩

theorem WTL.append {F N L Γ Γ1 Γ'} {s k : List Stmt} (h1 : WTL F N L Γ s Γ1)
    (h2 : WTL F N L Γ1 k Γ') : WTL F N L Γ (s ++ k) Γ' := by
  induction h1 with
  | nil => exact h2
  | alloc a b _ ih => exact .alloc a b (ih h2)
  | dup a b c _ ih => exact .dup a b c (ih h2)
  | mov a b c d _ ih => exact .mov a b c d (ih h2)
  | drop a b _ ih => exact .drop a b (ih h2)
  | borrow a b c d _ ih => exact .borrow a b c d (ih h2)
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
  | ret a b c => exact .ret a b (noLend_append c h2.noLend)
  | brk a b c d => exact .brk a b c (noLend_append d h2.noLend)
  | cont a b c d => exact .cont a b c (noLend_append d h2.noLend)
  | raise a b c d e => exact .raise a b c d (noLend_append e h2.noLend)
  | qm a b _ ih => exact .qm a b (ih h2)
  | lnew a b _ ih => exact .lnew a b (ih h2)
  | lpush a b c d _ ih => exact .lpush a b c d (ih h2)
  | lget a b c d _ ih => exact .lget a b c d (ih h2)
  | lset a b c d e _ ih => exact .lset a b c d e (ih h2)
  | lpop a b c d _ ih => exact .lpop a b c d (ih h2)
  | dnew a b _ ih => exact .dnew a b (ih h2)
  | dset a b c d e f g h i _ ih => exact .dset a b c d e f g h i (ih h2)
  | dget a b c d _ ih => exact .dget a b c d (ih h2)
  | ddel a b c d e _ ih => exact .ddel a b c d e (ih h2)
  | snew a b _ ih => exact .snew a b (ih h2)
  | sadd a b c d e _ ih => exact .sadd a b c d e (ih h2)
  | sdel a b c _ ih => exact .sdel a b c (ih h2)
  | shas a b c d _ ih => exact .shas a b c d (ih h2)
  | mborrow a b c d _ ih => exact .mborrow a b c d (ih h2)
  | mwrite a _ ih => exact .mwrite a (ih h2)
  | endmb a _ ih => exact .endmb a (ih h2)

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

/-- Number of owning references from cell `c` to address `a` (single field + list elements). -/
def cellRefs (c : Cell) (a : Addr) : Nat :=
  (if c.fld = some a then 1 else 0) + c.elems.count a +
    (entryAddrs c.entries).count a + (setAddrs c.setElems).count a

/-- Owning references from heap cell `p` to address `a` (0 if `p` is free). -/
def fldCount (H : Addr → Option Cell) (a : Addr) (p : Addr) : Nat :=
  match H p with
  | some c => cellRefs c a
  | none => 0

/-- Sum of `f` over a list of indices. -/
def sumOver : List Nat → (Nat → Nat) → Nat
  | [], _ => 0
  | x :: xs, f => f x + sumOver xs f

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

/-- Live heap field and list-element references that hold `a`. -/
def fields (H : Addr → Option Cell) (n : Nat) (a : Addr) : Nat :=
  sumOver (List.range n) (fldCount H a)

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
  ctxMBor : ∀ b l, Γ b = some (.mbor l) →
              ∃ a, R b = some (a, false) ∧ Γ l = some .own ∧ R l = some (a, true) ∧
              (∀ y, y ≠ b → Γ y ≠ some (.bor l) ∧ Γ y ≠ some (.mbor l))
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

/-- The loop facts recorded with a loop-end marker: the invariant context
    `Γi` admits the drop flags, the test variable is readable, and the body is
    typed from `Γi` back to (a context weakening to) `Γi`. -/
def LoopOK (F : FnTab) (N : Nat) (L : List Ctx) (Γi : Ctx) (x : Var) (body : List Stmt) : Prop :=
  MayOK N Γi ∧ Usable Γi x ∧ ∃ Γb, WTL F N (Γi :: L) Γi body Γb ∧ Sub Γb Γi

/-- Typing of a run-time continuation with loop stack `L`: a typed segment up
    to the innermost loop-end marker, whose loop facts hold, followed by a
    continuation of the enclosing loops (`L = []`: plain typing to the frame's
    final context `Γe`). The dead rest of a segment after `ret` / `brk` /
    `cont` / `raise` is not typed, but the continuation past the marker is:
    that is where `brk` / `cont` jump. -/
def KT (F : FnTab) (N : Nat) : List Ctx → Ctx → List Stmt → Ctx → Prop
  | [], Γ, k, Γe => WTL F N [] Γ k Γe
  | Γi :: L, Γ, k, Γe => ∃ k0 x body k' Γb, k = k0 ++ .lend x body :: k' ∧
      WTL F N (Γi :: L) Γ k0 Γb ∧ Sub Γb Γi ∧ LoopOK F N L Γi x body ∧ KT F N L Γi k' Γe

/-- What follows a typed segment ending in context `Γb` under loop stack `L`. -/
def Tl (F : FnTab) (N : Nat) : List Ctx → Ctx → List Stmt → Ctx → Prop
  | [], Γb, tl, Γe => tl = [] ∧ Γb = Γe
  | Γi :: L, Γb, tl, Γe => ∃ x body k', tl = .lend x body :: k' ∧ Sub Γb Γi ∧
      LoopOK F N L Γi x body ∧ KT F N L Γi k' Γe

theorem KT_of {F N L Γ Γb Γe} {k tl : List Stmt} (hk : WTL F N L Γ k Γb) (ht : Tl F N L Γb tl Γe) :
    KT F N L Γ (k ++ tl) Γe := by
  cases L with
  | nil => obtain ⟨rfl, rfl⟩ := ht; simpa [KT] using hk
  | cons Γi L =>
    obtain ⟨x, body, k', rfl, hs, hl, hK⟩ := ht
    exact ⟨k, x, body, k', Γb, rfl, hk, hs, hl, hK⟩

theorem KT_split {F N L Γ Γe} {k : List Stmt} (h : KT F N L Γ k Γe) :
    ∃ k0 tl Γb, k = k0 ++ tl ∧ WTL F N L Γ k0 Γb ∧ Tl F N L Γb tl Γe := by
  cases L with
  | nil => exact ⟨k, [], Γe, by simp, h, rfl, rfl⟩
  | cons Γi L =>
    obtain ⟨k0, x, body, k', Γb, rfl, hk, hs, hl, hK⟩ := h
    exact ⟨k0, _, Γb, rfl, hk, x, body, k', rfl, hs, hl, hK⟩

/-- Typing of the suspended frames: each continuation is well-typed (as a
    run-time continuation, possibly inside loops) from its context with the
    return slot bound, and its locals agree with its context. -/
def FramesOK (F : FnTab) (N : Nat) (Γf : Ctx) : List Frame → Prop
  | [] => True
  | f :: fs =>
    (∃ L Γ Γe, f.dst < N ∧ Γ f.dst = none ∧ KT F N L (upd Γ f.dst (some .own)) f.k Γe ∧
      tgt Γf fs Γe ∧ CtxOK N Γ f.R ∧ ParOK N Γ f.R fs) ∧ FramesOK F N Γf fs

end Tauraro
