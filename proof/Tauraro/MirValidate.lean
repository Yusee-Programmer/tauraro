/-
  Mechanized live OC-MIR / Perceus CFG ownership validator (gap G-50, 12 §8 A1).

  Mirrors `src/mir.tr`'s `PerceusFunction` / `MirStmt` / `MirTerm` / `PerceusEdgeDrop`
  representation directly so `tauraroc --emit-proof` can export every compiled
  function's live Perceus-annotated CFG alongside its core `Tauraro.Validate` proof.

  Model:
  * `ownedRc : List Nat` lists every RC-managed owned place id in the function
    (borrowed parameters and scalars are excluded).
  * A concrete machine configuration carries a reference-count / ownership map
    `own : Nat → Nat` tracking how many live owned references the frame holds for
    each owned RC place.
  * `mDup p` increments `own p` (requires `own p ≥ 1` when `p ∈ ownedRc`).
  * `mDrop p` decrements `own p` (requires `p ∈ ownedRc ∧ own p ≥ 1`).
  * `mDecl dst cons borr`, `mAssign dst cons borr`, and `mEval cons borr`
    require every borrowed use `b ∈ borr ∩ ownedRc` to have `own b ≥ 1`,
    require and decrement every consumed use `c ∈ cons ∩ ownedRc` (`own c ≥ 1`),
    and (for `mDecl`/`mAssign` with `dst ∈ ownedRc`) require `own dst = 0`
    (no silent overwrite leak) and set `own dst = 1`.
  * Edge drops (`MirEdgeDrop`) decrement each dropped place on transition
    `fromBb → toBb` (requiring `p ∈ ownedRc ∧ own p ≥ 1`).
  * At every exit (`tReturn`, `tRaise`, `tReturnVoid`), after consuming exit uses,
    every place must have `own p = 0` (zero leaks on all normal and error exits).
  * Reached block entries must match the certificate `inv` (balanced CFG joins).

  All theorems are proved directly in Lean 4's kernel using only standard
  constructive axioms (`propext`, `Quot.sound`) and pure kernel reduction.
-/
namespace Tauraro.MirValidate

/-! ## Syntax (mirrors `src/mir.tr`) -/

/-- Straight-line Perceus-annotated MIR statement. -/
inductive MirOp where
  | mDup    (p : Nat)
  | mDrop   (p : Nat)
  | mDecl   (dst : Nat) (cons borr : List Nat)
  | mAssign (dst : Nat) (cons borr : List Nat)
  | mEval   (cons borr : List Nat)
  deriving DecidableEq, Repr

/-- Basic-block terminator. -/
inductive MirTerm where
  | tGoto       (tgt : Nat)
  | tBranch     (cons borr : List Nat) (t e : Nat)
  | tUnwind     (cons borr : List Nat) (okBb errBb : Nat)
  | tReturn     (cons borr : List Nat)
  | tRaise      (cons borr : List Nat)
  | tReturnVoid
  deriving DecidableEq, Repr

structure MirBlock where
  id   : Nat
  ops  : List MirOp
  term : MirTerm
  deriving DecidableEq, Repr

structure MirEdgeDrop where
  fromBb : Nat
  toBb   : Nat
  isErr  : Bool
  places : List Nat
  deriving DecidableEq, Repr

structure MirFn where
  id        : Nat
  ownedRc   : List Nat
  initLive  : List Nat
  blocks    : List MirBlock
  edgeDrops : List MirEdgeDrop
  /-- Certificate: expected entry live-multiset for each block id. -/
  inv       : List (Nat × List Nat)
  deriving DecidableEq, Repr

abbrev MirProg := List MirFn

/-! ## Count / bag helpers -/

theorem mem_of_contains_true : ∀ {xs : List Nat} {x : Nat}, xs.contains x = true → x ∈ xs
  | [], _, h => by cases h
  | y :: ys, x, h => by
    unfold List.contains List.elem at h
    split at h
    · rename_i he; exact (beq_iff_eq.mp he) ▸ List.mem_cons_self _ _
    · exact List.mem_cons_of_mem _ (mem_of_contains_true (by simpa [List.contains, List.elem] using h))

theorem not_mem_of_contains_false : ∀ {xs : List Nat} {x : Nat}, xs.contains x = false → x ∉ xs
  | [], _, _, hm => by cases hm
  | y :: ys, x, h, hm => by
    unfold List.contains List.elem at h
    split at h
    · cases h
    · rename_i hne
      cases hm with
      | head => exact (by simp at hne : y ≠ y) rfl
      | tail _ hys => exact not_mem_of_contains_false (by simpa [List.contains, List.elem] using h) hys

def cnt : List Nat → Nat → Nat
  | [], _ => 0
  | y :: ys, x => (if y = x then 1 else 0) + cnt ys x

def removeOne : List Nat → Nat → List Nat
  | [], _ => []
  | y :: ys, x => if y = x then ys else y :: removeOne ys x

theorem cnt_pos_of_mem : ∀ {xs : List Nat} {x : Nat},
    x ∈ xs → 0 < cnt xs x
  | [], _, h => by cases h
  | y :: ys, x, h => by
    simp only [cnt]
    by_cases he : y = x
    · subst he; simp only [ite_true]; omega
    · simp only [he, ite_false, Nat.zero_add]
      cases h with
      | head => exact (he rfl).elim
      | tail _ hys => exact cnt_pos_of_mem hys

theorem cnt_removeOne : ∀ (xs : List Nat) (p x : Nat),
    p ∈ xs →
    cnt (removeOne xs p) x = if x = p then cnt xs x - 1 else cnt xs x
  | [], _, _, h => by cases h
  | y :: ys, p, x, h => by
    simp only [removeOne]
    by_cases hpy : y = p
    · subst hpy
      simp only [ite_true, cnt]
      by_cases hxp : x = y
      · subst hxp; simp only [ite_true]; omega
      · have hyx : y ≠ x := fun hh => hxp hh.symm
        simp only [hxp, hyx, ite_false, Nat.zero_add]
    · simp only [hpy, ite_false, cnt]
      have hp_ys : p ∈ ys := by
        cases h with
        | head => exact (hpy rfl).elim
        | tail _ hys => exact hys
      rw [cnt_removeOne ys p x hp_ys]
      by_cases hxp : x = p
      · subst hxp
        have hpos := cnt_pos_of_mem hp_ys
        simp only [hpy, ite_false, ite_true, Nat.zero_add]
      · simp only [hxp, ite_false]

theorem cnt_eq_zero_of_not_mem : ∀ {xs : List Nat} {x : Nat},
    x ∉ xs → cnt xs x = 0
  | [], _, _ => rfl
  | y :: ys, x, h => by
    simp only [cnt]
    have hne : y ≠ x := fun he => h (he ▸ List.mem_cons_self _ _)
    have hys : x ∉ ys := fun hm => h (List.mem_cons_of_mem _ hm)
    simp only [hne, ite_false, Nat.zero_add]
    exact cnt_eq_zero_of_not_mem hys

def bagEq (l1 l2 : List Nat) : Bool :=
  (l1 ++ l2).all (fun x => cnt l1 x == cnt l2 x)

theorem bagEq_sound {l1 l2 : List Nat} (h : bagEq l1 l2 = true) :
    ∀ x, cnt l1 x = cnt l2 x := by
  intro x
  by_cases h1 : x ∈ l1
  · have hm : x ∈ l1 ++ l2 := List.mem_append_left l2 h1
    have := List.all_eq_true.mp h x hm
    exact beq_iff_eq.mp this
  · by_cases h2 : x ∈ l2
    · have hm : x ∈ l1 ++ l2 := List.mem_append_right l1 h2
      have := List.all_eq_true.mp h x hm
      exact beq_iff_eq.mp this
    · rw [cnt_eq_zero_of_not_mem h1, cnt_eq_zero_of_not_mem h2]

/-! ## Concrete count-map helpers -/

abbrev OwnMap := Nat → Nat

def ownInc (m : OwnMap) (p : Nat) : OwnMap :=
  fun x => if x = p then m x + 1 else m x

def ownDec (m : OwnMap) (p : Nat) : OwnMap :=
  fun x => if x = p then m x - 1 else m x

def ownOf (live dup : List Nat) : OwnMap :=
  fun x => cnt live x + cnt dup x

def ownEq (m1 m2 : OwnMap) : Prop := ∀ x, m1 x = m2 x

/-! ## Lookup helpers -/

def lookupBlock : List MirBlock → Nat → Option MirBlock
  | [], _ => none
  | b :: bs, bid => if b.id = bid then some b else lookupBlock bs bid

theorem lookupBlock_id : ∀ {bs : List MirBlock} {pc : Nat} {blk : MirBlock},
    lookupBlock bs pc = some blk → blk.id = pc ∧ blk ∈ bs
  | [], _, _, h => by cases h
  | b :: bs, pc, blk, h => by
    unfold lookupBlock at h
    by_cases he : b.id = pc
    · rw [if_pos he] at h; cases h; exact ⟨he, List.mem_cons_self _ _⟩
    · rw [if_neg he] at h
      obtain ⟨hid, hm⟩ := lookupBlock_id h
      exact ⟨hid, List.mem_cons_of_mem _ hm⟩

def lookupInv : List (Nat × List Nat) → Nat → Option (List Nat)
  | [], _ => none
  | (bid, st) :: rs, target => if bid = target then some st else lookupInv rs target

def lookupEdgeDrops : List MirEdgeDrop → Nat → Nat → List Nat
  | [], _, _ => []
  | e :: es, fb, tb =>
    if e.fromBb = fb && e.toBb = tb then e.places ++ lookupEdgeDrops es fb tb
    else lookupEdgeDrops es fb tb

/-! ## Concrete operational semantics -/

def cCheckBorr (ownedRc borr : List Nat) (m : OwnMap) : Bool :=
  borr.all (fun b => !ownedRc.contains b || decide (0 < m b))

def cApplyCons (ownedRc : List Nat) : List Nat → OwnMap → Option OwnMap
  | [], m => some m
  | c :: cs, m =>
    if ownedRc.contains c then
      if 0 < m c then cApplyCons ownedRc cs (ownDec m c) else none
    else
      cApplyCons ownedRc cs m

def cApplyDrops (ownedRc : List Nat) : List Nat → OwnMap → Option OwnMap
  | [], m => some m
  | p :: ps, m =>
    if ownedRc.contains p && decide (0 < m p) then
      cApplyDrops ownedRc ps (ownDec m p)
    else none

def cApplyDef (ownedRc : List Nat) (dst : Nat) (m : OwnMap) : Option OwnMap :=
  if ownedRc.contains dst then
    if m dst = 0 then some (ownInc m dst) else none
  else some m

def cStepOp (ownedRc : List Nat) (op : MirOp) (m : OwnMap) : Option OwnMap :=
  match op with
  | .mDup p =>
    if ownedRc.contains p then
      if 0 < m p then some (ownInc m p) else none
    else some m
  | .mDrop p =>
    if ownedRc.contains p && decide (0 < m p) then some (ownDec m p) else none
  | .mDecl dst cons borr =>
    if cCheckBorr ownedRc borr m then
      match cApplyCons ownedRc cons m with
      | some m1 => cApplyDef ownedRc dst m1
      | none => none
    else none
  | .mAssign dst cons borr =>
    if cCheckBorr ownedRc borr m then
      match cApplyCons ownedRc cons m with
      | some m1 => cApplyDef ownedRc dst m1
      | none => none
    else none
  | .mEval cons borr =>
    if cCheckBorr ownedRc borr m then
      cApplyCons ownedRc cons m
    else none

/-- Concrete machine configuration. -/
inductive MirConf where
  | run  (pc : Nat) (idx : Nat) (own : OwnMap)
  | done (own : OwnMap)
  | err

def MirConf.init (fn : MirFn) : MirConf :=
  .run 0 0 (fun x => cnt fn.initLive x)

/-- Single small step of the concrete ownership-tracking CFG machine. -/
def mirStep (fn : MirFn) (chooseSucc : Nat) : MirConf → MirConf
  | .err => .err
  | .done m => .done m
  | .run pc idx m =>
    match lookupBlock fn.blocks pc with
    | none => .err
    | some blk =>
      if h : idx < blk.ops.length then
        match cStepOp fn.ownedRc (blk.ops.get ⟨idx, h⟩) m with
        | some m' => .run pc (idx + 1) m'
        | none => .err
      else
        match blk.term with
        | .tGoto tgt =>
          match cApplyDrops fn.ownedRc (lookupEdgeDrops fn.edgeDrops pc tgt) m with
          | some m' =>
            if (lookupBlock fn.blocks tgt).isSome then .run tgt 0 m' else .err
          | none => .err
        | .tBranch cons borr t e =>
          if cCheckBorr fn.ownedRc borr m then
            match cApplyCons fn.ownedRc cons m with
            | some m1 =>
              let tgt := if chooseSucc = 0 then t else e
              match cApplyDrops fn.ownedRc (lookupEdgeDrops fn.edgeDrops pc tgt) m1 with
              | some m' =>
                if (lookupBlock fn.blocks tgt).isSome then .run tgt 0 m' else .err
              | none => .err
            | none => .err
          else .err
        | .tUnwind cons borr okB errB =>
          if cCheckBorr fn.ownedRc borr m then
            match cApplyCons fn.ownedRc cons m with
            | some m1 =>
              let tgt := if chooseSucc = 0 then okB else errB
              match cApplyDrops fn.ownedRc (lookupEdgeDrops fn.edgeDrops pc tgt) m1 with
              | some m' =>
                if (lookupBlock fn.blocks tgt).isSome then .run tgt 0 m' else .err
              | none => .err
            | none => .err
          else .err
        | .tReturn cons borr =>
          if cCheckBorr fn.ownedRc borr m then
            match cApplyCons fn.ownedRc cons m with
            | some m1 => .done m1
            | none => .err
          else .err
        | .tRaise cons borr =>
          if cCheckBorr fn.ownedRc borr m then
            match cApplyCons fn.ownedRc cons m with
            | some m1 => .done m1
            | none => .err
          else .err
        | .tReturnVoid => .done m

/-- Execute `choices.length` steps driven by a branch-oracle list. -/
def mirRun (fn : MirFn) : List Nat → MirConf → MirConf
  | [], c => c
  | ch :: rest, c => mirRun fn rest (mirStep fn ch c)

/-! ## Decidable certificate-checking validator -/

def aCheckBorr (ownedRc borr : List Nat) (live : List Nat) : Bool :=
  borr.all (fun b => !ownedRc.contains b || live.contains b)

def aApplyCons (ownedRc : List Nat) : List Nat → List Nat → List Nat → Option (List Nat × List Nat)
  | [], live, dup => some (live, dup)
  | c :: cs, live, dup =>
    if ownedRc.contains c then
      if dup.contains c then
        aApplyCons ownedRc cs live (removeOne dup c)
      else if live.contains c then
        aApplyCons ownedRc cs (removeOne live c) dup
      else none
    else
      aApplyCons ownedRc cs live dup

def aApplyDrops (ownedRc : List Nat) : List Nat → List Nat → Option (List Nat)
  | [], live => some live
  | p :: ps, live =>
    if ownedRc.contains p && live.contains p then
      aApplyDrops ownedRc ps (removeOne live p)
    else none

def aApplyDef (ownedRc : List Nat) (dst : Nat) (live : List Nat) : Option (List Nat) :=
  if ownedRc.contains dst then
    if live.contains dst then none else some (dst :: live)
  else some live

def aStepOp (ownedRc : List Nat) (op : MirOp) (st : List Nat × List Nat) : Option (List Nat × List Nat) :=
  let (live, dup) := st
  match op with
  | .mDup p =>
    if ownedRc.contains p then
      if live.contains p then some (live, p :: dup) else none
    else some (live, dup)
  | .mDrop p =>
    if ownedRc.contains p && live.contains p then some (removeOne live p, dup) else none
  | .mDecl dst cons borr =>
    if aCheckBorr ownedRc borr live then
      match aApplyCons ownedRc cons live dup with
      | some (l1, []) =>
        match aApplyDef ownedRc dst l1 with
        | some l2 => some (l2, [])
        | none => none
      | _ => none
    else none
  | .mAssign dst cons borr =>
    if aCheckBorr ownedRc borr live then
      match aApplyCons ownedRc cons live dup with
      | some (l1, []) =>
        match aApplyDef ownedRc dst l1 with
        | some l2 => some (l2, [])
        | none => none
      | _ => none
    else none
  | .mEval cons borr =>
    if aCheckBorr ownedRc borr live then
      match aApplyCons ownedRc cons live dup with
      | some (l1, []) => some (l1, [])
      | _ => none
    else none

def aStepOps (ownedRc : List Nat) : List MirOp → (List Nat × List Nat) → Option (List Nat × List Nat)
  | [], st => some st
  | op :: ops, st =>
    match aStepOp ownedRc op st with
    | some st' => aStepOps ownedRc ops st'
    | none => none

def checkEdge (fn : MirFn) (fromBb toBb : Nat) (live : List Nat) : Bool :=
  match aApplyDrops fn.ownedRc (lookupEdgeDrops fn.edgeDrops fromBb toBb) live with
  | none => false
  | some live' =>
    match lookupBlock fn.blocks toBb, lookupInv fn.inv toBb with
    | some _, some invTo => bagEq live' invTo
    | _, _ => false

def checkTerm (fn : MirFn) (bid : Nat) (t : MirTerm) (st : List Nat × List Nat) : Bool :=
  let (live, dup) := st
  match t with
  | .tGoto tgt => dup.isEmpty && checkEdge fn bid tgt live
  | .tBranch cons borr tb eb =>
    aCheckBorr fn.ownedRc borr live &&
    match aApplyCons fn.ownedRc cons live dup with
    | some (l1, []) => checkEdge fn bid tb l1 && checkEdge fn bid eb l1
    | _ => false
  | .tUnwind cons borr okB errB =>
    aCheckBorr fn.ownedRc borr live &&
    match aApplyCons fn.ownedRc cons live dup with
    | some (l1, []) => checkEdge fn bid okB l1 && checkEdge fn bid errB l1
    | _ => false
  | .tReturn cons borr =>
    aCheckBorr fn.ownedRc borr live &&
    match aApplyCons fn.ownedRc cons live dup with
    | some ([], []) => true
    | _ => false
  | .tRaise cons borr =>
    aCheckBorr fn.ownedRc borr live &&
    match aApplyCons fn.ownedRc cons live dup with
    | some ([], []) => true
    | _ => false
  | .tReturnVoid => live.isEmpty && dup.isEmpty

def checkBlock (fn : MirFn) (blk : MirBlock) : Bool :=
  match lookupInv fn.inv blk.id with
  | none => false
  | some invIn =>
    match aStepOps fn.ownedRc blk.ops (invIn, []) with
    | none => false
    | some stEnd => checkTerm fn blk.id blk.term stEnd

def checkMirFn (fn : MirFn) : Bool :=
  match lookupBlock fn.blocks 0, lookupInv fn.inv 0 with
  | some _, some inv0 =>
    bagEq fn.initLive inv0 &&
    fn.blocks.all (fun blk => checkBlock fn blk)
  | _, _ => false

def checkMirProg (prog : MirProg) : Bool :=
  prog.all checkMirFn

/-! ## Simulation and soundness proofs -/

theorem cCheckBorr_of_aCheckBorr {ownedRc borr live dup : List Nat} {m : OwnMap}
    (hm : ownEq m (ownOf live dup)) (h : aCheckBorr ownedRc borr live = true) :
    cCheckBorr ownedRc borr m = true := by
  unfold cCheckBorr
  unfold aCheckBorr at h
  rw [List.all_eq_true] at h ⊢
  intro b hb
  have h1 := h b hb
  cases hown : ownedRc.contains b with
  | false => simp
  | true =>
    rw [hown] at h1
    simp only [Bool.not_true, Bool.false_or] at h1 ⊢
    have hmem : b ∈ live := mem_of_contains_true h1
    have hpos : 0 < cnt live b := cnt_pos_of_mem hmem
    have hm_b := hm b
    dsimp only [ownOf] at hm_b
    exact decide_eq_true (by omega)

theorem aApplyCons_sound {ownedRc : List Nat} :
    ∀ {cs live dup live' dup' : List Nat} {m : OwnMap},
      ownEq m (ownOf live dup) →
      aApplyCons ownedRc cs live dup = some (live', dup') →
      ∃ m', cApplyCons ownedRc cs m = some m' ∧ ownEq m' (ownOf live' dup')
  | [], live, dup, live', dup', m, hm, h => by
    simp only [aApplyCons, Option.some.injEq, Prod.mk.injEq] at h
    rcases h with ⟨rfl, rfl⟩
    exact ⟨m, rfl, hm⟩
  | c :: cs, live, dup, live', dup', m, hm, h => by
    unfold aApplyCons at h
    unfold cApplyCons
    cases hown : ownedRc.contains c with
    | false =>
      rw [hown] at h
      simp only [Bool.false_eq_true, ite_false] at h ⊢
      exact aApplyCons_sound hm h
    | true =>
      rw [hown] at h
      simp only [ite_true] at h ⊢
      cases hdup : dup.contains c with
      | true =>
        rw [hdup] at h
        simp only [ite_true] at h
        have hmem_d : c ∈ dup := mem_of_contains_true hdup
        have hpos_d : 0 < cnt dup c := cnt_pos_of_mem hmem_d
        have hpos_m : 0 < m c := by have := hm c; dsimp only [ownOf] at this; omega
        rw [if_pos hpos_m]
        have hm' : ownEq (ownDec m c) (ownOf live (removeOne dup c)) := by
          intro x
          dsimp only [ownDec, ownOf]
          rw [cnt_removeOne dup c x hmem_d]
          have := hm x; dsimp only [ownOf] at this
          by_cases hx : x = c
          · subst hx; simp only [ite_true]; omega
          · simp only [hx, ite_false]; exact this
        exact aApplyCons_sound hm' h
      | false =>
        rw [hdup] at h
        simp only [Bool.false_eq_true, ite_false] at h
        cases hlv : live.contains c with
        | false =>
          rw [hlv] at h
          simp only [Bool.false_eq_true, ite_false] at h
          cases h
        | true =>
          rw [hlv] at h
          simp only [ite_true] at h
          have hmem_l : c ∈ live := mem_of_contains_true hlv
          have hpos_l : 0 < cnt live c := cnt_pos_of_mem hmem_l
          have hpos_m : 0 < m c := by have := hm c; dsimp only [ownOf] at this; omega
          rw [if_pos hpos_m]
          have hm' : ownEq (ownDec m c) (ownOf (removeOne live c) dup) := by
            intro x
            dsimp only [ownDec, ownOf]
            rw [cnt_removeOne live c x hmem_l]
            have := hm x; dsimp only [ownOf] at this
            by_cases hx : x = c
            · subst hx; simp only [ite_true]; omega
            · simp only [hx, ite_false]; exact this
          exact aApplyCons_sound hm' h

theorem aApplyDrops_sound {ownedRc : List Nat} :
    ∀ {ps live live' : List Nat} {m : OwnMap},
      ownEq m (fun x => cnt live x) →
      aApplyDrops ownedRc ps live = some live' →
      ∃ m', cApplyDrops ownedRc ps m = some m' ∧ ownEq m' (fun x => cnt live' x)
  | [], live, live', m, hm, h => by
    simp only [aApplyDrops, Option.some.injEq] at h
    subst h
    exact ⟨m, rfl, hm⟩
  | p :: ps, live, live', m, hm, h => by
    unfold aApplyDrops at h
    unfold cApplyDrops
    cases hown : ownedRc.contains p with
    | false =>
      rw [hown] at h
      simp only [Bool.false_and, Bool.false_eq_true, ite_false] at h
      cases h
    | true =>
      rw [hown] at h
      simp only [Bool.true_and] at h ⊢
      cases hlv : live.contains p with
      | false =>
        rw [hlv] at h
        simp only [Bool.false_eq_true, ite_false] at h
        cases h
      | true =>
        rw [hlv] at h
        simp only [ite_true] at h
        have hmem_l : p ∈ live := mem_of_contains_true hlv
        have hpos_l : 0 < cnt live p := cnt_pos_of_mem hmem_l
        have hpos_m : 0 < m p := by rw [hm p]; exact hpos_l
        rw [if_pos (decide_eq_true hpos_m)]
        have hm' : ownEq (ownDec m p) (fun x => cnt (removeOne live p) x) := by
          intro x
          dsimp only [ownDec]
          rw [cnt_removeOne live p x hmem_l, hm x]
        exact aApplyDrops_sound hm' h

theorem aApplyDef_sound {ownedRc : List Nat} {dst : Nat} {live live' : List Nat} {m : OwnMap}
    (hm : ownEq m (ownOf live [])) (h : aApplyDef ownedRc dst live = some live') :
    ∃ m', cApplyDef ownedRc dst m = some m' ∧ ownEq m' (ownOf live' []) := by
  unfold aApplyDef at h
  unfold cApplyDef
  cases hown : ownedRc.contains dst with
  | false =>
    rw [hown] at h
    simp only [Bool.false_eq_true, ite_false, Option.some.injEq] at h ⊢
    subst h
    exact ⟨m, rfl, hm⟩
  | true =>
    rw [hown] at h
    simp only [ite_true] at h ⊢
    cases hlv : live.contains dst with
    | true =>
      rw [hlv] at h
      simp only [ite_true] at h
      cases h
    | false =>
      rw [hlv] at h
      simp only [Bool.false_eq_true, ite_false, Option.some.injEq] at h
      subst h
      have hnot : dst ∉ live := not_mem_of_contains_false hlv
      have hzero : m dst = 0 := by
        have := hm dst; dsimp only [ownOf] at this
        simp only [cnt, Nat.add_zero, cnt_eq_zero_of_not_mem hnot] at this
        exact this
      rw [if_pos hzero]
      refine ⟨ownInc m dst, rfl, ?_⟩
      intro x
      dsimp only [ownInc, ownOf, cnt]
      have := hm x; dsimp only [ownOf, cnt] at this
      by_cases hx : x = dst
      · subst hx; simp only [ite_true, Nat.add_zero] at this ⊢; omega
      · have hdx : dst ≠ x := fun hh => hx hh.symm
        simp only [hx, hdx, ite_false, Nat.zero_add, Nat.add_zero] at this ⊢
        exact this

theorem aStepOp_sound {ownedRc : List Nat} {op : MirOp} {live dup live' dup' : List Nat} {m : OwnMap}
    (hm : ownEq m (ownOf live dup))
    (h : aStepOp ownedRc op (live, dup) = some (live', dup')) :
    ∃ m', cStepOp ownedRc op m = some m' ∧ ownEq m' (ownOf live' dup') := by
  cases op with
  | mDup p =>
    dsimp only [aStepOp] at h; dsimp only [cStepOp]
    cases hown : ownedRc.contains p with
    | false =>
      rw [hown] at h
      simp only [Bool.false_eq_true, ite_false, Option.some.injEq, Prod.mk.injEq] at h ⊢
      rcases h with ⟨rfl, rfl⟩
      exact ⟨m, rfl, hm⟩
    | true =>
      rw [hown] at h
      simp only [ite_true] at h ⊢
      cases hlv : live.contains p with
      | false =>
        rw [hlv] at h
        simp only [Bool.false_eq_true, ite_false] at h
        cases h
      | true =>
        rw [hlv] at h
        simp only [ite_true, Option.some.injEq, Prod.mk.injEq] at h
        rcases h with ⟨rfl, rfl⟩
        have hmem_l : p ∈ live := mem_of_contains_true hlv
        have hpos_l : 0 < cnt live p := cnt_pos_of_mem hmem_l
        have hpos_m : 0 < m p := by have := hm p; dsimp only [ownOf] at this; omega
        rw [if_pos hpos_m]
        refine ⟨ownInc m p, rfl, ?_⟩
        intro x
        dsimp only [ownInc, ownOf, cnt]
        have := hm x; dsimp only [ownOf] at this
        by_cases hx : x = p
        · subst hx; simp only [ite_true]; omega
        · have hpx : p ≠ x := fun hh => hx hh.symm
          simp only [hx, hpx, ite_false, Nat.zero_add]; exact this
  | mDrop p =>
    dsimp only [aStepOp] at h; dsimp only [cStepOp]
    cases hown : ownedRc.contains p with
    | false =>
      rw [hown] at h
      simp only [Bool.false_and, Bool.false_eq_true, ite_false] at h
      cases h
    | true =>
      rw [hown] at h
      simp only [Bool.true_and] at h ⊢
      cases hlv : live.contains p with
      | false =>
        rw [hlv] at h
        simp only [Bool.false_eq_true, ite_false] at h
        cases h
      | true =>
        rw [hlv] at h
        simp only [ite_true, Option.some.injEq, Prod.mk.injEq] at h
        rcases h with ⟨rfl, rfl⟩
        have hmem_l : p ∈ live := mem_of_contains_true hlv
        have hpos_l : 0 < cnt live p := cnt_pos_of_mem hmem_l
        have hpos_m : 0 < m p := by have := hm p; dsimp only [ownOf] at this; omega
        rw [if_pos (decide_eq_true hpos_m)]
        refine ⟨ownDec m p, rfl, ?_⟩
        intro x
        dsimp only [ownDec, ownOf]
        rw [cnt_removeOne live p x hmem_l]
        have := hm x; dsimp only [ownOf] at this
        by_cases hx : x = p
        · subst hx; simp only [ite_true]; omega
        · simp only [hx, ite_false]; exact this
  | mDecl dst cons borr =>
    dsimp only [aStepOp] at h; dsimp only [cStepOp]
    cases hb : aCheckBorr ownedRc borr live with
    | false =>
      rw [hb] at h; simp only [Bool.false_eq_true, ite_false] at h; cases h
    | true =>
      rw [hb] at h; simp only [ite_true] at h
      rw [if_pos (cCheckBorr_of_aCheckBorr hm hb)]
      cases hc : aApplyCons ownedRc cons live dup with
      | none => rw [hc] at h; cases h
      | some pr =>
        rcases pr with ⟨l1, d1⟩
        cases d1 with
        | cons _ _ => rw [hc] at h; cases h
        | nil =>
          rw [hc] at h; dsimp only at h
          obtain ⟨m1, hm1c, hm1⟩ := aApplyCons_sound hm hc
          rw [hm1c]; dsimp only
          cases hd : aApplyDef ownedRc dst l1 with
          | none => rw [hd] at h; cases h
          | some l2 =>
            rw [hd] at h
            simp only [Option.some.injEq, Prod.mk.injEq] at h
            rcases h with ⟨rfl, rfl⟩
            exact aApplyDef_sound hm1 hd
  | mAssign dst cons borr =>
    dsimp only [aStepOp] at h; dsimp only [cStepOp]
    cases hb : aCheckBorr ownedRc borr live with
    | false =>
      rw [hb] at h; simp only [Bool.false_eq_true, ite_false] at h; cases h
    | true =>
      rw [hb] at h; simp only [ite_true] at h
      rw [if_pos (cCheckBorr_of_aCheckBorr hm hb)]
      cases hc : aApplyCons ownedRc cons live dup with
      | none => rw [hc] at h; cases h
      | some pr =>
        rcases pr with ⟨l1, d1⟩
        cases d1 with
        | cons _ _ => rw [hc] at h; cases h
        | nil =>
          rw [hc] at h; dsimp only at h
          obtain ⟨m1, hm1c, hm1⟩ := aApplyCons_sound hm hc
          rw [hm1c]; dsimp only
          cases hd : aApplyDef ownedRc dst l1 with
          | none => rw [hd] at h; cases h
          | some l2 =>
            rw [hd] at h
            simp only [Option.some.injEq, Prod.mk.injEq] at h
            rcases h with ⟨rfl, rfl⟩
            exact aApplyDef_sound hm1 hd
  | mEval cons borr =>
    dsimp only [aStepOp] at h; dsimp only [cStepOp]
    cases hb : aCheckBorr ownedRc borr live with
    | false =>
      rw [hb] at h; simp only [Bool.false_eq_true, ite_false] at h; cases h
    | true =>
      rw [hb] at h; simp only [ite_true] at h
      rw [if_pos (cCheckBorr_of_aCheckBorr hm hb)]
      cases hc : aApplyCons ownedRc cons live dup with
      | none => rw [hc] at h; cases h
      | some pr =>
        rcases pr with ⟨l1, d1⟩
        cases d1 with
        | cons _ _ => rw [hc] at h; cases h
        | nil =>
          rw [hc] at h; dsimp only at h
          simp only [Option.some.injEq, Prod.mk.injEq] at h
          rcases h with ⟨rfl, rfl⟩
          exact aApplyCons_sound hm hc

theorem aStepOps_split {ownedRc : List Nat} :
    ∀ {ops1 ops2 : List MirOp} {st st' : List Nat × List Nat},
      aStepOps ownedRc (ops1 ++ ops2) st = some st' →
      ∃ stm, aStepOps ownedRc ops1 st = some stm ∧ aStepOps ownedRc ops2 stm = some st'
  | [], _, st, st', h => ⟨st, rfl, h⟩
  | op :: ops1, ops2, st, st', h => by
    simp only [List.cons_append, aStepOps] at h ⊢
    cases hs : aStepOp ownedRc op st with
    | none => rw [hs] at h; cases h
    | some st1 =>
      rw [hs] at h
      exact aStepOps_split h

theorem aStepOps_snoc {ownedRc : List Nat} :
    ∀ {ops : List MirOp} {op : MirOp} {st sm st' : List Nat × List Nat},
      aStepOps ownedRc ops st = some sm →
      aStepOp ownedRc op sm = some st' →
      aStepOps ownedRc (ops ++ [op]) st = some st'
  | [], _, st, sm, st', hs, hst => by
    simp only [aStepOps, Option.some.injEq] at hs; subst hs
    simp only [List.nil_append, aStepOps, hst]
  | o :: oa, op, st, sm, st', hs, hst => by
    simp only [List.cons_append, aStepOps] at hs ⊢
    cases ho : aStepOp ownedRc o st with
    | none => rw [ho] at hs; cases hs
    | some s1 =>
      rw [ho] at hs
      exact aStepOps_snoc hs hst

theorem aStepOps_take_step {ownedRc : List Nat} {ops : List MirOp} {idx : Nat}
    {st stEnd : List Nat × List Nat} (hlt : idx < ops.length)
    (h : aStepOps ownedRc ops st = some stEnd) :
    ∃ st1 st2,
      aStepOps ownedRc (ops.take idx) st = some st1 ∧
      aStepOp ownedRc (ops.get ⟨idx, hlt⟩) st1 = some st2 ∧
      aStepOps ownedRc (ops.take (idx + 1)) st = some st2 := by
  have hdrop : ops.drop idx = ops.get ⟨idx, hlt⟩ :: ops.drop (idx + 1) := by
    exact List.drop_eq_getElem_cons hlt
  have heq : ops = ops.take idx ++ (ops.get ⟨idx, hlt⟩ :: ops.drop (idx + 1)) := by
    rw [← hdrop, List.take_append_drop]
  have h1 := h
  rw [heq] at h1
  obtain ⟨st1, hpre, hrest⟩ := aStepOps_split h1
  simp only [aStepOps] at hrest
  cases hop : aStepOp ownedRc (ops.get ⟨idx, hlt⟩) st1 with
  | none => rw [hop] at hrest; cases hrest
  | some st2 =>
    refine ⟨st1, st2, hpre, hop, ?_⟩
    have htake : ops.take (idx + 1) = ops.take idx ++ [ops.get ⟨idx, hlt⟩] := by
      rw [List.take_succ, List.getElem?_eq_getElem hlt]
      simp
    rw [htake]
    exact aStepOps_snoc hpre hop

/-- Reachable configuration invariant for `checkMirFn`. -/
def MirGood (fn : MirFn) : MirConf → Prop
  | .err => False
  | .done m => ∀ x, m x = 0
  | .run pc idx m =>
    ∃ blk invPc live dup,
      lookupBlock fn.blocks pc = some blk ∧
      lookupInv fn.inv pc = some invPc ∧
      idx ≤ blk.ops.length ∧
      aStepOps fn.ownedRc (blk.ops.take idx) (invPc, []) = some (live, dup) ∧
      ownEq m (ownOf live dup)

theorem checkBlock_of_mem {fn : MirFn} (hfn : checkMirFn fn = true) {pc : Nat} {blk : MirBlock}
    (hl : lookupBlock fn.blocks pc = some blk) : checkBlock fn blk = true := by
  obtain ⟨_, hmem⟩ := lookupBlock_id hl
  unfold checkMirFn at hfn
  cases h0 : lookupBlock fn.blocks 0 with
  | none => rw [h0] at hfn; cases hfn
  | some b0 =>
    cases hi : lookupInv fn.inv 0 with
    | none => rw [h0, hi] at hfn; cases hfn
    | some inv0 =>
      rw [h0, hi] at hfn
      simp only [Bool.and_eq_true] at hfn
      exact List.all_eq_true.mp hfn.2 blk hmem

theorem checkEdge_sound {fn : MirFn} {fromBb toBb : Nat} {live : List Nat} {m : OwnMap}
    (hm : ownEq m (fun x => cnt live x))
    (he : checkEdge fn fromBb toBb live = true) :
    ∃ m' invTo,
      cApplyDrops fn.ownedRc (lookupEdgeDrops fn.edgeDrops fromBb toBb) m = some m' ∧
      (lookupBlock fn.blocks toBb).isSome = true ∧
      lookupInv fn.inv toBb = some invTo ∧
      ownEq m' (ownOf invTo []) := by
  unfold checkEdge at he
  cases hd : aApplyDrops fn.ownedRc (lookupEdgeDrops fn.edgeDrops fromBb toBb) live with
  | none => rw [hd] at he; cases he
  | some live' =>
    rw [hd] at he
    obtain ⟨m', hcm, hm'⟩ := aApplyDrops_sound hm hd
    cases hb : lookupBlock fn.blocks toBb with
    | none => rw [hb] at he; cases he
    | some bto =>
      cases hi : lookupInv fn.inv toBb with
      | none => rw [hb, hi] at he; cases he
      | some invTo =>
        rw [hb, hi] at he
        have hbag := bagEq_sound he
        refine ⟨m', invTo, hcm, rfl, rfl, ?_⟩
        intro x
        dsimp only [ownOf, cnt]
        rw [hm' x]; dsimp only; rw [hbag x, Nat.add_zero]

theorem mirStep_preserves_good {fn : MirFn} (hfn : checkMirFn fn = true) (ch : Nat)
    {c : MirConf} (hg : MirGood fn c) : MirGood fn (mirStep fn ch c) := by
  cases c with
  | err => exact hg.elim
  | done m => exact hg
  | run pc idx m =>
    obtain ⟨blk, invPc, live, dup, hlb, hli, hle, hpre, hm⟩ := hg
    have hid : blk.id = pc := (lookupBlock_id hlb).1
    have hcb : checkBlock fn blk = true := checkBlock_of_mem hfn hlb
    unfold checkBlock at hcb
    rw [hid, hli] at hcb
    dsimp only at hcb
    cases hops : aStepOps fn.ownedRc blk.ops (invPc, []) with
    | none => simp only [hops] at hcb; cases hcb
    | some stEnd =>
      rw [hops] at hcb; dsimp only at hcb
      dsimp only [mirStep]
      rw [hlb]; dsimp only
      by_cases hlt : idx < blk.ops.length
      · rw [dif_pos hlt]
        obtain ⟨⟨l1, d1⟩, ⟨l2, d2⟩, hpre1, hop1, htake2⟩ := aStepOps_take_step hlt hops
        have hsame : (live, dup) = (l1, d1) := by
          rw [hpre] at hpre1; cases hpre1; rfl
        cases hsame
        obtain ⟨m', hcm', hm'⟩ := aStepOp_sound hm hop1
        rw [hcm']
        exact ⟨blk, invPc, l2, d2, hlb, hli, hlt, htake2, hm'⟩
      · rw [dif_neg hlt]
        have hidx_eq : idx = blk.ops.length := by omega
        subst hidx_eq
        rw [List.take_length] at hpre
        have hsame : (live, dup) = stEnd := by
          rw [hpre] at hops; cases hops; rfl
        subst hsame
        cases ht : blk.term with
        | tGoto tgt =>
          rw [ht] at hcb; dsimp only
          simp only [checkTerm, Bool.and_eq_true, List.isEmpty_iff] at hcb
          obtain ⟨hdup, hedge⟩ := hcb
          subst hdup
          have hm_l : ownEq m (fun x => cnt live x) := fun x => by
            have := hm x; dsimp only [ownOf, cnt] at this; exact this.trans (Nat.add_zero _)
          obtain ⟨m', invTo, hcd, hblkTo, hinvTo, hm'⟩ := checkEdge_sound hm_l hedge
          rw [hcd]; dsimp only; rw [if_pos hblkTo]
          cases hbt : lookupBlock fn.blocks tgt with
          | none => rw [hbt] at hblkTo; cases hblkTo
          | some bto =>
            exact ⟨bto, invTo, invTo, [], hbt, hinvTo, Nat.zero_le _, rfl, hm'⟩
        | tBranch cons borr tb eb =>
          rw [ht] at hcb; dsimp only
          simp only [checkTerm, Bool.and_eq_true] at hcb
          obtain ⟨hborr, hcons⟩ := hcb
          have hcb_m := cCheckBorr_of_aCheckBorr hm hborr
          rw [if_pos hcb_m]
          cases hac : aApplyCons fn.ownedRc cons live dup with
          | none => rw [hac] at hcons; cases hcons
          | some pr =>
            rcases pr with ⟨l1, d1⟩
            cases d1 with
            | cons _ _ => rw [hac] at hcons; cases hcons
            | nil =>
              rw [hac] at hcons
              simp only [Bool.and_eq_true] at hcons
              obtain ⟨m1, hcm1, hm1⟩ := aApplyCons_sound hm hac
              rw [hcm1]; dsimp only
              have hm1_l : ownEq m1 (fun x => cnt l1 x) := fun x => by
                have := hm1 x; dsimp only [ownOf, cnt] at this; exact this.trans (Nat.add_zero _)
              by_cases hch : ch = 0
              · simp only [if_pos hch]
                obtain ⟨m', invTo, hcd, hblkTo, hinvTo, hm'⟩ := checkEdge_sound hm1_l hcons.1
                rw [hcd]; dsimp only; rw [if_pos hblkTo]
                cases hbt : lookupBlock fn.blocks tb with
                | none => rw [hbt] at hblkTo; cases hblkTo
                | some bto =>
                  exact ⟨bto, invTo, invTo, [], hbt, hinvTo, Nat.zero_le _, rfl, hm'⟩
              · simp only [if_neg hch]
                obtain ⟨m', invTo, hcd, hblkTo, hinvTo, hm'⟩ := checkEdge_sound hm1_l hcons.2
                rw [hcd]; dsimp only; rw [if_pos hblkTo]
                cases hbt : lookupBlock fn.blocks eb with
                | none => rw [hbt] at hblkTo; cases hblkTo
                | some bto =>
                  exact ⟨bto, invTo, invTo, [], hbt, hinvTo, Nat.zero_le _, rfl, hm'⟩
        | tUnwind cons borr okB errB =>
          rw [ht] at hcb; dsimp only
          simp only [checkTerm, Bool.and_eq_true] at hcb
          obtain ⟨hborr, hcons⟩ := hcb
          have hcb_m := cCheckBorr_of_aCheckBorr hm hborr
          rw [if_pos hcb_m]
          cases hac : aApplyCons fn.ownedRc cons live dup with
          | none => rw [hac] at hcons; cases hcons
          | some pr =>
            rcases pr with ⟨l1, d1⟩
            cases d1 with
            | cons _ _ => rw [hac] at hcons; cases hcons
            | nil =>
              rw [hac] at hcons
              simp only [Bool.and_eq_true] at hcons
              obtain ⟨m1, hcm1, hm1⟩ := aApplyCons_sound hm hac
              rw [hcm1]; dsimp only
              have hm1_l : ownEq m1 (fun x => cnt l1 x) := fun x => by
                have := hm1 x; dsimp only [ownOf, cnt] at this; exact this.trans (Nat.add_zero _)
              by_cases hch : ch = 0
              · simp only [if_pos hch]
                obtain ⟨m', invTo, hcd, hblkTo, hinvTo, hm'⟩ := checkEdge_sound hm1_l hcons.1
                rw [hcd]; dsimp only; rw [if_pos hblkTo]
                cases hbt : lookupBlock fn.blocks okB with
                | none => rw [hbt] at hblkTo; cases hblkTo
                | some bto =>
                  exact ⟨bto, invTo, invTo, [], hbt, hinvTo, Nat.zero_le _, rfl, hm'⟩
              · simp only [if_neg hch]
                obtain ⟨m', invTo, hcd, hblkTo, hinvTo, hm'⟩ := checkEdge_sound hm1_l hcons.2
                rw [hcd]; dsimp only; rw [if_pos hblkTo]
                cases hbt : lookupBlock fn.blocks errB with
                | none => rw [hbt] at hblkTo; cases hblkTo
                | some bto =>
                  exact ⟨bto, invTo, invTo, [], hbt, hinvTo, Nat.zero_le _, rfl, hm'⟩
        | tReturn cons borr =>
          rw [ht] at hcb; dsimp only
          simp only [checkTerm, Bool.and_eq_true] at hcb
          obtain ⟨hborr, hcons⟩ := hcb
          have hcb_m := cCheckBorr_of_aCheckBorr hm hborr
          rw [if_pos hcb_m]
          cases hac : aApplyCons fn.ownedRc cons live dup with
          | none => rw [hac] at hcons; cases hcons
          | some pr =>
            rcases pr with ⟨l1, d1⟩
            cases l1 with
            | cons _ _ => rw [hac] at hcons; cases hcons
            | nil =>
              cases d1 with
              | cons _ _ => rw [hac] at hcons; cases hcons
              | nil =>
                obtain ⟨m1, hcm1, hm1⟩ := aApplyCons_sound hm hac
                rw [hcm1]; dsimp only
                intro x
                have := hm1 x; dsimp only [ownOf, cnt] at this; exact this.trans (Nat.add_zero _)
        | tRaise cons borr =>
          rw [ht] at hcb; dsimp only
          simp only [checkTerm, Bool.and_eq_true] at hcb
          obtain ⟨hborr, hcons⟩ := hcb
          have hcb_m := cCheckBorr_of_aCheckBorr hm hborr
          rw [if_pos hcb_m]
          cases hac : aApplyCons fn.ownedRc cons live dup with
          | none => rw [hac] at hcons; cases hcons
          | some pr =>
            rcases pr with ⟨l1, d1⟩
            cases l1 with
            | cons _ _ => rw [hac] at hcons; cases hcons
            | nil =>
              cases d1 with
              | cons _ _ => rw [hac] at hcons; cases hcons
              | nil =>
                obtain ⟨m1, hcm1, hm1⟩ := aApplyCons_sound hm hac
                rw [hcm1]; dsimp only
                intro x
                have := hm1 x; dsimp only [ownOf, cnt] at this; exact this.trans (Nat.add_zero _)
        | tReturnVoid =>
          rw [ht] at hcb; dsimp only
          simp only [checkTerm, Bool.and_eq_true, List.isEmpty_iff] at hcb
          obtain ⟨hlv, hdup⟩ := hcb
          subst hlv; subst hdup
          intro x
          have := hm x; dsimp only [ownOf, cnt] at this; omega

theorem mirInit_good {fn : MirFn} (hfn : checkMirFn fn = true) :
    MirGood fn (MirConf.init fn) := by
  unfold checkMirFn at hfn
  cases h0 : lookupBlock fn.blocks 0 with
  | none => rw [h0] at hfn; cases hfn
  | some b0 =>
    cases hi : lookupInv fn.inv 0 with
    | none => rw [h0, hi] at hfn; cases hfn
    | some inv0 =>
      rw [h0, hi] at hfn
      simp only [Bool.and_eq_true] at hfn
      have hbag := bagEq_sound hfn.1
      refine ⟨b0, inv0, inv0, [], h0, hi, Nat.zero_le _, rfl, ?_⟩
      intro x
      dsimp only [ownOf, cnt]
      rw [hbag x, Nat.add_zero]

theorem mirRun_preserves_good {fn : MirFn} (hfn : checkMirFn fn = true) :
    ∀ (choices : List Nat) {c : MirConf}, MirGood fn c → MirGood fn (mirRun fn choices c)
  | [], _, hg => hg
  | ch :: rest, _, hg => mirRun_preserves_good hfn rest (mirStep_preserves_good hfn ch hg)

/-- **Soundness (no error):** any OC-MIR function accepted by `checkMirFn` never
    hits a use-after-drop (borrow or consume), double-drop, drop-of-unowned,
    overwrite leak, or dangling block target along any execution path. -/
theorem checkMirFn_no_error {fn : MirFn} (hfn : checkMirFn fn = true) (choices : List Nat) :
    mirRun fn choices (MirConf.init fn) ≠ MirConf.err := by
  intro he
  have hg := mirRun_preserves_good hfn choices (mirInit_good hfn)
  rw [he] at hg
  exact hg

/-- **Soundness (zero leak on all exits):** whenever an accepted OC-MIR function
    reaches `return`, `return void`, or `raise`, every owned RC place has count 0. -/
theorem checkMirFn_no_leak {fn : MirFn} (hfn : checkMirFn fn = true) (choices : List Nat)
    {m : OwnMap} (hd : mirRun fn choices (MirConf.init fn) = MirConf.done m) :
    ∀ x, m x = 0 := by
  have hg := mirRun_preserves_good hfn choices (mirInit_good hfn)
  rw [hd] at hg
  exact hg

/-- **Soundness (balanced joins):** whenever execution enters block `pc`, the
    concrete ownership count map equals the block's certified entry live-multiset. -/
theorem checkMirFn_balanced_join {fn : MirFn} (hfn : checkMirFn fn = true) (choices : List Nat)
    {pc : Nat} {m : OwnMap} (hr : mirRun fn choices (MirConf.init fn) = MirConf.run pc 0 m) :
    ∃ invPc, lookupInv fn.inv pc = some invPc ∧ ownEq m (fun x => cnt invPc x) := by
  have hg := mirRun_preserves_good hfn choices (mirInit_good hfn)
  rw [hr] at hg
  obtain ⟨_, invPc, live, dup, _, hli, _, hpre, hm⟩ := hg
  simp only [List.take, aStepOps, Option.some.injEq, Prod.mk.injEq] at hpre
  rcases hpre with ⟨rfl, rfl⟩
  refine ⟨invPc, hli, fun x => ?_⟩
  have := hm x; dsimp only [ownOf, cnt] at this; exact this.trans (Nat.add_zero _)

/-- **Program-level soundness:** every function in an accepted `MirProg` satisfies
    no-error, zero-leak-on-all-exits, and balanced joins. -/
theorem checkMirProg_sound {prog : MirProg} (hp : checkMirProg prog = true)
    {fn : MirFn} (hf : fn ∈ prog) :
    (∀ choices, mirRun fn choices (MirConf.init fn) ≠ MirConf.err) ∧
    (∀ choices m, mirRun fn choices (MirConf.init fn) = MirConf.done m → ∀ x, m x = 0) ∧
    (∀ choices pc m, mirRun fn choices (MirConf.init fn) = MirConf.run pc 0 m →
      ∃ invPc, lookupInv fn.inv pc = some invPc ∧ ownEq m (fun x => cnt invPc x)) := by
  have hfn : checkMirFn fn = true := List.all_eq_true.mp hp fn hf
  exact ⟨checkMirFn_no_error hfn, checkMirFn_no_leak hfn, checkMirFn_balanced_join hfn⟩

end Tauraro.MirValidate
