/-
  Structured `try`/`except`/`finally` and `with` on top of the Tauraro memory-safety core.

  In Tauraro's core calculus, `raise e x` and `qm r` (`r?`) are error returns rather
  than stack-unwinding exceptions, so every exit from a `try` block is statically
  visible in its body:
  1. normal fall-through past the end of the body;
  2. `ret x` (at any nesting depth);
  3. `raise e x` (at any nesting depth);
  4. `qm r` when `r` holds an error (`val ≠ 0`);
  5. `brk ds` leaving an enclosing loop outside the `try` (`loopDepth = 0`);
  6. `cont ds` continuing an enclosing loop outside the `try` (`loopDepth = 0`).

  This file defines:
  * `lowerFin d fin body` — inserts the `finally` sequence `fin` before every exit from
    `body` (leaving inner-loop `brk`/`cont` untouched when `d > 0`);
  * `tryFin body fin` — `lowerFin 0 fin body ++ fin` (handles normal exit too);
  * `lowerExcept` / `tryExceptFin` — redirects `raise` / `qm` errors inside `body`
    into an `except` handler, preserving `fin` on both normal and caught paths;
  * `lowerFin_wt` / `tryFin_wt` — soundness of lowering into `WTL`;
  * `lowerFin_no_raw_raise_or_qm` + prefix theorems — every exit path runs `fin`;
  * `withBlock` / `finDropf_ret_wt` — resource-scope `with` blocks built on `tryFin`;
  * `tryFin_no_memory_error`, `tryFin_rc_invariant`, `tryFin_elision_sound` —
    end-to-end corollaries inheriting INV-1, refcount equality, and THM-ELISION.
-/
import Tauraro.Elision
import Tauraro.Leak
import Tauraro.Cycle

namespace Tauraro

/-! ## Lowering `try` / `finally` / `except` into core `Stmt` -/

mutual
/-- Insert the `finally` cleanup `fin` before every statement that exits a `try`
    block at enclosing loop depth `d` (structural via `lowerFinS` / `lowerFin`). -/
def lowerFinS (d : Nat) (fin : List Stmt) : Stmt → List Stmt
  | .ret x => fin ++ [.ret x]
  | .raise e x => .alloc e 1 :: .store e x :: fin ++ [.ret e]
  | .qm r => [.ite r (fin ++ [.ret r]) []]
  | .brk ds =>
    match d with
    | 0 => fin ++ [.brk ds]
    | _ + 1 => [.brk ds]
  | .cont ds =>
    match d with
    | 0 => fin ++ [.cont ds]
    | _ + 1 => [.cont ds]
  | .ite x s1 s2 => [.ite x (lowerFin d fin s1) (lowerFin d fin s2)]
  | .loop x body => [.loop x (lowerFin (d + 1) fin body)]
  | s => [s]

def lowerFin (d : Nat) (fin : List Stmt) : List Stmt → List Stmt
  | [] => []
  | s :: k => lowerFinS d fin s ++ lowerFin d fin k
end

/-- Lower `try body finally fin`: run `fin` on every early exit and on normal
    completion. -/
def tryFin (body fin : List Stmt) : List Stmt :=
  lowerFin 0 fin body ++ fin

mutual
/-- Redirect `raise e x` and error-branch `qm r` inside `body` to run `handler`
    (with `errVar` bound to the moved error value) instead of returning immediately. -/
def lowerExceptS (errVar : Var) (cleanup handler : List Stmt) : Stmt → List Stmt
  | .raise e x => .alloc e 1 :: .store e x :: .mov errVar e :: cleanup ++ handler
  | .qm r => [.ite r ([.mov errVar r] ++ cleanup ++ handler) []]
  | .ite x s1 s2 =>
    [.ite x (lowerExcept errVar cleanup handler s1)
            (lowerExcept errVar cleanup handler s2)]
  | .loop x body =>
    [.loop x (lowerExcept errVar cleanup handler body)]
  | s => [s]

def lowerExcept (errVar : Var) (cleanup handler : List Stmt) : List Stmt → List Stmt
  | [] => []
  | s :: k => lowerExceptS errVar cleanup handler s ++ lowerExcept errVar cleanup handler k
end

/-- Lower `try body except errVar handler finally fin`. -/
def tryExceptFin (body : List Stmt) (errVar : Var) (cleanup handler fin : List Stmt) :
    List Stmt :=
  tryFin (lowerExcept errVar cleanup handler body) fin

/-! ## Structural guarantees: `fin` runs on every exit; no raw `raise`/`qm` escapes -/

mutual
def noRawExitS : Stmt → Bool
  | .ret _ | .raise _ _ | .qm _ | .brk _ | .cont _ | .lend _ _ => false
  | .ite _ s1 s2 => noRawExit s1 && noRawExit s2
  | .loop _ b => noRawExit b
  | _ => true

def noRawExit : List Stmt → Bool
  | [] => true
  | s :: k => noRawExitS s && noRawExit k
end

mutual
def hasRawRaiseQmS : Stmt → Bool
  | .raise _ _ | .qm _ => true
  | .ite _ s1 s2 => hasRawRaiseQm s1 || hasRawRaiseQm s2
  | .loop _ b => hasRawRaiseQm b
  | _ => false

def hasRawRaiseQm : List Stmt → Bool
  | [] => false
  | s :: k => hasRawRaiseQmS s || hasRawRaiseQm k
end

theorem hasRawRaiseQm_append : ∀ (a b : List Stmt),
    hasRawRaiseQm (a ++ b) = (hasRawRaiseQm a || hasRawRaiseQm b)
  | [], _ => by simp [hasRawRaiseQm]
  | s :: a, b => by simp [hasRawRaiseQm, hasRawRaiseQm_append a b, Bool.or_assoc]

mutual
theorem noRawExitS_no_raise_qm : ∀ (s : Stmt), noRawExitS s = true → hasRawRaiseQmS s = false
  | .ret _, h | .raise _ _, h | .qm _, h | .brk _, h | .cont _, h | .lend _ _, h => by
    simp [noRawExitS] at h
  | .ite _ s1 s2, h => by
    simp only [noRawExitS, Bool.and_eq_true] at h
    simp [hasRawRaiseQmS, noRawExit_no_raise_qm s1 h.1, noRawExit_no_raise_qm s2 h.2]
  | .loop _ b, h => by
    simp only [noRawExitS] at h
    simp [hasRawRaiseQmS, noRawExit_no_raise_qm b h]
  | .alloc _ _, _ | .dup _ _, _ | .mov _ _, _ | .drop _, _ | .borrow _ _, _ |
    .endb _, _ | .print _, _ | .write _ _, _ | .store _ _, _ | .load _ _, _ |
    .dropf _, _ | .nop, _ | .call _ _ _, _ | .lnew _, _ | .lpush _ _, _ | .lget _ _ _, _ | .lset _ _ _, _ | .lpop _ _, _ | .dnew _, _ | .dset _ _ _, _ | .dget _ _ _, _ | .ddel _ _ _, _ | .snew _, _ | .sadd _ _, _ | .sdel _ _, _ | .shas _ _ _, _ | .mborrow _ _, _ | .mwrite _ _, _ | .endmb _, _ => rfl

theorem noRawExit_no_raise_qm : ∀ (s : List Stmt), noRawExit s = true → hasRawRaiseQm s = false
  | [], _ => rfl
  | s :: k, h => by
    simp only [noRawExit, Bool.and_eq_true] at h
    simp [hasRawRaiseQm, noRawExitS_no_raise_qm s h.1, noRawExit_no_raise_qm k h.2]
end

theorem noLend_lowerFinS (d : Nat) (fin : List Stmt) (hfin : noLend fin = true) :
    ∀ (s : Stmt), s.isLend = false → noLend (lowerFinS d fin s) = true
  | .ret x, _ => noLend_append hfin rfl
  | .raise e x, _ => by
    simp only [lowerFinS, noLend, Stmt.isLend, Bool.not_false, Bool.true_and]
    exact noLend_append hfin rfl
  | .qm r, _ => rfl
  | .brk ds, _ => by
    cases d with
    | zero => exact noLend_append hfin rfl
    | succ _ => rfl
  | .cont ds, _ => by
    cases d with
    | zero => exact noLend_append hfin rfl
    | succ _ => rfl
  | .ite _ _ _, _ => rfl
  | .loop _ _, _ => rfl
  | .lend _ _, h => by simp [Stmt.isLend] at h
  | .alloc _ _, _ | .dup _ _, _ | .mov _ _, _ | .drop _, _ | .borrow _ _, _ |
    .endb _, _ | .print _, _ | .write _ _, _ | .store _ _, _ | .load _ _, _ |
    .dropf _, _ | .nop, _ | .call _ _ _, _ | .lnew _, _ | .lpush _ _, _ | .lget _ _ _, _ | .lset _ _ _, _ | .lpop _ _, _ | .dnew _, _ | .dset _ _ _, _ | .dget _ _ _, _ | .ddel _ _ _, _ | .snew _, _ | .sadd _ _, _ | .sdel _ _, _ | .shas _ _ _, _ | .mborrow _ _, _ | .mwrite _ _, _ | .endmb _, _ => rfl

theorem noLend_lowerFin (d : Nat) (fin : List Stmt) (hfin : noLend fin = true) :
    ∀ {body : List Stmt}, noLend body = true → noLend (lowerFin d fin body) = true
  | [], _ => rfl
  | s :: k, h => by
    simp only [noLend, Bool.and_eq_true, Bool.not_eq_true'] at h
    exact noLend_append (noLend_lowerFinS d fin hfin s h.1) (noLend_lowerFin d fin hfin h.2)

mutual
theorem lowerFinS_no_raw_raise_or_qm (d : Nat) (fin : List Stmt) (hfin : noRawExit fin = true) :
    ∀ (s : Stmt), hasRawRaiseQm (lowerFinS d fin s) = false
  | .ret _ => by simp [lowerFinS, hasRawRaiseQm_append, noRawExit_no_raise_qm fin hfin, hasRawRaiseQm, hasRawRaiseQmS]
  | .raise _ _ => by simp [lowerFinS, hasRawRaiseQm, hasRawRaiseQmS, hasRawRaiseQm_append, noRawExit_no_raise_qm fin hfin]
  | .qm _ => by simp [lowerFinS, hasRawRaiseQm, hasRawRaiseQmS, hasRawRaiseQm_append, noRawExit_no_raise_qm fin hfin]
  | .brk _ => by
    cases d <;> simp [lowerFinS, hasRawRaiseQm, hasRawRaiseQmS, hasRawRaiseQm_append, noRawExit_no_raise_qm fin hfin]
  | .cont _ => by
    cases d <;> simp [lowerFinS, hasRawRaiseQm, hasRawRaiseQmS, hasRawRaiseQm_append, noRawExit_no_raise_qm fin hfin]
  | .ite _ s1 s2 => by
    simp [lowerFinS, hasRawRaiseQm, hasRawRaiseQmS,
          lowerFin_no_raw_raise_or_qm d fin hfin s1,
          lowerFin_no_raw_raise_or_qm d fin hfin s2]
  | .loop _ body => by
    simp [lowerFinS, hasRawRaiseQm, hasRawRaiseQmS,
          lowerFin_no_raw_raise_or_qm (d + 1) fin hfin body]
  | .alloc _ _ | .dup _ _ | .mov _ _ | .drop _ | .borrow _ _ | .endb _ | .print _ |
    .write _ _ | .store _ _ | .load _ _ | .dropf _ | .nop | .call _ _ _ | .lend _ _ | .lnew _ | .lpush _ _ | .lget _ _ _ | .lset _ _ _ | .lpop _ _ | .dnew _ | .dset _ _ _ | .dget _ _ _ | .ddel _ _ _ | .snew _ | .sadd _ _ | .sdel _ _ | .shas _ _ _ | .mborrow _ _ | .mwrite _ _ | .endmb _ => rfl

/-- Every `raise` and `qm` is eliminated by `lowerFin` (rewritten to execute `fin`
    before returning). -/
theorem lowerFin_no_raw_raise_or_qm (d : Nat) (fin : List Stmt) (hfin : noRawExit fin = true) :
    ∀ (body : List Stmt), hasRawRaiseQm (lowerFin d fin body) = false
  | [] => rfl
  | s :: k => by
    simp [lowerFin, hasRawRaiseQm_append,
          lowerFinS_no_raw_raise_or_qm d fin hfin s,
          lowerFin_no_raw_raise_or_qm d fin hfin k]
end

mutual
theorem lowerExceptS_no_raw_raise_or_qm (errVar : Var) (cleanup handler : List Stmt)
    (hc : hasRawRaiseQm cleanup = false) (hh : hasRawRaiseQm handler = false) :
    ∀ (s : Stmt), hasRawRaiseQm (lowerExceptS errVar cleanup handler s) = false
  | .raise _ _ => by simp [lowerExceptS, hasRawRaiseQm, hasRawRaiseQmS, hasRawRaiseQm_append, hc, hh]
  | .qm _ => by simp [lowerExceptS, hasRawRaiseQm, hasRawRaiseQmS, hasRawRaiseQm_append, hc, hh]
  | .ite _ s1 s2 => by
    simp [lowerExceptS, hasRawRaiseQm, hasRawRaiseQmS,
          lowerExcept_no_raw_raise_or_qm errVar cleanup handler hc hh s1,
          lowerExcept_no_raw_raise_or_qm errVar cleanup handler hc hh s2]
  | .loop _ body => by
    simp [lowerExceptS, hasRawRaiseQm, hasRawRaiseQmS,
          lowerExcept_no_raw_raise_or_qm errVar cleanup handler hc hh body]
  | .alloc _ _ | .dup _ _ | .mov _ _ | .drop _ | .borrow _ _ | .endb _ | .print _ |
    .write _ _ | .store _ _ | .load _ _ | .dropf _ | .nop | .call _ _ _ | .ret _ |
    .brk _ | .cont _ | .lend _ _ | .lnew _ | .lpush _ _ | .lget _ _ _ | .lset _ _ _ | .lpop _ _ | .dnew _ | .dset _ _ _ | .dget _ _ _ | .ddel _ _ _ | .snew _ | .sadd _ _ | .sdel _ _ | .shas _ _ _ | .mborrow _ _ | .mwrite _ _ | .endmb _ => rfl

/-- `lowerExcept` eliminates all raw `raise` and `qm` nodes. -/
theorem lowerExcept_no_raw_raise_or_qm (errVar : Var) (cleanup handler : List Stmt)
    (hc : hasRawRaiseQm cleanup = false) (hh : hasRawRaiseQm handler = false) :
    ∀ (body : List Stmt), hasRawRaiseQm (lowerExcept errVar cleanup handler body) = false
  | [] => rfl
  | s :: k => by
    simp [lowerExcept, hasRawRaiseQm_append,
          lowerExceptS_no_raw_raise_or_qm errVar cleanup handler hc hh s,
          lowerExcept_no_raw_raise_or_qm errVar cleanup handler hc hh k]
end

/-- Exact syntactic guarantee: `lowerFin` places `fin` immediately before every exit. -/
theorem lowerFin_ret_prefix (d : Nat) (fin : List Stmt) (x : Var) (k : List Stmt) :
    lowerFin d fin (.ret x :: k) = (fin ++ [.ret x]) ++ lowerFin d fin k := rfl

theorem lowerFin_raise_prefix (d : Nat) (fin : List Stmt) (e x : Var) (k : List Stmt) :
    lowerFin d fin (.raise e x :: k) =
      (.alloc e 1 :: .store e x :: fin ++ [.ret e]) ++ lowerFin d fin k := rfl

theorem lowerFin_qm_prefix (d : Nat) (fin : List Stmt) (r : Var) (k : List Stmt) :
    lowerFin d fin (.qm r :: k) = .ite r (fin ++ [.ret r]) [] :: lowerFin d fin k := rfl

theorem lowerFin_brk_prefix (fin : List Stmt) (ds : List Var) (k : List Stmt) :
    lowerFin 0 fin (.brk ds :: k) = (fin ++ [.brk ds]) ++ lowerFin 0 fin k := rfl

theorem lowerFin_cont_prefix (fin : List Stmt) (ds : List Var) (k : List Stmt) :
    lowerFin 0 fin (.cont ds :: k) = (fin ++ [.cont ds]) ++ lowerFin 0 fin k := rfl

theorem lowerFin_inner_brk (d : Nat) (fin : List Stmt) (ds : List Var) (k : List Stmt) :
    lowerFin (d + 1) fin (.brk ds :: k) = .brk ds :: lowerFin (d + 1) fin k := rfl

theorem lowerFin_inner_cont (d : Nat) (fin : List Stmt) (ds : List Var) (k : List Stmt) :
    lowerFin (d + 1) fin (.cont ds :: k) = .cont ds :: lowerFin (d + 1) fin k := rfl

/-! ## Compositional ownership typing for `try` / `finally` -/

/-- Typing requirement on a `finally` cleanup sequence `fin` relative to an exit
    context `Γ`. -/
structure FinValid (F : FnTab) (N : Nat) (fin : List Stmt) : Prop where
  noLend : noLend fin = true
  onRet  : ∀ L Γ x, Γ x = some .own → NoLocalBor Γ →
    ∃ Γ', WTL F N L Γ fin Γ' ∧ Γ' x = some .own ∧ NoLocalBor Γ'
  onJump : ∀ L Γi Γ ds, NoLocalBor Γ → (∀ v ∈ ds, Γ v ≠ some .par) →
    Sub (clr Γ ds) Γi →
    ∃ Γ', WTL F N (Γi :: L) Γ fin Γ' ∧ NoLocalBor Γ' ∧
      (∀ v ∈ ds, Γ' v ≠ some .par) ∧ Sub (clr Γ' ds) Γi

theorem mayOK_upd_none {N : Nat} {Γ : Ctx} {x : Var} (h : MayOK N Γ) :
    MayOK N (upd Γ x none) := by
  intro y hy
  by_cases e : y = x
  · subst e; simp [upd] at hy
  · simp [upd, e] at hy
    obtain ⟨hlt, hnb⟩ := h y hy
    refine ⟨hlt, fun z => ?_⟩
    by_cases ez : z = x
    · subst ez; simp [upd]
    · simp [upd, ez]; exact hnb z

theorem mayOK_upd_own {N : Nat} {Γ : Ctx} {x : Var} (h : MayOK N Γ) :
    MayOK N (upd Γ x (some .own)) := by
  intro y hy
  by_cases e : y = x
  · subst e; simp [upd] at hy
  · simp [upd, e] at hy
    obtain ⟨hlt, hnb⟩ := h y hy
    refine ⟨hlt, fun z => ?_⟩
    by_cases ez : z = x
    · subst ez; simp [upd]
    · simp [upd, ez]; exact hnb z

theorem mayOK_upd_bor {N : Nat} {Γ : Ctx} {b x : Var} (h : MayOK N Γ) (hox : Γ x = some .own) :
    MayOK N (upd Γ b (some (.bor x))) := by
  intro y hy
  by_cases e : y = b
  · subst e; simp [upd] at hy
  · simp [upd, e] at hy
    obtain ⟨hlt, hnb⟩ := h y hy
    refine ⟨hlt, fun z => ?_⟩
    by_cases ez : z = b
    · subst ez; simp [upd]; intro heq; subst heq; rw [hox] at hy; cases hy
    · simp [upd, ez]; exact hnb z

theorem mayOK_upd_mbor {N : Nat} {Γ : Ctx} {b x : Var} (h : MayOK N Γ) (hox : Γ x = some .own) :
    MayOK N (upd Γ b (some (.mbor x))) := by
  intro y hy
  by_cases e : y = b
  · subst e; simp [upd] at hy
  · simp [upd, e] at hy
    obtain ⟨hlt, hnb⟩ := h y hy
    refine ⟨hlt, fun z => ?_⟩
    by_cases ez : z = b
    · subst ez; simp [upd]; intro heq; subst heq; rw [hox] at hy; cases hy
    · simp [upd, ez]; exact hnb z

theorem mayOK_afterArgs {N : Nat} {Γ : Ctx} (h : MayOK N Γ) :
    ∀ (as : List ((Var × Mode) × Var)), MayOK N (afterArgs Γ as)
  | [] => h
  | ((_, _), _) :: rest => by
    simp only [afterArgs]
    split
    · exact mayOK_afterArgs (mayOK_upd_none h) rest
    · exact mayOK_afterArgs h rest

/-- **Lowering soundness for `try`/`finally`.** -/
theorem lowerFin_wt {F : FnTab} {N : Nat} {fin : List Stmt} (hfin : FinValid F N fin)
    (d : Nat) {L : List Ctx} {Γ Γ' : Ctx} {body : List Stmt}
    (h : WTL F N L Γ body Γ') (hmay : MayOK N Γ) :
    WTL F N L Γ (lowerFin d fin body) Γ' := by
  induction h generalizing d with
  | nil => exact .nil
  | alloc hx hn _ ih => exact .alloc hx hn (ih d (mayOK_upd_own hmay))
  | dup hy hn hu _ ih => exact .dup hy hn hu (ih d (mayOK_upd_own hmay))
  | mov hy hn hox hnb _ ih => exact .mov hy hn hox hnb (ih d (mayOK_upd_own (mayOK_upd_none hmay)))
  | drop hox hnb _ ih => exact .drop hox hnb (ih d (mayOK_upd_none hmay))
  | borrow hb hn hox hnm _ ih => exact .borrow hb hn hox hnm (ih d (mayOK_upd_bor hmay hox))
  | endb hb _ ih => exact .endb hb (ih d (mayOK_upd_none hmay))
  | print hu _ ih => exact .print hu (ih d hmay)
  | write hox hnb _ ih => exact .write hox hnb (ih d hmay)
  | store hox hnbx hoy hnby _ ih => exact .store hox hnbx hoy hnby (ih d (mayOK_upd_none hmay))
  | load hy hn hu _ ih => exact .load hy hn hu (ih d (mayOK_upd_own hmay))
  | ite hu _ _ hs1 hs2 hmayj _ ih1 ih2 ihk =>
    exact .ite hu (ih1 d hmay) (ih2 d hmay) hs1 hs2 hmayj (ihk d hmayj)
  | loop hs1 hmayi hu _ hsb _ ihb ihk =>
    exact .loop hs1 hmayi hu (ihb (d + 1) hmayi) hsb (ihk d hmayi)
  | dropf ht hnb _ ih => exact .dropf ht hnb (ih d (mayOK_upd_none hmay))
  | nop hs hmay2 _ ih => exact .nop hs hmay2 (ih d hmay2)
  | call fd hf hlen hargs hdst hnone _ ih =>
    exact .call fd hf hlen hargs hdst hnone (ih d (mayOK_upd_own (mayOK_afterArgs hmay _)))
  | ret hox hnb hnl =>
    obtain ⟨_, hw, hox1, hnb1⟩ := hfin.onRet _ _ _ hox hnb
    simpa [lowerFin, lowerFinS, List.append_assoc] using
      WTL.append hw (.ret hox1 hnb1 (noLend_lowerFin d fin hfin.noLend hnl))
  | brk hnb hnp hs hnl =>
    cases d with
    | zero =>
      obtain ⟨_, hw, hnb1, hnp1, hs1⟩ := hfin.onJump _ _ _ _ hnb hnp hs
      simpa [lowerFin, lowerFinS, List.append_assoc] using
        WTL.append hw (.brk hnb1 hnp1 hs1 (noLend_lowerFin 0 fin hfin.noLend hnl))
    | succ d' =>
      exact .brk hnb hnp hs (noLend_lowerFin (d' + 1) fin hfin.noLend hnl)
  | cont hnb hnp hs hnl =>
    cases d with
    | zero =>
      obtain ⟨_, hw, hnb1, hnp1, hs1⟩ := hfin.onJump _ _ _ _ hnb hnp hs
      simpa [lowerFin, lowerFinS, List.append_assoc] using
        WTL.append hw (.cont hnb1 hnp1 hs1 (noLend_lowerFin 0 fin hfin.noLend hnl))
    | succ d' =>
      exact .cont hnb hnp hs (noLend_lowerFin (d' + 1) fin hfin.noLend hnl)
  | @raise L Γ Γ' e x k he hne hox hnb hnl =>
    have hne_var : x ≠ e := fun h => by subst h; rw [hne] at hox; cases hox
    have hnb1 : NoBor (upd Γ e (some .own)) x := fun y => by
      unfold upd; by_cases ey : y = e <;> simp [ey]; exact hnb y x
    have hownx : upd Γ e (some .own) x = some .own := by
      rw [upd_other _ _ hne_var]; exact hox
    have hown_e : upd (upd Γ e (some .own)) x none e = some .own := by
      rw [upd_other _ _ (Ne.symm hne_var), upd_same]
    have hnb_all : NoLocalBor (upd (upd Γ e (some .own)) x none) := by
      intro y l; unfold upd
      by_cases ex : y = x <;> simp [ex]
      by_cases ee : y = e <;> simp [ee]
      exact hnb y l
    obtain ⟨_, hw, hox1, hnb_end⟩ := hfin.onRet L _ e hown_e hnb_all
    exact .alloc he hne (.store (by simp [upd]) (fun y => by
        unfold upd; by_cases ey : y = e <;> simp [ey]; exact hnb y e)
      hownx hnb1 (by
        simpa [lowerFin, lowerFinS, List.append_assoc] using
          WTL.append hw (.ret hox1 hnb_end (noLend_lowerFin d fin hfin.noLend hnl))))
  | lnew hx hn _ ih => exact .lnew hx hn (ih d (mayOK_upd_own hmay))
  | lpush hox hnbx hoy hnby _ ih => exact .lpush hox hnbx hoy hnby (ih d (mayOK_upd_none hmay))
  | lget hy hn hux hui _ ih => exact .lget hy hn hux hui (ih d (mayOK_upd_own hmay))
  | lset hox hnbx hui hoy hnby _ ih => exact .lset hox hnbx hui hoy hnby (ih d (mayOK_upd_none hmay))
  | lpop hy hn hox hnbx _ ih => exact .lpop hy hn hox hnbx (ih d (mayOK_upd_own hmay))
  | dnew hx hn _ ih => exact .dnew hx hn (ih d (mayOK_upd_own hmay))
  | dset hod hnbd hok hnbk hov hnbv hdk hdv hkv _ ih =>
      exact .dset hod hnbd hok hnbk hov hnbv hdk hdv hkv (ih d (mayOK_upd_none (mayOK_upd_none hmay)))
  | dget hy hn hud huk _ ih => exact .dget hy hn hud huk (ih d (mayOK_upd_own hmay))
  | ddel hy hn hod hnbd huk _ ih => exact .ddel hy hn hod hnbd huk (ih d (mayOK_upd_own hmay))
  | snew hx hn _ ih => exact .snew hx hn (ih d (mayOK_upd_own hmay))
  | sadd hox hnbx hoy hnby hxy _ ih => exact .sadd hox hnbx hoy hnby hxy (ih d (mayOK_upd_none hmay))
  | sdel hox hnbx huk _ ih => exact .sdel hox hnbx huk (ih d hmay)
  | shas hy hn hux huk _ ih => exact .shas hy hn hux huk (ih d (mayOK_upd_own hmay))
  | mborrow hb hnb hox hnbx _ ih => exact .mborrow hb hnb hox hnbx (ih d (mayOK_upd_mbor hmay hox))
  | mwrite hb _ ih => exact .mwrite hb (ih d hmay)
  | endmb hb _ ih => exact .endmb hb (ih d (mayOK_upd_none hmay))
  | @qm L Γ Γ' r k hox hnb _ ih =>
    obtain ⟨_, hw, hox1, hnb1⟩ := hfin.onRet L Γ r hox hnb
    exact .ite ⟨by simp [hox], by simp [hox], fun y hy => (hnb y r).2 hy⟩ (WTL.append hw (.ret hox1 hnb1 rfl)) .nil
      (Sub.refl _) (Sub.refl _) hmay (ih d hmay)

/-- **Typing theorem for `try body finally fin`.** -/
theorem tryFin_wt {F : FnTab} {N : Nat} {L : List Ctx} {Γ Γ1 Γ2 : Ctx}
    {body fin : List Stmt} (hfin : FinValid F N fin)
    (hbody : WTL F N L Γ body Γ1) (hmay : MayOK N Γ)
    (htail : WTL F N L Γ1 fin Γ2) :
    WTL F N L Γ (tryFin body fin) Γ2 :=
  WTL.append (lowerFin_wt hfin 0 hbody hmay) htail

/-- **INV-1 / THM-1 for `try`/`finally`.** -/
theorem tryFin_no_memory_error {F : FnTab} {N : Nat} {Γ1 Γ2 : Ctx}
    {body fin : List Stmt} (hF : FnsOK F N) (hfin : FinValid F N fin)
    (hbody : WT F N Ctx.empty body Γ1) (htail : WT F N Γ1 fin Γ2) (n : Nat) :
    stepN F N n (Conf.init (tryFin body fin)) ≠ Conf.err :=
  no_memory_error hF (tryFin_wt hfin hbody (fun _ h => by simp [Ctx.empty] at h) htail) n

/-- **Refcount invariant for `try`/`finally`.** -/
theorem tryFin_rc_invariant {F : FnTab} {N : Nat} {Γ1 Γ2 : Ctx}
    {body fin : List Stmt} (hF : FnsOK F N) (hfin : FinValid F N fin)
    (hbody : WT F N Ctx.empty body Γ1) (htail : WT F N Γ1 fin Γ2)
    (n : Nat) {s : St} {k : List Stmt}
    (hr : stepN F N n (Conf.init (tryFin body fin)) = Conf.run s k) :
    (∀ a c, s.H a = some c → c.rc = refs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧
    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) :=
  rc_invariant hF (tryFin_wt hfin hbody (fun _ h => by simp [Ctx.empty] at h) htail) n hr

/-- **THM-ELISION for `try`/`finally`.** -/
theorem tryFin_elision_sound {F : FnTab} {N : Nat} {Γ1 Γ2 : Ctx}
    {body fin : List Stmt} (hF : FnsOK F N) (hfin : FinValid F N fin)
    (hbody : WT F N Ctx.empty body Γ1) (htail : WT F N Γ1 fin Γ2) (n : Nat) :
    (stepN F N n (Conf.init (tryFin body fin))).obs =
      (stepN (arcF F) N n (Conf.init (arcL (tryFin body fin)))).obs ∧
    stepN (arcF F) N n (Conf.init (arcL (tryFin body fin))) ≠ Conf.err :=
  elision_sound hF (tryFin_wt hfin hbody (fun _ h => by simp [Ctx.empty] at h) htail) n

/-! ## `with` resource-scope blocks (built on `try`/`finally`) -/

/-- A `with` block lowers to `tryFin body [.dropf r]`: `dropf r` releases resource `r`
    exactly once on every exit path and is a safe no-op if `r` was already moved. -/
def withBlock (r : Var) (body : List Stmt) : List Stmt :=
  tryFin body [.dropf r]

theorem withBlock_post_none {Γ : Ctx} {r : Var} : upd Γ r none r = none := upd_same _ _ _

/-- `dropf r` is a valid `finally` cleanup at a return/error exit whenever `r` is not
    borrowed, not a borrowed parameter, and distinct from the returned value. -/
theorem finDropf_ret_wt {F : FnTab} {N : Nat} {L : List Ctx} {Γ : Ctx} {r x : Var}
    (ht : Γ r = none ∨ Γ r = some .own ∨ Γ r = some .may)
    (hnb : NoBor Γ r) (hne : x ≠ r) (hox : Γ x = some .own)
    (hnb_all : ∀ y l, Γ y ≠ some (.bor l)) :
    WTL F N L Γ [.dropf r] (upd Γ r none) ∧
    upd Γ r none x = some .own ∧
    (∀ y l, upd Γ r none y ≠ some (.bor l)) := by
  refine ⟨.dropf ht hnb .nil, ?_, ?_⟩
  · rw [upd_other _ _ hne]; exact hox
  · intro y l hy
    by_cases e : y = r
    · subst e; simp [upd] at hy
    · simp [upd, e] at hy; exact hnb_all y l hy

/-! ## Non-vacuity examples for `try`/`finally` and `with` -/

def tfSentinel : List Stmt := [.print 0, .dropf 0]
def tfRaiseBody : List Stmt := [.alloc 0 7, .alloc 1 42, .raise 2 1]
def tfRaiseProg : List Stmt := tryFin tfRaiseBody tfSentinel

/-- `finally` prints `7` before `raise` returns the error cell holding `42`. -/
example : (stepN (fun _ => none) 6 30 (Conf.init tfRaiseProg)).obs = .trace [7] true := rfl

/-- `try`/`finally` inside a loop with `break`: `finally` prints and frees `1`. -/
def tfBrkProg : List Stmt :=
  [ .alloc 0 1,
    .loop 0 (tryFin [.alloc 1 9, .brk [1]] [.print 1, .dropf 1]),
    .drop 0 ]

example : (stepN (fun _ => none) 6 40 (Conf.init tfBrkProg)).obs = .trace [9] true := rfl

example : (match stepN (fun _ => none) 6 40 (Conf.init tfBrkProg) with
    | .run s _ => (List.range 4).map s.H
    | _ => []) = List.replicate 4 none := rfl

/-- `with` block with early `break` releases resource `1` and leaves the heap empty. -/
def withBrkProg : List Stmt :=
  [ .alloc 0 1,
    .loop 0 (withBlock 1 [.alloc 1 11, .print 1, .brk []]),
    .drop 0 ]

example : (stepN (fun _ => none) 6 40 (Conf.init withBrkProg)).obs = .trace [11] true := rfl

example : (match stepN (fun _ => none) 6 40 (Conf.init withBrkProg) with
    | .run s _ => (List.range 4).map s.H
    | _ => []) = List.replicate 4 none := rfl

/-- `try`/`except`/`finally`: `raise` is caught by the handler (prints payload `5`),
    then `finally` prints `8` and frees `0`, leaving the heap completely empty. -/
def tfExceptProg : List Stmt :=
  tryExceptFin
    [.alloc 0 8, .alloc 1 5, .raise 2 1]
    3
    []
    [.load 4 3, .print 4, .drop 4, .drop 3]
    [.print 0, .dropf 0]

example : (stepN (fun _ => none) 6 40 (Conf.init tfExceptProg)).obs = .trace [8, 5] true := rfl

example : (match stepN (fun _ => none) 6 40 (Conf.init tfExceptProg) with
    | .run s _ => (List.range 6).map s.H
    | _ => []) = List.replicate 6 none := rfl


/-! ## Compositional ownership typing for `try` / `except` / `finally` (incl. re-raise) -/

mutual
theorem noLend_lowerExceptS (errVar : Var) (cleanup handler : List Stmt)
    (hc : noLend cleanup = true) (hh : noLend handler = true) :
    ∀ (s : Stmt), noLend [s] = true → noLend (lowerExceptS errVar cleanup handler s) = true
  | .raise _ _, _ => by
    simp [lowerExceptS, noLend, Stmt.isLend, noLend_append, hc, hh]
  | .qm _, _ => by
    simp [lowerExceptS, noLend, Stmt.isLend]
  | .ite _ _ _, _ => by
    simp [lowerExceptS, noLend, Stmt.isLend]
  | .loop _ _, _ => by
    simp [lowerExceptS, noLend, Stmt.isLend]
  | .lend _ _, h => by
    simp [noLend, Stmt.isLend] at h
  | .alloc _ _, _ | .dup _ _, _ | .mov _ _, _ | .drop _, _ | .borrow _ _, _ | .endb _, _
  | .print _, _ | .write _ _, _ | .store _ _, _ | .load _ _, _ | .dropf _, _ | .nop, _
  | .call _ _ _, _ | .ret _, _ | .brk _, _ | .cont _, _ | .lnew _, _ | .lpush _ _, _ | .lget _ _ _, _ | .lset _ _ _, _ | .lpop _ _, _ | .dnew _, _ | .dset _ _ _, _ | .dget _ _ _, _ | .ddel _ _ _, _ | .snew _, _ | .sadd _ _, _ | .sdel _ _, _ | .shas _ _ _, _ | .mborrow _ _, _ | .mwrite _ _, _ | .endmb _, _ => rfl

theorem noLend_lowerExcept (errVar : Var) (cleanup handler : List Stmt)
    (hc : noLend cleanup = true) (hh : noLend handler = true) :
    ∀ (body : List Stmt), noLend body = true →
      noLend (lowerExcept errVar cleanup handler body) = true
  | [], _ => rfl
  | s :: k, h => by
    simp only [noLend, Bool.and_eq_true] at h
    exact noLend_append
      (noLend_lowerExceptS errVar cleanup handler hc hh s (by simp [noLend, h.1]))
      (noLend_lowerExcept errVar cleanup handler hc hh k h.2)
end

/-- Typing requirement on an `except errVar: cleanup; handler` block:
    at any `raise` or `?` site (where no local borrow is live), `errVar` is free
    to receive the moved error value, `cleanup` releases the try-block's locals,
    and `handler` is well-typed (including re-raising via `raise` or returning via
    `ret`, which `lowerFin` will subsequently wrap with `finally`). -/
structure ExceptValid (F : FnTab) (N : Nat) (errVar : Var)
    (cleanup handler : List Stmt) : Prop where
  errLt : errVar < N
  noLendCleanup : noLend cleanup = true
  noLendHandler : noLend handler = true
  onRaise : ∀ L Γ Γ' e x k_dead,
    e < N → Γ e = none → Γ x = some .own → NoLocalBor Γ →
    noLend k_dead = true →
    let Γ1 := upd (upd Γ e (some .own)) x none
    Γ1 errVar = none ∧
    WTL F N L (upd (upd Γ1 e none) errVar (some .own)) ((cleanup ++ handler) ++ k_dead) Γ'
  onQm : ∀ L Γ r,
    Γ r = some .own → NoLocalBor Γ →
    Γ errVar = none ∧
    ∃ Γ1, WTL F N L (upd (upd Γ r none) errVar (some .own)) (cleanup ++ handler) Γ1 ∧ Sub Γ1 Γ

/-- **Lowering soundness for `try` / `except`.** -/
theorem lowerExcept_wt {F : FnTab} {N : Nat} {errVar : Var}
    {cleanup handler : List Stmt} (hex : ExceptValid F N errVar cleanup handler)
    {L : List Ctx} {Γ Γ' : Ctx} {body : List Stmt}
    (h : WTL F N L Γ body Γ') (hmay : MayOK N Γ) :
    WTL F N L Γ (lowerExcept errVar cleanup handler body) Γ' := by
  induction h with
  | nil => exact .nil
  | alloc hx hn _ ih => exact .alloc hx hn (ih (mayOK_upd_own hmay))
  | dup hy hn hu _ ih => exact .dup hy hn hu (ih (mayOK_upd_own hmay))
  | mov hy hn hox hnb _ ih => exact .mov hy hn hox hnb (ih (mayOK_upd_own (mayOK_upd_none hmay)))
  | drop hox hnb _ ih => exact .drop hox hnb (ih (mayOK_upd_none hmay))
  | borrow hb hn hox hnm _ ih => exact .borrow hb hn hox hnm (ih (mayOK_upd_bor hmay hox))
  | endb hb _ ih => exact .endb hb (ih (mayOK_upd_none hmay))
  | print hu _ ih => exact .print hu (ih hmay)
  | write hox hnb _ ih => exact .write hox hnb (ih hmay)
  | store hox hnbx hoy hnby _ ih => exact .store hox hnbx hoy hnby (ih (mayOK_upd_none hmay))
  | load hy hn hu _ ih => exact .load hy hn hu (ih (mayOK_upd_own hmay))
  | ite hu _ _ hs1 hs2 hmayj _ ih1 ih2 ihk =>
    exact .ite hu (ih1 hmay) (ih2 hmay) hs1 hs2 hmayj (ihk hmayj)
  | loop hs1 hmayi hu _ hsb _ ihb ihk =>
    exact .loop hs1 hmayi hu (ihb hmayi) hsb (ihk hmayi)
  | dropf ht hnb _ ih => exact .dropf ht hnb (ih (mayOK_upd_none hmay))
  | nop hs hmay2 _ ih => exact .nop hs hmay2 (ih hmay2)
  | call fd hf hlen hargs hdst hnone _ ih =>
    exact .call fd hf hlen hargs hdst hnone (ih (mayOK_upd_own (mayOK_afterArgs hmay _)))
  | ret hox hnb hnl =>
    exact .ret hox hnb (noLend_lowerExcept errVar cleanup handler hex.noLendCleanup hex.noLendHandler _ hnl)
  | brk hnb hnp hs hnl =>
    exact .brk hnb hnp hs (noLend_lowerExcept errVar cleanup handler hex.noLendCleanup hex.noLendHandler _ hnl)
  | cont hnb hnp hs hnl =>
    exact .cont hnb hnp hs (noLend_lowerExcept errVar cleanup handler hex.noLendCleanup hex.noLendHandler _ hnl)
  | @raise L Γ Γ' e x k he hne hox hnb hnl =>
    have hne_var : x ≠ e := fun h => by subst h; rw [hne] at hox; cases hox
    have hnb1 : NoBor (upd Γ e (some .own)) x := fun y => by
      unfold upd; by_cases ey : y = e <;> simp [ey]; exact hnb y x
    have hownx : upd Γ e (some .own) x = some .own := by
      rw [upd_other _ _ hne_var]; exact hox
    have hown_e : upd (upd Γ e (some .own)) x none e = some .own := by
      rw [upd_other _ _ (Ne.symm hne_var), upd_same]
    have hnb_e : NoBor (upd (upd Γ e (some .own)) x none) e := fun y => by
      unfold upd
      by_cases ex : y = x <;> simp [ex]
      by_cases ee : y = e <;> simp [ee]
      exact hnb y e
    have hnl' : noLend (lowerExcept errVar cleanup handler k) = true :=
      noLend_lowerExcept errVar cleanup handler hex.noLendCleanup hex.noLendHandler k hnl
    obtain ⟨herrNone, hw⟩ := hex.onRaise L Γ Γ' e x _ he hne hox hnb hnl'
    exact .alloc he hne (.store (by simp [upd]) (fun y => by
        unfold upd; by_cases ey : y = e <;> simp [ey]; exact hnb y e)
      hownx hnb1 (.mov hex.errLt herrNone hown_e hnb_e (by
        simpa [lowerExcept, lowerExceptS, List.append_assoc] using hw)))
  | lnew hx hn _ ih => exact .lnew hx hn (ih (mayOK_upd_own hmay))
  | lpush hox hnbx hoy hnby _ ih => exact .lpush hox hnbx hoy hnby (ih (mayOK_upd_none hmay))
  | lget hy hn hux hui _ ih => exact .lget hy hn hux hui (ih (mayOK_upd_own hmay))
  | lset hox hnbx hui hoy hnby _ ih => exact .lset hox hnbx hui hoy hnby (ih (mayOK_upd_none hmay))
  | lpop hy hn hox hnbx _ ih => exact .lpop hy hn hox hnbx (ih (mayOK_upd_own hmay))
  | dnew hx hn _ ih => exact .dnew hx hn (ih (mayOK_upd_own hmay))
  | dset hod hnbd hok hnbk hov hnbv hdk hdv hkv _ ih =>
      exact .dset hod hnbd hok hnbk hov hnbv hdk hdv hkv (ih (mayOK_upd_none (mayOK_upd_none hmay)))
  | dget hy hn hud huk _ ih => exact .dget hy hn hud huk (ih (mayOK_upd_own hmay))
  | ddel hy hn hod hnbd huk _ ih => exact .ddel hy hn hod hnbd huk (ih (mayOK_upd_own hmay))
  | snew hx hn _ ih => exact .snew hx hn (ih (mayOK_upd_own hmay))
  | sadd hox hnbx hoy hnby hxy _ ih => exact .sadd hox hnbx hoy hnby hxy (ih (mayOK_upd_none hmay))
  | sdel hox hnbx huk _ ih => exact .sdel hox hnbx huk (ih hmay)
  | shas hy hn hux huk _ ih => exact .shas hy hn hux huk (ih (mayOK_upd_own hmay))
  | mborrow hb hnb hox hnbx _ ih => exact .mborrow hb hnb hox hnbx (ih (mayOK_upd_mbor hmay hox))
  | mwrite hb _ ih => exact .mwrite hb (ih hmay)
  | endmb hb _ ih => exact .endmb hb (ih (mayOK_upd_none hmay))
  | @qm L Γ Γ' r k hox hnb _ ih =>
    obtain ⟨herrNone, Γ1, hw, hsub⟩ := hex.onQm L Γ r hox hnb
    have hnb_r : NoBor Γ r := fun y => hnb y r
    exact .ite ⟨by simp [hox], by simp [hox], fun y hy => (hnb y r).2 hy⟩
      (.mov hex.errLt herrNone hox hnb_r hw)
      .nil hsub (Sub.refl _) hmay (ih hmay)

/-- **Typing theorem for `try body except errVar: cleanup; handler finally fin`.**
    Covers normal completion, caught `raise`/`?` with try-block local cleanup,
    re-raise inside `handler` (which `tryFin` wraps with `fin`), and `ret`/`brk`/`cont`. -/
theorem tryExceptFin_wt {F : FnTab} {N : Nat} {L : List Ctx} {Γ Γ1 Γ2 : Ctx}
    {body cleanup handler fin : List Stmt} {errVar : Var}
    (hex : ExceptValid F N errVar cleanup handler) (hfin : FinValid F N fin)
    (hbody : WTL F N L Γ body Γ1) (hmay : MayOK N Γ)
    (htail : WTL F N L Γ1 fin Γ2) :
    WTL F N L Γ (tryExceptFin body errVar cleanup handler fin) Γ2 :=
  tryFin_wt hfin (lowerExcept_wt hex hbody hmay) hmay htail

/-- **INV-1 / THM-1 for `try`/`except`/`finally`.** -/
theorem tryExceptFin_no_memory_error {F : FnTab} {N : Nat} {Γ1 Γ2 : Ctx}
    {body cleanup handler fin : List Stmt} {errVar : Var}
    (hF : FnsOK F N) (hex : ExceptValid F N errVar cleanup handler) (hfin : FinValid F N fin)
    (hbody : WT F N Ctx.empty body Γ1) (htail : WT F N Γ1 fin Γ2) (n : Nat) :
    stepN F N n (Conf.init (tryExceptFin body errVar cleanup handler fin)) ≠ Conf.err :=
  no_memory_error hF
    (tryExceptFin_wt hex hfin hbody (fun _ h => by simp [Ctx.empty] at h) htail) n

/-- **Refcount invariant for `try`/`except`/`finally`.** -/
theorem tryExceptFin_rc_invariant {F : FnTab} {N : Nat} {Γ1 Γ2 : Ctx}
    {body cleanup handler fin : List Stmt} {errVar : Var}
    (hF : FnsOK F N) (hex : ExceptValid F N errVar cleanup handler) (hfin : FinValid F N fin)
    (hbody : WT F N Ctx.empty body Γ1) (htail : WT F N Γ1 fin Γ2)
    (n : Nat) {s : St} {k : List Stmt}
    (hr : stepN F N n (Conf.init (tryExceptFin body errVar cleanup handler fin)) = Conf.run s k) :
    (∀ a c, s.H a = some c → c.rc = refs N s a ∧ 1 ≤ c.rc) ∧
    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧
    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) :=
  rc_invariant hF
    (tryExceptFin_wt hex hfin hbody (fun _ h => by simp [Ctx.empty] at h) htail) n hr

/-- **THM-ELISION for `try`/`except`/`finally`.** -/
theorem tryExceptFin_elision_sound {F : FnTab} {N : Nat} {Γ1 Γ2 : Ctx}
    {body cleanup handler fin : List Stmt} {errVar : Var}
    (hF : FnsOK F N) (hex : ExceptValid F N errVar cleanup handler) (hfin : FinValid F N fin)
    (hbody : WT F N Ctx.empty body Γ1) (htail : WT F N Γ1 fin Γ2) (n : Nat) :
    (stepN F N n (Conf.init (tryExceptFin body errVar cleanup handler fin))).obs =
      (stepN (arcF F) N n (Conf.init (arcL (tryExceptFin body errVar cleanup handler fin)))).obs ∧
    stepN (arcF F) N n (Conf.init (arcL (tryExceptFin body errVar cleanup handler fin))) ≠ Conf.err :=
  elision_sound hF
    (tryExceptFin_wt hex hfin hbody (fun _ h => by simp [Ctx.empty] at h) htail) n

/-- `try`/`except`/`finally` with try-block local cleanup (`dropf 5`) and **re-raise**
    (`.raise 4 3`) inside `except`: `finally` (`print 0; dropf 0`) runs BEFORE the
    re-raised error returns, and every cell is freed cleanly. -/
def tfReraiseProg : List Stmt :=
  tryExceptFin
    [.alloc 0 8, .alloc 5 99, .alloc 1 5, .raise 2 1]
    3
    [.dropf 5]
    [.print 3, .raise 4 3]
    [.print 0, .dropf 0]

example : (stepN (fun _ => none) 6 50 (Conf.init tfReraiseProg)).obs = .trace [8, 1] true := rfl

example : (match stepN (fun _ => none) 6 50 (Conf.init tfReraiseProg) with
    | .run s _ => (List.range 6).map s.H
    | _ => []) = List.replicate 6 none := rfl

/-- `tfExceptProg` is well-typed in the core calculus (`WT`). -/
theorem tfExceptProg_wt : WT (fun _ => none) 6 Ctx.empty tfExceptProg Ctx.empty := by
  unfold tfExceptProg tryExceptFin tryFin lowerFin lowerFinS lowerExcept lowerExceptS
  refine .alloc (by omega) rfl (.alloc (by omega) (by decide) (.alloc (by omega) (by decide)
    (.store (by decide) (by intro y; constructor <;> (intro h; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h)))
      (by decide) (by intro y; constructor <;> (intro h; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h)))
      (.mov (by omega) (by decide) (by decide)
        (by intro y; constructor <;> (intro h; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h)))
        (.load (by omega) (by decide) (by refine ⟨by decide, by decide, fun y h => ?_⟩; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h))
          (.print (by refine ⟨by decide, by decide, fun y h => ?_⟩; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h))
            (.drop (by decide) (by intro y; constructor <;> (intro h; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h)))
              (.drop (by decide) (by intro y; constructor <;> (intro h; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h)))
                (.print (by refine ⟨by decide, by decide, fun y h => ?_⟩; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h))
                  (.dropf (Or.inr (Or.inl (by decide)))
                    (by intro y; constructor <;> (intro h; simp only [upd, Ctx.empty] at h; repeat (split at h <;> try cases h)))
                    (by
                      have heq : upd (upd (upd (upd (upd (upd (upd (upd (upd (upd Ctx.empty 0 (some .own))
                        1 (some .own)) 2 (some .own)) 1 none) 2 none) 3 (some .own))
                        4 (some .own)) 4 none) 3 none) 0 none = Ctx.empty := by
                        funext v; simp only [upd, Ctx.empty]; repeat (split <;> try rfl <;> try contradiction)
                      rw [heq]; exact .nil)))))))))))

/-- `tfReraiseProg` is well-typed in the core calculus (`WT`), proving INV-1, refcount
    invariance, and THM-ELISION for `try`/`except`/`finally` with cleanup and re-raise. -/
private theorem nlb_empty : NoLocalBor Ctx.empty := fun _ _ => by simp [Ctx.empty]
private theorem nlb_own {Γ : Ctx} {x : Var} (h : NoLocalBor Γ) : NoLocalBor (upd Γ x (some .own)) :=
  fun y l => by unfold upd; by_cases e : y = x <;> simp [e]; exact h y l
private theorem nlb_none {Γ : Ctx} {x : Var} (h : NoLocalBor Γ) : NoLocalBor (upd Γ x none) :=
  fun y l => by unfold upd; by_cases e : y = x <;> simp [e]; exact h y l

theorem tfReraiseProg_wt : WT (fun _ => none) 6 Ctx.empty tfReraiseProg Ctx.empty := by
  unfold tfReraiseProg tryExceptFin tryFin lowerFin lowerFinS lowerExcept lowerExceptS
  have h0 : NoLocalBor Ctx.empty := nlb_empty
  have h1 := nlb_own (x := 0) h0
  have h2 := nlb_own (x := 5) h1
  have h3 := nlb_own (x := 1) h2
  have h4 := nlb_own (x := 2) h3
  have h5 := nlb_none (x := 1) h4
  have h6 := nlb_none (x := 2) h5
  have h7 := nlb_own (x := 3) h6
  have h8 := nlb_none (x := 5) h7
  have h9 := nlb_own (x := 4) h8
  have h10 := nlb_none (x := 3) h9
  have h11 := nlb_none (x := 0) h10
  refine .alloc (by omega) rfl (.alloc (by omega) (by decide) (.alloc (by omega) (by decide)
    (.alloc (by omega) (by decide)
      (.store (by decide) (fun y => h4 y 2) (by decide) (fun y => h4 y 1)
        (.mov (by omega) (by decide) (by decide) (fun y => h5 y 2)
          (.dropf (Or.inr (Or.inl (by decide))) (fun y => h7 y 5)
            (.print ⟨by decide, by decide, fun y => (h8 y 3).2⟩
              (.alloc (by omega) (by decide)
                (.store (by decide) (fun y => h9 y 4) (by decide) (fun y => h9 y 3)
                  (.print ⟨by decide, by decide, fun y => (h10 y 0).2⟩
                    (.dropf (Or.inr (Or.inl (by decide))) (fun y => h10 y 0)
                      (.ret (by decide) h11 rfl))))))))))))

end Tauraro
