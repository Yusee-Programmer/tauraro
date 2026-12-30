/-
  Non-local exits: what `break` / `continue`, `raise` and `?` do to the
  running frame, in every reachable state of a well-typed program.

  The safety theorems of `Safety.lean` / `Leak.lean` / `Cycle.lean` /
  `Elision.lean` already cover the extended language (every exit statement
  is a case of `exec_good`, `exec_sf` and `sim_exec`). This file states the
  exit-specific facts directly:
  * `break_exit` / `continue_exit`: the exit releases exactly the locals of
    the exited scope. It jumps to the innermost loop's marker, its
    flag-guarded releases are the next statements, and the frame left after
    them agrees with the loop's invariant context `Γi`, from which the code
    after the loop (resp. the loop test) is typed. So every owning local
    that is dead after the loop is among the released locals (no leak), and
    each released local is cleared by its release (released once: a second
    `dropf` of the same local is a no-op).
  * `raise_exit`: `raise e x` in a callee, after its four machine steps,
    hands a fresh error cell whose field owns the payload to the caller's
    receiving local; the payload's own reference is moved, not released; the
    cleanup chain puts every other live slot of the callee frame on the
    pending list.
  * `qm_exit`: `r?` on an error continues as `ret r` (the error value is
    propagated as-is, owned by the receiver), on Ok it does nothing.
-/
import Tauraro.Safety

namespace Tauraro

theorem clrR_mem : ∀ {R : Var → Option Slot} {ds : List Var} {d : Var}, d ∈ ds → clrR R ds d = none
  | R, d' :: ds, d, h => by
    simp only [clrR]
    by_cases hm : d ∈ ds
    · exact clrR_mem hm
    · have : d = d' := by
        cases h with
        | head => rfl
        | tail _ h' => exact absurd h' hm
      subst this
      rw [clrR_not_mem hm]; simp
where
  clrR_not_mem : ∀ {R : Var → Option Slot} {ds : List Var} {d : Var}, d ∉ ds → clrR R ds d = R d
    | _, [], _, _ => rfl
    | R, d' :: ds, d, h => by
      simp only [clrR]
      rw [clrR_not_mem (fun hm => h (List.mem_cons_of_mem _ hm))]
      exact upd_other _ _ (fun e => h (e ▸ List.mem_cons_self _ _))

/-- A reachable `run` state of a well-typed program is good. -/
theorem reach_good {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {k : List Stmt}
    (h : stepN F N n (Conf.init P) = Conf.run s k) : Good F N Γf (.run s k) := by
  have hg := good_stepN hF n (good_init hP)
  rw [h] at hg; exact hg

/-- Shared part of `break` / `continue`: the head of a good continuation is an
    exit statement typed in a loop with invariant `Γi`, whose marker is the
    first one in the rest of the continuation. -/
theorem exit_inv {F N Γf} {s : St} {i : Stmt} {ds : List Var} {k : List Stmt}
    (hi : i = .brk ds ∨ i = .cont ds) (hg : Good F N Γf (.run s (i :: k))) :
    ∃ L0 Γi Γe x body k', atLend k = .lend x body :: k' ∧ LoopOK F N L0 Γi x body ∧
      KT F N L0 Γi k' Γe ∧ CtxOK N Γi (clrR s.R ds) := by
  obtain ⟨L, Γ, Γe, hK, _, hI, _⟩ := hg
  obtain ⟨k0, tl, Γb, he, hw, htl⟩ := KT_split hK
  cases k0 with
  | nil =>
    cases L with
    | nil => obtain ⟨rfl, _⟩ := htl; cases he
    | cons _ _ =>
      obtain ⟨_, _, _, rfl, _⟩ := htl
      simp only [List.nil_append, List.cons.injEq] at he
      rcases hi with rfl | rfl <;> cases he.1
  | cons j k0' =>
    simp only [List.cons_append, List.cons.injEq] at he
    obtain ⟨rfl, rfl⟩ := he
    rcases hi with rfl | rfl
    · cases hw with
      | brk hnb _ hsub hnl =>
        obtain ⟨x, body, k', rfl, _, hl, hK'⟩ := htl
        exact ⟨_, _, Γe, x, body, k', by rw [atLend_skip hnl, atLend_lend], hl, hK',
          (hI.ctx.clr hnb ds).sub hsub hl.1⟩
    · cases hw with
      | cont hnb _ hsub hnl =>
        obtain ⟨x, body, k', rfl, _, hl, hK'⟩ := htl
        exact ⟨_, _, Γe, x, body, k', by rw [atLend_skip hnl, atLend_lend], hl, hK',
          (hI.ctx.clr hnb ds).sub hsub hl.1⟩

/-- **`break` releases exactly the exited scope.** In a reachable state whose
    next statement is `brk ds`, the step jumps past the innermost loop's
    marker after scheduling the flag-guarded release (`dropf`) of every local
    in `ds`; after those releases the frame (`clrR s.R ds`, where every local
    of `ds` is gone) agrees with the loop invariant `Γi`, the context from
    which the code after the loop (`k'`) is typed. In particular every owning
    local not in `ds` is live in `Γi`, i.e. still owned after the loop. -/
theorem break_exit {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {ds : List Var}
    {k : List Stmt} (h : stepN F N n (Conf.init P) = Conf.run s (.brk ds :: k))
    (hp : s.pend = []) :
    ∃ L0 Γi Γe x body k', atLend k = .lend x body :: k' ∧
      step F N (.run s (.brk ds :: k)) = .run s (ds.map .dropf ++ .nop :: k') ∧
      KT F N L0 Γi k' Γe ∧ CtxOK N Γi (clrR s.R ds) ∧
      (∀ d ∈ ds, clrR s.R ds d = none) ∧
      (∀ y a, s.R y = some (a, true) → y ∉ ds → Γi y ≠ none) := by
  obtain ⟨L0, Γi, Γe, x, body, k', hat, _, hK, hctx⟩ :=
    exit_inv (Or.inl rfl) (reach_good hF hP n h)
  refine ⟨L0, Γi, Γe, x, body, k', hat, by simp [step, hp, exec, hat], hK, hctx,
    fun d hd => clrR_mem hd, fun y a hy hn hΓ => ?_⟩
  have := hctx.ctxNone y hΓ
  rw [clrR_mem.clrR_not_mem hn, hy] at this
  cases this

/-- **`continue` releases exactly the exited scope** and jumps to the loop
    test (the marker), with the same guarantees as `break_exit`. -/
theorem continue_exit {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {ds : List Var}
    {k : List Stmt} (h : stepN F N n (Conf.init P) = Conf.run s (.cont ds :: k))
    (hp : s.pend = []) :
    ∃ L0 Γi Γe x body k', atLend k = .lend x body :: k' ∧
      step F N (.run s (.cont ds :: k)) =
        .run s (ds.map .dropf ++ .nop :: .lend x body :: k') ∧
      LoopOK F N L0 Γi x body ∧ KT F N L0 Γi k' Γe ∧ CtxOK N Γi (clrR s.R ds) ∧
      (∀ d ∈ ds, clrR s.R ds d = none) ∧
      (∀ y a, s.R y = some (a, true) → y ∉ ds → Γi y ≠ none) := by
  obtain ⟨L0, Γi, Γe, x, body, k', hat, hl, hK, hctx⟩ :=
    exit_inv (Or.inr rfl) (reach_good hF hP n h)
  refine ⟨L0, Γi, Γe, x, body, k', hat, by simp [step, hp, exec, hat], hl, hK, hctx,
    fun d hd => clrR_mem hd, fun y a hy hn hΓ => ?_⟩
  have := hctx.ctxNone y hΓ
  rw [clrR_mem.clrR_not_mem hn, hy] at this
  cases this

/-- **`raise` moves its payload to the receiver.** In a reachable state of a
    callee (suspended caller `f`) whose next statement is `raise e x`, four
    machine steps later the caller runs its continuation with its receiving
    local `f.dst` owning a fresh error cell (tag `1`, count `1`) whose field
    holds the payload `a` of `x`; the rest of the heap is unchanged; and the
    pending list is the callee's cleanup chain *without* `x`: every other
    live slot is released (or is a no-op marker), the payload's reference is
    not released but moved into the error cell. -/
theorem raise_exit {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {e x : Var}
    {k : List Stmt} {f : Frame} {fs : List Frame}
    (h : stepN F N n (Conf.init P) = Conf.run s (.raise e x :: k))
    (hp : s.pend = []) (hst : s.stk = f :: fs) :
    ∃ a s', s.R x = some (a, true) ∧
      stepN F N 4 (.run s (.raise e x :: k)) = .run s' f.k ∧
      s'.R = upd f.R f.dst (some (s.next, true)) ∧ s'.stk = fs ∧
      s'.H s.next = some ⟨1, 1, some a, [], [], []⟩ ∧ (∀ b, b ≠ s.next → s'.H b = s.H b) ∧
      s'.pend = slots N (upd s.R x none) ∧ s'.next = s.next + 1 ∧ s'.out = s.out := by
  obtain ⟨L, Γ, Γe, hK, _, hI, _⟩ := reach_good hF hP n h
  obtain ⟨k0, tl, Γb, he, hw, htl⟩ := KT_split hK
  -- the head of the continuation is the typed `raise`
  have hw' : WTL F N L Γ (.raise e x :: k0.tail) Γb := by
    cases k0 with
    | nil =>
      cases L with
      | nil => obtain ⟨rfl, _⟩ := htl; cases he
      | cons _ _ =>
        obtain ⟨_, _, _, rfl, _⟩ := htl
        simp only [List.nil_append, List.cons.injEq] at he
        cases he.1
    | cons j k0' =>
      simp only [List.cons_append, List.cons.injEq] at he
      obtain ⟨rfl, _⟩ := he
      exact hw
  cases hw' with
  | raise he' hΓe hΓx _ _ =>
    obtain ⟨a, hRx⟩ := hI.ctx.ctxOwn x hΓx
    have hRe := hI.ctx.ctxNone e hΓe
    have hxe : x ≠ e := by intro h; subst h; rw [hΓe] at hΓx; cases hΓx
    have hR1x : upd s.R e (some (s.next, true)) x = some (a, true) := by
      rw [upd_other _ _ hxe]; exact hRx
    have hR2e : upd (upd s.R e (some (s.next, true))) x none e = some (s.next, true) := by
      rw [upd_other _ _ (Ne.symm hxe)]; simp
    have hR : upd (upd (upd s.R e (some (s.next, true))) x none) e none = upd s.R x none := by
      funext y
      by_cases hy : y = e
      · subst hy; rw [upd_same, upd_other _ _ (Ne.symm hxe), hRe]
      · rw [upd_other _ _ hy]
        by_cases hy' : y = x
        · subst hy'; simp
        · rw [upd_other _ _ hy', upd_other _ _ hy', upd_other _ _ hy]
    refine ⟨a, { s with H := upd (upd s.H s.next (some ⟨1, 1, none, [], [], []⟩)) s.next (some ⟨1, 1, some a, [], [], []⟩),
                        R := upd f.R f.dst (some (s.next, true)), stk := fs,
                        pend := slots N (upd s.R x none), next := s.next + 1 },
      hRx, ?_, rfl, rfl, by simp, fun b hb => ?_, rfl, rfl, rfl⟩
    · simp only [stepN, step, hp, exec, upd_same, hR1x, fldPend, Option.toList,
        List.map_nil, List.nil_append, hR2e, hst, List.append_nil, hR]
    · show upd (upd s.H s.next _) s.next _ b = s.H b
      rw [upd_other _ _ hb, upd_other _ _ hb]

/-- **`?` propagates the error as-is.** In a reachable state whose next
    statement is `qm r`, the step continues with `ret r` if `r` holds an
    error (tag `≠ 0`), so the error value is returned (owned by the
    receiver, released by nobody) and the cleanup chain releases the other
    locals; on Ok it continues with the rest. -/
theorem qm_exit {F : FnTab} {N : Nat} {Γf : Ctx} {P : List Stmt}
    (hF : FnsOK F N) (hP : WT F N Ctx.empty P Γf) (n : Nat) {s : St} {r : Var}
    {k : List Stmt} (h : stepN F N n (Conf.init P) = Conf.run s (.qm r :: k))
    (hp : s.pend = []) :
    ∃ a c, s.R r = some (a, true) ∧ s.H a = some c ∧
      step F N (.run s (.qm r :: k)) = .run s (if c.val ≠ 0 then .ret r :: k else k) := by
  obtain ⟨L, Γ, Γe, hK, _, hI, _⟩ := reach_good hF hP n h
  obtain ⟨k0, tl, Γb, he, hw, htl⟩ := KT_split hK
  have hw' : WTL F N L Γ (.qm r :: k0.tail) Γb := by
    cases k0 with
    | nil =>
      cases L with
      | nil => obtain ⟨rfl, _⟩ := htl; cases he
      | cons _ _ =>
        obtain ⟨_, _, _, rfl, _⟩ := htl
        simp only [List.nil_append, List.cons.injEq] at he
        cases he.1
    | cons j k0' =>
      simp only [List.cons_append, List.cons.injEq] at he
      obtain ⟨rfl, _⟩ := he
      exact hw
  cases hw' with
  | qm hown _ _ =>
    obtain ⟨a, hRr⟩ := hI.ctx.ctxOwn r hown
    obtain ⟨c, hc⟩ := hI.live_owner hRr
    exact ⟨a, c, hRr, hc, by simp only [step, hp, exec, hRr, hc]⟩

end Tauraro
