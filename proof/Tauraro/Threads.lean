/-
  Multi-threaded ownership, Send/Shareable, Mutex, Chan, and data-race freedom (THM-4).

  Models §4 THM-4 and §5 of `docs/lang/advanced/12_formal_core.md`:
  * **Types (`TTy`)**: scalars (`int`, `float`, `bool`, `str`), `plainClass`,
    `sendClass`, `shared τ`, `mutex τ`, `atomic`, `list τ`, `chan τ`,
    `bor τ`, `mutBor τ`, and `pair τ1 τ2`.
  * **`Send` / `Shareable` judgments** matching §5 verbatim (with decidable
    checkers `isSend` / `isShareable` proved equivalent to the inductive rules).
  * **Multi-threaded operational state (`TSt`)** with per-thread local frames,
    mutex lock ownership, channel transfer buffers, and location kinds
    (`owned`, `atomicCell`, `mutexBody m`, `sharedImm`).
  * **Main theorems** (fully checked, standard Lean logic only):
    - `send_not_plain`, `send_not_borrow`, `send_not_mutBorrow`, `send_not_list`
    - `shareable_not_list`, `shareable_not_plain`, `shareable_not_borrow`, `shareable_not_mutBorrow`
    - `mutex_mutual_exclusion`
    - `spawnMove_preserves_good`, `chanSend_preserves_good`, `chanRecv_preserves_good`
    - `no_data_race` (THM-4): no two distinct threads can concurrently access
      the same non-atomic location when at least one access is a write
    - `step_preserves_good`, `stepN_no_data_race` over arbitrary valid traces.
-/

namespace Tauraro.Threads

abbrev ThreadId := Nat
abbrev LocId    := Nat
abbrev MutexId  := Nat
abbrev ChanId   := Nat
abbrev Var      := Nat

/-! ## Types, `Send`, and `Shareable` (§5) -/

inductive TTy where
  | int
  | float
  | bool
  | str
  | plainClass
  | sendClass
  | shared (t : TTy)
  | mutex  (t : TTy)
  | atomic
  | list   (t : TTy)
  | chan   (t : TTy)
  | bor    (t : TTy)
  | mutBor (t : TTy)
  | pair   (t1 t2 : TTy)
  deriving DecidableEq, Repr

mutual
  /-- Types safe to transfer or move across thread boundaries (`12 §5`). -/
  inductive Send : TTy → Prop where
    | int    : Send .int
    | float  : Send .float
    | bool   : Send .bool
    | str    : Send .str
    | sendC  : Send .sendClass
    | atomic : Send .atomic
    | shared {t : TTy} : Shareable t → Send (.shared t)
    | mutex  {t : TTy} : Send t → Send (.mutex t)
    | chan   {t : TTy} : Send t → Send (.chan t)
    | pair   {t1 t2 : TTy} : Send t1 → Send t2 → Send (.pair t1 t2)

  /-- Types safe to share immutably or via interior synchronization (`12 §5`). -/
  inductive Shareable : TTy → Prop where
    | int    : Shareable .int
    | float  : Shareable .float
    | bool   : Shareable .bool
    | str    : Shareable .str
    | atomic : Shareable .atomic
    | shared {t : TTy} : Shareable t → Shareable (.shared t)
    | mutex  {t : TTy} : Send t → Shareable (.mutex t)
    | chan   {t : TTy} : Send t → Shareable (.chan t)
    | pair   {t1 t2 : TTy} : Shareable t1 → Shareable t2 → Shareable (.pair t1 t2)
end

/-! ### Decidable checkers for `Send` and `Shareable` -/

mutual
  def isSend : TTy → Bool
    | .int | .float | .bool | .str | .sendClass | .atomic => true
    | .shared t => isShareable t
    | .mutex t  => isSend t
    | .chan t   => isSend t
    | .pair t1 t2 => isSend t1 && isSend t2
    | .plainClass | .list _ | .bor _ | .mutBor _ => false

  def isShareable : TTy → Bool
    | .int | .float | .bool | .str | .atomic => true
    | .shared t => isShareable t
    | .mutex t  => isSend t
    | .chan t   => isSend t
    | .pair t1 t2 => isShareable t1 && isShareable t2
    | .plainClass | .sendClass | .list _ | .bor _ | .mutBor _ => false
end

mutual
  theorem isSend_sound : ∀ {t : TTy}, isSend t = true → Send t
    | .int, _ => .int
    | .float, _ => .float
    | .bool, _ => .bool
    | .str, _ => .str
    | .sendClass, _ => .sendC
    | .atomic, _ => .atomic
    | .shared _, h => .shared (isShareable_sound h)
    | .mutex _, h => .mutex (isSend_sound h)
    | .chan _, h => .chan (isSend_sound h)
    | .pair _ _, h => by
      simp only [isSend, Bool.and_eq_true] at h
      exact .pair (isSend_sound h.1) (isSend_sound h.2)
    | .plainClass, h => by cases h
    | .list _, h => by cases h
    | .bor _, h => by cases h
    | .mutBor _, h => by cases h

  theorem isShareable_sound : ∀ {t : TTy}, isShareable t = true → Shareable t
    | .int, _ => .int
    | .float, _ => .float
    | .bool, _ => .bool
    | .str, _ => .str
    | .atomic, _ => .atomic
    | .shared _, h => .shared (isShareable_sound h)
    | .mutex _, h => .mutex (isSend_sound h)
    | .chan _, h => .chan (isSend_sound h)
    | .pair _ _, h => by
      simp only [isShareable, Bool.and_eq_true] at h
      exact .pair (isShareable_sound h.1) (isShareable_sound h.2)
    | .plainClass, h => by cases h
    | .sendClass, h => by cases h
    | .list _, h => by cases h
    | .bor _, h => by cases h
    | .mutBor _, h => by cases h
end

mutual
  theorem isSend_complete : ∀ {t : TTy}, Send t → isSend t = true
    | _, .int => rfl
    | _, .float => rfl
    | _, .bool => rfl
    | _, .str => rfl
    | _, .sendC => rfl
    | _, .atomic => rfl
    | _, .shared h => by simp only [isSend]; exact isShareable_complete h
    | _, .mutex h => by simp only [isSend]; exact isSend_complete h
    | _, .chan h => by simp only [isSend]; exact isSend_complete h
    | _, .pair h1 h2 => by
      simp only [isSend, Bool.and_eq_true]
      exact ⟨isSend_complete h1, isSend_complete h2⟩

  theorem isShareable_complete : ∀ {t : TTy}, Shareable t → isShareable t = true
    | _, .int => rfl
    | _, .float => rfl
    | _, .bool => rfl
    | _, .str => rfl
    | _, .atomic => rfl
    | _, .shared h => by simp only [isShareable]; exact isShareable_complete h
    | _, .mutex h => by simp only [isShareable]; exact isSend_complete h
    | _, .chan h => by simp only [isShareable]; exact isSend_complete h
    | _, .pair h1 h2 => by
      simp only [isShareable, Bool.and_eq_true]
      exact ⟨isShareable_complete h1, isShareable_complete h2⟩
end

theorem isSend_iff_Send (t : TTy) : isSend t = true ↔ Send t :=
  ⟨isSend_sound, isSend_complete⟩

theorem isShareable_iff_Shareable (t : TTy) : isShareable t = true ↔ Shareable t :=
  ⟨isShareable_sound, isShareable_complete⟩

/-! ### Key negative properties of `Send` and `Shareable` -/

theorem send_not_plain : ¬ Send .plainClass := fun h => by cases h
theorem send_not_borrow (t : TTy) : ¬ Send (.bor t) := fun h => by cases h
theorem send_not_mutBorrow (t : TTy) : ¬ Send (.mutBor t) := fun h => by cases h
theorem send_not_list (t : TTy) : ¬ Send (.list t) := fun h => by cases h

theorem shareable_not_list (t : TTy) : ¬ Shareable (.list t) := fun h => by cases h
theorem shareable_not_plain : ¬ Shareable .plainClass := fun h => by cases h
theorem shareable_not_borrow (t : TTy) : ¬ Shareable (.bor t) := fun h => by cases h
theorem shareable_not_mutBorrow (t : TTy) : ¬ Shareable (.mutBor t) := fun h => by cases h
theorem shareable_not_sendClass : ¬ Shareable .sendClass := fun h => by cases h

/-! ## Multi-threaded state, locks, and channels -/

/-- Synchronization / sharing discipline of a heap location. -/
inductive LocKind where
  | owned                  -- non-atomic cell owned by a single thread (or in transit)
  | atomicCell             -- atomic location; concurrent reads/writes are race-free
  | mutexBody (m : MutexId)-- payload accessible only while holding mutex `m`
  | sharedImm              -- immutable shared payload; read-only after creation
  deriving DecidableEq, Repr

inductive Access where
  | read
  | write
  deriving DecidableEq, Repr

/-- Map update helper for thread-indexed and variable-indexed maps. -/
def upd {α β : Type} [DecidableEq α] (f : α → β) (k : α) (v : β) : α → β :=
  fun x => if x = k then v else f x

@[simp] theorem upd_same {α β : Type} [DecidableEq α] (f : α → β) (k : α) (v : β) :
    upd f k v k = v := by simp [upd]

theorem upd_other {α β : Type} [DecidableEq α] (f : α → β) {k x : α} (v : β) (h : x ≠ k) :
    upd f k v x = f x := by simp [upd, h]

/-- Thread-local variable environment. -/
abbrev TEnv := ThreadId → Var → Option (LocId × TTy)

def envSet (E : TEnv) (t : ThreadId) (x : Var) (v : Option (LocId × TTy)) : TEnv :=
  upd E t (upd (E t) x v)

@[simp] theorem envSet_same (E : TEnv) (t : ThreadId) (x : Var) (v : Option (LocId × TTy)) :
    envSet E t x v t x = v := by simp [envSet, upd]

theorem envSet_same_var (E : TEnv) (t : ThreadId) {x y : Var} (v : Option (LocId × TTy))
    (h : y ≠ x) : envSet E t x v t y = E t y := by simp [envSet, upd, h]

theorem envSet_other_thread (E : TEnv) {t1 t2 : ThreadId} (x : Var) (v : Option (LocId × TTy))
    (y : Var) (h : t2 ≠ t1) : envSet E t1 x v t2 y = E t2 y := by simp [envSet, upd, h]

theorem envSet_apply_cases (E : TEnv) (t : ThreadId) (x : Var) (v : Option (LocId × TTy))
    (t' : ThreadId) (y : Var) (r : Option (LocId × TTy))
    (h : envSet E t x v t' y = r) :
    (t' = t ∧ y = x ∧ v = r) ∨ (E t' y = r) := by
  by_cases ht : t' = t
  · by_cases hy : y = x
    · subst ht; subst hy; simp [envSet, upd] at h; exact Or.inl ⟨rfl, rfl, h⟩
    · subst ht; rw [envSet_same_var _ _ _ hy] at h; exact Or.inr h
  · rw [envSet_other_thread _ _ _ _ ht] at h; exact Or.inr h

/-- Multi-threaded machine state. -/
structure TSt where
  env    : TEnv
  locks  : MutexId → Option ThreadId
  chans  : ChanId → List (LocId × TTy)
  kind   : LocId → LocKind
  nextId : LocId

def TSt.init : TSt :=
  { env    := fun _ _ => none
    locks  := fun _ => none
    chans  := fun _ => []
    kind   := fun _ => .owned
    nextId := 0 }

/-- A location is currently present in a channel buffer. -/
def InChan (chans : ChanId → List (LocId × TTy)) (c : ChanId) (l : LocId) : Prop :=
  ∃ τ, (l, τ) ∈ chans c

/-- Thread `t` can legally perform access `acc` on location `l`. -/
def CanAccess (s : TSt) (t : ThreadId) (l : LocId) (acc : Access) : Prop :=
  (∃ x τ, s.env t x = some (l, τ)) ∧
  (acc = .write → s.kind l ≠ .sharedImm)

/-- Data race predicate: two distinct threads can access the same non-atomic
    location and at least one access is a write. -/
def DataRace (s : TSt) : Prop :=
  ∃ t1 t2 l a1 a2,
    t1 ≠ t2 ∧
    s.kind l ≠ .atomicCell ∧
    (a1 = .write ∨ a2 = .write) ∧
    CanAccess s t1 l a1 ∧
    CanAccess s t2 l a2

/-- Safety invariant for multi-threaded ownership, mutexes, and channels. -/
structure TGood (s : TSt) : Prop where
  /-- All live locations have id below `nextId`. -/
  env_lt : ∀ t x l τ, s.env t x = some (l, τ) → l < s.nextId
  /-- All buffered channel locations have id below `nextId`. -/
  chan_lt : ∀ c l τ, (l, τ) ∈ s.chans c → l < s.nextId
  /-- **Single-owner rule for non-atomic `owned` cells:** any two live
      references to an `owned` cell belong to the same thread. -/
  owned_single_thread : ∀ t1 x1 t2 x2 l τ1 τ2,
    s.env t1 x1 = some (l, τ1) → s.env t2 x2 = some (l, τ2) →
    s.kind l = .owned → t1 = t2
  /-- **Mutex discipline:** a thread holds a reference to `mutexBody m`
      only while it exclusively holds lock `m`. -/
  mutex_guarded : ∀ t x l τ m,
    s.env t x = some (l, τ) → s.kind l = .mutexBody m → s.locks m = some t
  /-- **Channel type discipline:** every value in transit on a channel is `Send`. -/
  chan_send : ∀ c l τ, (l, τ) ∈ s.chans c → Send τ
  /-- **Channel lock discipline:** no locked mutex body is in a channel buffer. -/
  chan_not_mutex : ∀ c l τ m, (l, τ) ∈ s.chans c → s.kind l ≠ .mutexBody m
  /-- **Channel/env disjointness:** an `owned` cell in a channel buffer is
      not simultaneously live in any thread's local environment. -/
  chan_env_disj : ∀ c t x l τ1 τ2,
    (l, τ1) ∈ s.chans c → s.env t x = some (l, τ2) → s.kind l ≠ .owned
  /-- **Channel uniqueness:** an `owned` cell appears in at most one channel
      slot (never duplicated across two channels or twice in one channel). -/
  chan_owned_nodup : ∀ c1 c2 l,
    s.kind l = .owned → InChan s.chans c1 l → InChan s.chans c2 l → c1 = c2
  /-- **Channel head uniqueness:** no `owned` cell appears twice within one
      channel queue. -/
  chan_queue_unique : ∀ c,
    (s.chans c).Pairwise fun p1 p2 => p1.1 = p2.1 → s.kind p1.1 ≠ .owned

theorem TGood.init : TGood TSt.init := by
  refine {
    env_lt := fun _ _ _ _ h => by cases h
    chan_lt := fun _ _ _ h => by cases h
    owned_single_thread := fun _ _ _ _ _ _ _ h => by cases h
    mutex_guarded := fun _ _ _ _ _ h => by cases h
    chan_send := fun _ _ _ h => by cases h
    chan_not_mutex := fun _ _ _ _ h => by cases h
    chan_env_disj := fun _ _ _ _ _ _ h => by cases h
    chan_owned_nodup := fun _ _ _ _ ⟨_, h⟩ => by cases h
    chan_queue_unique := fun _ => List.Pairwise.nil
  }

/-! ## Core Theorems (THM-4) -/

/-- **Mutex mutual exclusion:** a lock maps to at most one owning thread, so no
    two distinct threads can hold the same mutex simultaneously. -/
theorem mutex_mutual_exclusion (s : TSt) (m : MutexId) (t1 t2 : ThreadId)
    (h1 : s.locks m = some t1) (h2 : s.locks m = some t2) : t1 = t2 := by
  rw [h1] at h2; cases h2; rfl

/-- **THM-4 (No Data Race):** any state satisfying `TGood` is free of data races.
    For every pair of distinct threads accessing a non-atomic location `l`,
    neither access can be a write:
    - `owned` cells cannot be referenced from two distinct threads;
    - `mutexBody m` cells can only be referenced while holding lock `m`,
      which belongs to at most one thread;
    - `sharedImm` cells cannot be written. -/
theorem no_data_race {s : TSt} (hg : TGood s) : ¬ DataRace s := by
  rintro ⟨t1, t2, l, a1, a2, hne, hna, hw, ⟨⟨x1, τ1, h1⟩, hw1⟩, ⟨⟨x2, τ2, h2⟩, hw2⟩⟩
  cases hk : s.kind l with
  | owned =>
    exact hne (hg.owned_single_thread t1 x1 t2 x2 l τ1 τ2 h1 h2 hk)
  | atomicCell =>
    exact hna hk
  | mutexBody m =>
    have l1 := hg.mutex_guarded t1 x1 l τ1 m h1 hk
    have l2 := hg.mutex_guarded t2 x2 l τ2 m h2 hk
    exact hne (mutex_mutual_exclusion s m t1 t2 l1 l2)
  | sharedImm =>
    rcases hw with rfl | rfl
    · exact hw1 rfl hk
    · exact hw2 rfl hk

/-! ## Multi-threaded transitions -/

/-- Checked transition relation between multi-threaded states. -/
inductive TStep : TSt → TSt → Prop where
  /-- Allocate a fresh `owned`, `atomicCell`, or `sharedImm` location in thread `t`. -/
  | alloc (s : TSt) (t : ThreadId) (x : Var) (τ : TTy) (k : LocKind)
      (hnotm : ∀ m, k ≠ .mutexBody m) :
      TStep s { s with
        env    := envSet s.env t x (some (s.nextId, τ))
        kind   := upd s.kind s.nextId k
        nextId := s.nextId + 1 }

  /-- Move-spawn (`12 §5`, `[T-1, T-6, T-7]`): parent transfers a `Send` value
      out of `x` into a fresh local `y` in child thread `child`. -/
  | spawnMove (s : TSt) (parent child : ThreadId) (x y : Var) (l : LocId) (τ : TTy)
      (hsend : Send τ)
      (hown  : s.env parent x = some (l, τ))
      (hkind : s.kind l = .owned)
      (honly : ∀ z τz, z ≠ x → s.env parent z = some (l, τz) → False)
      (hfresh : s.env child y = none) :
      TStep s { s with
        env := envSet (envSet s.env parent x none) child y (some (l, τ)) }

  /-- Share-spawn (`12 §5`): share an `atomicCell` or `sharedImm` location
      whose type is `Shareable` with another thread. -/
  | spawnShare (s : TSt) (parent child : ThreadId) (x y : Var) (l : LocId) (τ : TTy)
      (hsh   : Shareable τ)
      (hpar  : s.env parent x = some (l, τ))
      (hkind : s.kind l = .sharedImm ∨ s.kind l = .atomicCell) :
      TStep s { s with
        env := envSet s.env child y (some (l, τ)) }

  /-- Acquire a free mutex `m` and bind its guarded body `l` to `x` in thread `t`. -/
  | lockMutex (s : TSt) (t : ThreadId) (m : MutexId) (x : Var) (l : LocId) (τ : TTy)
      (hfree : s.locks m = none)
      (hkind : s.kind l = .mutexBody m)
      (hlt   : l < s.nextId) :
      TStep s { s with
        env   := envSet s.env t x (some (l, τ))
        locks := upd s.locks m (some t) }

  /-- Release mutex `m` held by `t`, clearing all bindings to `mutexBody m` in `t`. -/
  | unlockMutex (s : TSt) (t : ThreadId) (m : MutexId)
      (hheld : s.locks m = some t)
      (hnone : ∀ x l τ, s.env t x = some (l, τ) → s.kind l ≠ .mutexBody m) :
      TStep s { s with
        locks := upd s.locks m none }

  /-- Send a `Send` value over channel `c`, transferring ownership out of `sender`. -/
  | chanSend (s : TSt) (sender : ThreadId) (c : ChanId) (x : Var) (l : LocId) (τ : TTy)
      (hsend : Send τ)
      (hheld : s.env sender x = some (l, τ))
      (hkind : s.kind l = .owned)
      (honly : ∀ z τz, z ≠ x → s.env sender z = some (l, τz) → False) :
      TStep s { s with
        env   := envSet s.env sender x none
        chans := upd s.chans c (s.chans c ++ [(l, τ)]) }

  /-- Receive a value from the head of channel `c` into thread `receiver` at `y`. -/
  | chanRecv (s : TSt) (receiver : ThreadId) (c : ChanId) (y : Var)
      (l : LocId) (τ : TTy) (rest : List (LocId × TTy))
      (hq : s.chans c = (l, τ) :: rest) :
      TStep s { s with
        env   := envSet s.env receiver y (some (l, τ))
        chans := upd s.chans c rest }

  /-- Drop a local variable binding. -/
  | dropLocal (s : TSt) (t : ThreadId) (x : Var) :
      TStep s { s with
        env := envSet s.env t x none }

/-! ## Preservation proofs -/

theorem spawnMove_preserves_good {s : TSt} {parent child : ThreadId} {x y : Var}
    {l : LocId} {τ : TTy} (hg : TGood s)
    (_hsend : Send τ)
    (hown : s.env parent x = some (l, τ))
    (hkind : s.kind l = .owned)
    (honly : ∀ z τz, z ≠ x → s.env parent z = some (l, τz) → False)
    (_hfresh : s.env child y = none) :
    TGood { s with env := envSet (envSet s.env parent x none) child y (some (l, τ)) } := by
  let env1 := envSet s.env parent x none
  let env2 := envSet env1 child y (some (l, τ))
  have hmem : ∀ t z l' τ', env2 t z = some (l', τ') →
      (t = child ∧ z = y ∧ l' = l ∧ τ' = τ) ∨ (s.env t z = some (l', τ') ∧ ¬(t = parent ∧ z = x)) := by
    intro t z l' τ' h
    rcases envSet_apply_cases env1 child y (some (l, τ)) t z (some (l', τ')) h with ⟨ht, hz, h1⟩ | h1
    · cases h1; exact Or.inl ⟨ht, hz, rfl, rfl⟩
    · rcases envSet_apply_cases s.env parent x none t z (some (l', τ')) h1 with ⟨_, _, h2⟩ | h2
      · cases h2
      · refine Or.inr ⟨h2, ?_⟩
        rintro ⟨ht, hz⟩
        rw [ht, hz] at h1
        change envSet s.env parent x none parent x = some (l', τ') at h1
        rw [envSet_same] at h1; cases h1
  refine {
    env_lt := fun t z l' τ' h => by
      rcases hmem t z l' τ' h with ⟨_, _, hl, _⟩ | ⟨h', _⟩
      · exact hl ▸ hg.env_lt parent x l τ hown
      · exact hg.env_lt t z l' τ' h'
    chan_lt := hg.chan_lt
    owned_single_thread := fun t1 x1 t2 x2 l' τ1 τ2 h1 h2 hk => by
      rcases hmem t1 x1 l' τ1 h1 with ⟨ht1, _, hl1, _⟩ | ⟨h1', hne1⟩
      · rcases hmem t2 x2 l' τ2 h2 with ⟨ht2, _, _, _⟩ | ⟨h2', hne2⟩
        · exact ht1.trans ht2.symm
        · have hp : t2 = parent := hg.owned_single_thread t2 x2 parent x l τ2 τ (hl1 ▸ h2') hown hkind
          have hx : x2 ≠ x := fun e => hne2 ⟨hp, e⟩
          exact (honly x2 τ2 hx (hp ▸ hl1 ▸ h2')).elim
      · rcases hmem t2 x2 l' τ2 h2 with ⟨ht2, _, hl2, _⟩ | ⟨h2', _⟩
        · have hp : t1 = parent := hg.owned_single_thread t1 x1 parent x l τ1 τ (hl2 ▸ h1') hown hkind
          have hx : x1 ≠ x := fun e => hne1 ⟨hp, e⟩
          exact (honly x1 τ1 hx (hp ▸ hl2 ▸ h1')).elim
        · exact hg.owned_single_thread t1 x1 t2 x2 l' τ1 τ2 h1' h2' hk
    mutex_guarded := fun t z l' τ' m h hk => by
      rcases hmem t z l' τ' h with ⟨_, _, rfl, _⟩ | ⟨h', _⟩
      · rw [hkind] at hk; cases hk
      · exact hg.mutex_guarded t z l' τ' m h' hk
    chan_send := hg.chan_send
    chan_not_mutex := hg.chan_not_mutex
    chan_env_disj := fun c t z l' τ1 τ2 hc he => by
      rcases hmem t z l' τ2 he with ⟨_, _, hl, _⟩ | ⟨he', _⟩
      · rw [hl] at hc ⊢; exact hg.chan_env_disj c parent x l τ1 τ hc hown
      · exact hg.chan_env_disj c t z l' τ1 τ2 hc he'
    chan_owned_nodup := hg.chan_owned_nodup
    chan_queue_unique := hg.chan_queue_unique
  }

/-- **Channel disjointness & safety preservation:** moving an `owned` cell onto a
    channel preserves `TGood`, ensuring no thread retains access while in transit
    and no other channel can carry the same `owned` cell. -/
theorem chanSend_preserves_good {s : TSt} {sender : ThreadId} {c : ChanId} {x : Var}
    {l : LocId} {τ : TTy} (hg : TGood s)
    (hsend : Send τ)
    (hheld : s.env sender x = some (l, τ))
    (hkind : s.kind l = .owned)
    (honly : ∀ z τz, z ≠ x → s.env sender z = some (l, τz) → False) :
    TGood { s with
      env   := envSet s.env sender x none
      chans := upd s.chans c (s.chans c ++ [(l, τ)]) } := by
  have hnot_in : ∀ c' τ', (l, τ') ∉ s.chans c' := fun c' τ' hm =>
    hg.chan_env_disj c' sender x l τ' τ hm hheld hkind
  have hmem_env : ∀ t z l' τ', envSet s.env sender x none t z = some (l', τ') →
      s.env t z = some (l', τ') ∧ ¬(t = sender ∧ z = x) := by
    intro t z l' τ' h
    rcases envSet_apply_cases s.env sender x none t z (some (l', τ')) h with ⟨rfl, rfl, h1⟩ | h1
    · cases h1
    · refine ⟨h1, ?_⟩
      rintro ⟨ht, hz⟩; rw [ht, hz, envSet_same] at h; cases h
  have hmem_ch : ∀ c' l' τ', (l', τ') ∈ upd s.chans c (s.chans c ++ [(l, τ)]) c' →
      (c' = c ∧ l' = l ∧ τ' = τ) ∨ (l', τ') ∈ s.chans c' := by
    intro c' l' τ' h
    by_cases ec : c' = c
    · subst ec; rw [upd_same] at h
      rcases List.mem_append.mp h with h1 | h1
      · exact Or.inr h1
      · simp at h1; exact Or.inl ⟨rfl, h1.1, h1.2⟩
    · rw [upd_other _ _ ec] at h; exact Or.inr h
  refine {
    env_lt := fun t z l' τ' h => hg.env_lt t z l' τ' (hmem_env t z l' τ' h).1
    chan_lt := fun c' l' τ' h => by
      rcases hmem_ch c' l' τ' h with ⟨_, hl, _⟩ | h1
      · exact hl ▸ hg.env_lt sender x l τ hheld
      · exact hg.chan_lt c' l' τ' h1
    owned_single_thread := fun t1 x1 t2 x2 l' τ1 τ2 h1 h2 hk =>
      hg.owned_single_thread t1 x1 t2 x2 l' τ1 τ2 (hmem_env _ _ _ _ h1).1 (hmem_env _ _ _ _ h2).1 hk
    mutex_guarded := fun t z l' τ' m h hk =>
      hg.mutex_guarded t z l' τ' m (hmem_env _ _ _ _ h).1 hk
    chan_send := fun c' l' τ' h => by
      rcases hmem_ch c' l' τ' h with ⟨_, _, rfl⟩ | h1
      · exact hsend
      · exact hg.chan_send c' l' τ' h1
    chan_not_mutex := fun c' l' τ' m h => by
      rcases hmem_ch c' l' τ' h with ⟨_, rfl, _⟩ | h1
      · rw [hkind]; intro hh; cases hh
      · exact hg.chan_not_mutex c' l' τ' m h1
    chan_env_disj := fun c' t z l' τ1 τ2 hc he hk => by
      obtain ⟨he', hne⟩ := hmem_env t z l' τ2 he
      rcases hmem_ch c' l' τ1 hc with ⟨_, hl, _⟩ | h1
      · have hp : t = sender := hg.owned_single_thread t z sender x l τ2 τ (hl ▸ he') hheld hkind
        exact honly z τ2 (fun e => hne ⟨hp, e⟩) (hp ▸ hl ▸ he')
      · exact hg.chan_env_disj c' t z l' τ1 τ2 h1 he' hk
    chan_owned_nodup := fun c1 c2 l' hk ⟨τ1, h1⟩ ⟨τ2, h2⟩ => by
      rcases hmem_ch c1 l' τ1 h1 with ⟨hc1, hl1, _⟩ | h1'
      · rcases hmem_ch c2 l' τ2 h2 with ⟨hc2, _, _⟩ | h2'
        · exact hc1.trans hc2.symm
        · exact (hnot_in c2 τ2 (hl1 ▸ h2')).elim
      · rcases hmem_ch c2 l' τ2 h2 with ⟨_, hl2, _⟩ | h2'
        · exact (hnot_in c1 τ1 (hl2 ▸ h1')).elim
        · exact hg.chan_owned_nodup c1 c2 l' hk ⟨τ1, h1'⟩ ⟨τ2, h2'⟩
    chan_queue_unique := fun c' => by
      dsimp only
      by_cases ec : c' = c
      · rw [ec, upd_same]
        rw [List.pairwise_append]
        refine ⟨hg.chan_queue_unique c, List.pairwise_singleton _ _, ?_⟩
        intro p1 hp1 p2 hp2 heq
        simp only [List.mem_singleton] at hp2; rw [hp2] at heq
        intro hk
        exact hnot_in c p1.2 (by cases p1; simp only at heq; subst heq; exact hp1)
      · rw [upd_other _ _ ec]; exact hg.chan_queue_unique c'
  }

/-- **Channel receive preserves `TGood`:** popping the head of a channel hands
    exclusive ownership to the receiving thread. -/
theorem chanRecv_preserves_good {s : TSt} {receiver : ThreadId} {c : ChanId} {y : Var}
    {l : LocId} {τ : TTy} {rest : List (LocId × TTy)} (hg : TGood s)
    (hq : s.chans c = (l, τ) :: rest) :
    TGood { s with
      env   := envSet s.env receiver y (some (l, τ))
      chans := upd s.chans c rest } := by
  have hhead_mem : (l, τ) ∈ s.chans c := by rw [hq]; exact List.mem_cons_self _ _
  have hpw := hg.chan_queue_unique c
  rw [hq, List.pairwise_cons] at hpw
  have hmem_ch : ∀ c' l' τ', (l', τ') ∈ upd s.chans c rest c' → (l', τ') ∈ s.chans c' := by
    intro c' l' τ' h
    by_cases ec : c' = c
    · subst ec; rw [upd_same] at h; rw [hq]; exact List.mem_cons_of_mem _ h
    · rw [upd_other _ _ ec] at h; exact h
  refine {
    env_lt := fun t z l' τ' h => by
      rcases envSet_apply_cases s.env receiver y (some (l, τ)) t z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
      · cases h1; exact hg.chan_lt c l τ hhead_mem
      · exact hg.env_lt t z l' τ' h1
    chan_lt := fun c' l' τ' h => hg.chan_lt c' l' τ' (hmem_ch c' l' τ' h)
    owned_single_thread := fun t1 x1 t2 x2 l' τ1 τ2 h1 h2 hk => by
      rcases envSet_apply_cases s.env receiver y (some (l, τ)) t1 x1 (some (l', τ1)) h1 with ⟨ht1, _, h1'⟩ | h1'
      · injection h1' with h1''; injection h1'' with hl1 _
        rcases envSet_apply_cases s.env receiver y (some (l, τ)) t2 x2 (some (l', τ2)) h2 with ⟨ht2, _, _⟩ | h2'
        · exact ht1.trans ht2.symm
        · exact (hg.chan_env_disj c t2 x2 l τ τ2 hhead_mem (hl1 ▸ h2') (hl1 ▸ hk)).elim
      · rcases envSet_apply_cases s.env receiver y (some (l, τ)) t2 x2 (some (l', τ2)) h2 with ⟨_, _, h2'⟩ | h2'
        · injection h2' with h2''; injection h2'' with hl2 _
          exact (hg.chan_env_disj c t1 x1 l τ τ1 hhead_mem (hl2 ▸ h1') (hl2 ▸ hk)).elim
        · exact hg.owned_single_thread t1 x1 t2 x2 l' τ1 τ2 h1' h2' hk
    mutex_guarded := fun t z l' τ' m h hk => by
      rcases envSet_apply_cases s.env receiver y (some (l, τ)) t z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
      · cases h1; exact (hg.chan_not_mutex c l τ m hhead_mem hk).elim
      · exact hg.mutex_guarded t z l' τ' m h1 hk
    chan_send := fun c' l' τ' h => hg.chan_send c' l' τ' (hmem_ch c' l' τ' h)
    chan_not_mutex := fun c' l' τ' m h => hg.chan_not_mutex c' l' τ' m (hmem_ch c' l' τ' h)
    chan_env_disj := fun c' t z l' τ1 τ2 hc he hk => by
      rcases envSet_apply_cases s.env receiver y (some (l, τ)) t z (some (l', τ2)) he with ⟨_, _, h1⟩ | h1
      · injection h1 with h1''; injection h1'' with hl1 _
        dsimp only at hc
        by_cases ec : c' = c
        · rw [ec, upd_same] at hc
          exact hpw.1 (l', τ1) hc hl1 (hl1 ▸ hk)
        · rw [upd_other _ _ ec] at hc
          have := hg.chan_owned_nodup c c' l (hl1 ▸ hk) ⟨τ, hhead_mem⟩ ⟨τ1, hl1 ▸ hc⟩
          exact ec this.symm
      · exact hg.chan_env_disj c' t z l' τ1 τ2 (hmem_ch c' l' τ1 hc) h1 hk
    chan_owned_nodup := fun c1 c2 l' hk ⟨τ1, h1⟩ ⟨τ2, h2⟩ =>
      hg.chan_owned_nodup c1 c2 l' hk ⟨τ1, hmem_ch c1 l' τ1 h1⟩ ⟨τ2, hmem_ch c2 l' τ2 h2⟩
    chan_queue_unique := fun c' => by
      dsimp only
      by_cases ec : c' = c
      · rw [ec, upd_same]; exact hpw.2
      · rw [upd_other _ _ ec]; exact hg.chan_queue_unique c'
  }

/-- **Step preservation:** every valid multi-threaded step preserves `TGood`. -/
theorem step_preserves_good {s s' : TSt} (hg : TGood s) (hs : TStep s s') : TGood s' := by
  cases hs with
  | alloc t x τ k hnotm =>
    have hfresh_env : ∀ t' z l' τ', s.env t' z = some (l', τ') → l' ≠ s.nextId :=
      fun t' z l' τ' h e => Nat.ne_of_lt (hg.env_lt t' z l' τ' h) e
    have hfresh_ch : ∀ c' l' τ', (l', τ') ∈ s.chans c' → l' ≠ s.nextId :=
      fun c' l' τ' h e => Nat.ne_of_lt (hg.chan_lt c' l' τ' h) e
    refine {
      env_lt := fun t' z l' τ' h => by
        rcases envSet_apply_cases s.env t x (some (s.nextId, τ)) t' z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
        · cases h1; exact Nat.lt_succ_self _
        · exact Nat.lt_succ_of_lt (hg.env_lt t' z l' τ' h1)
      chan_lt := fun c' l' τ' h => Nat.lt_succ_of_lt (hg.chan_lt c' l' τ' h)
      owned_single_thread := fun t1 x1 t2 x2 l' τ1 τ2 h1 h2 hk => by
        dsimp only at h1 h2 hk
        rcases envSet_apply_cases s.env t x (some (s.nextId, τ)) t1 x1 (some (l', τ1)) h1 with ⟨ht1, _, h1'⟩ | h1'
        · cases h1'
          rcases envSet_apply_cases s.env t x (some (s.nextId, τ)) t2 x2 (some (s.nextId, τ2)) h2 with ⟨ht2, _, _⟩ | h2'
          · exact ht1.trans ht2.symm
          · exact (hfresh_env t2 x2 s.nextId τ2 h2' rfl).elim
        · rcases envSet_apply_cases s.env t x (some (s.nextId, τ)) t2 x2 (some (l', τ2)) h2 with ⟨_, _, h2'⟩ | h2'
          · cases h2'
            exact (hfresh_env t1 x1 s.nextId τ1 h1' rfl).elim
          · have hne : l' ≠ s.nextId := hfresh_env t1 x1 l' τ1 h1'
            rw [upd_other _ _ hne] at hk
            exact hg.owned_single_thread t1 x1 t2 x2 l' τ1 τ2 h1' h2' hk
      mutex_guarded := fun t' z l' τ' m h hk => by
        dsimp only at h hk
        rcases envSet_apply_cases s.env t x (some (s.nextId, τ)) t' z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
        · cases h1; rw [upd_same] at hk; exact (hnotm m hk).elim
        · have hne : l' ≠ s.nextId := hfresh_env t' z l' τ' h1
          rw [upd_other _ _ hne] at hk
          exact hg.mutex_guarded t' z l' τ' m h1 hk
      chan_send := hg.chan_send
      chan_not_mutex := fun c' l' τ' m h => by
        dsimp only at h ⊢
        rw [upd_other _ _ (hfresh_ch c' l' τ' h)]
        exact hg.chan_not_mutex c' l' τ' m h
      chan_env_disj := fun c' t' z l' τ1 τ2 hc he => by
        dsimp only at hc he ⊢
        rcases envSet_apply_cases s.env t x (some (s.nextId, τ)) t' z (some (l', τ2)) he with ⟨_, _, h1⟩ | h1
        · cases h1; exact (hfresh_ch c' s.nextId τ1 hc rfl).elim
        · rw [upd_other _ _ (hfresh_env t' z l' τ2 h1)]
          exact hg.chan_env_disj c' t' z l' τ1 τ2 hc h1
      chan_owned_nodup := fun c1 c2 l' hk ⟨τ1, h1⟩ ⟨τ2, h2⟩ => by
        dsimp only at hk h1 h2
        rw [upd_other _ _ (hfresh_ch c1 l' τ1 h1)] at hk
        exact hg.chan_owned_nodup c1 c2 l' hk ⟨τ1, h1⟩ ⟨τ2, h2⟩
      chan_queue_unique := fun c' => by
        dsimp only
        refine (hg.chan_queue_unique c').imp_of_mem ?_
        intro p1 p2 hp1 _ hp heq hk
        have h1ne : p1.1 ≠ s.nextId := hfresh_ch c' p1.1 p1.2 hp1
        rw [upd_other _ _ h1ne] at hk
        exact hp heq hk
    }
  | spawnMove parent child x y l τ hsend hown hkind honly hfresh =>
    exact spawnMove_preserves_good hg hsend hown hkind honly hfresh
  | spawnShare parent child x y l τ _ hpar hkind =>
    refine {
      env_lt := fun t z l' τ' h => by
        rcases envSet_apply_cases s.env child y (some (l, τ)) t z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
        · cases h1; exact hg.env_lt parent x l τ hpar
        · exact hg.env_lt t z l' τ' h1
      chan_lt := hg.chan_lt
      owned_single_thread := fun t1 x1 t2 x2 l' τ1 τ2 h1 h2 hk => by
        rcases envSet_apply_cases s.env child y (some (l, τ)) t1 x1 (some (l', τ1)) h1 with ⟨_, _, h1'⟩ | h1'
        · cases h1'; rcases hkind with h | h <;> rw [h] at hk <;> cases hk
        · rcases envSet_apply_cases s.env child y (some (l, τ)) t2 x2 (some (l', τ2)) h2 with ⟨_, _, h2'⟩ | h2'
          · cases h2'; rcases hkind with h | h <;> rw [h] at hk <;> cases hk
          · exact hg.owned_single_thread t1 x1 t2 x2 l' τ1 τ2 h1' h2' hk
      mutex_guarded := fun t z l' τ' m h hk => by
        rcases envSet_apply_cases s.env child y (some (l, τ)) t z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
        · cases h1; rcases hkind with h' | h' <;> rw [h'] at hk <;> cases hk
        · exact hg.mutex_guarded t z l' τ' m h1 hk
      chan_send := hg.chan_send
      chan_not_mutex := hg.chan_not_mutex
      chan_env_disj := fun c t z l' τ1 τ2 hc he => by
        rcases envSet_apply_cases s.env child y (some (l, τ)) t z (some (l', τ2)) he with ⟨_, _, h1⟩ | h1
        · cases h1; rcases hkind with h' | h' <;> simp [h']
        · exact hg.chan_env_disj c t z l' τ1 τ2 hc h1
      chan_owned_nodup := hg.chan_owned_nodup
      chan_queue_unique := hg.chan_queue_unique
    }
  | lockMutex t m x l τ hfree hkind hlt =>
    refine {
      env_lt := fun t' z l' τ' h => by
        rcases envSet_apply_cases s.env t x (some (l, τ)) t' z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
        · cases h1; exact hlt
        · exact hg.env_lt t' z l' τ' h1
      chan_lt := hg.chan_lt
      owned_single_thread := fun t1 x1 t2 x2 l' τ1 τ2 h1 h2 hk => by
        rcases envSet_apply_cases s.env t x (some (l, τ)) t1 x1 (some (l', τ1)) h1 with ⟨_, _, h1'⟩ | h1'
        · cases h1'; rw [hkind] at hk; cases hk
        · rcases envSet_apply_cases s.env t x (some (l, τ)) t2 x2 (some (l', τ2)) h2 with ⟨_, _, h2'⟩ | h2'
          · cases h2'; rw [hkind] at hk; cases hk
          · exact hg.owned_single_thread t1 x1 t2 x2 l' τ1 τ2 h1' h2' hk
      mutex_guarded := fun t' z l' τ' m' h hk => by
        dsimp only at h hk ⊢
        rcases envSet_apply_cases s.env t x (some (l, τ)) t' z (some (l', τ')) h with ⟨ht, _, h1⟩ | h1
        · cases h1; rw [hkind] at hk; cases hk; rw [ht]; exact upd_same _ _ _
        · have hl' := hg.mutex_guarded t' z l' τ' m' h1 hk
          have hm : m' ≠ m := fun e => by rw [e, hfree] at hl'; cases hl'
          rw [upd_other _ _ hm]; exact hl'
      chan_send := hg.chan_send
      chan_not_mutex := hg.chan_not_mutex
      chan_env_disj := fun c t' z l' τ1 τ2 hc he => by
        rcases envSet_apply_cases s.env t x (some (l, τ)) t' z (some (l', τ2)) he with ⟨_, _, h1⟩ | h1
        · cases h1; rw [hkind]; intro hh; cases hh
        · exact hg.chan_env_disj c t' z l' τ1 τ2 hc h1
      chan_owned_nodup := hg.chan_owned_nodup
      chan_queue_unique := hg.chan_queue_unique
    }
  | unlockMutex t m hheld hnone =>
    refine {
      env_lt := hg.env_lt
      chan_lt := hg.chan_lt
      owned_single_thread := hg.owned_single_thread
      mutex_guarded := fun t' z l' τ' m' h hk => by
        dsimp only at h hk ⊢
        by_cases hm : m' = m
        · rw [hm] at hk
          have ht := hg.mutex_guarded t' z l' τ' m h hk
          rw [hheld] at ht; cases ht
          exact (hnone z l' τ' h hk).elim
        · rw [upd_other _ _ hm]; exact hg.mutex_guarded t' z l' τ' m' h hk
      chan_send := hg.chan_send
      chan_not_mutex := hg.chan_not_mutex
      chan_env_disj := hg.chan_env_disj
      chan_owned_nodup := hg.chan_owned_nodup
      chan_queue_unique := hg.chan_queue_unique
    }
  | chanSend sender c x l τ hsend hheld hkind honly =>
    exact chanSend_preserves_good hg hsend hheld hkind honly
  | chanRecv receiver c y l τ rest hq =>
    exact chanRecv_preserves_good hg hq
  | dropLocal t x =>
    refine {
      env_lt := fun t' z l' τ' h => by
        rcases envSet_apply_cases s.env t x none t' z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
        · cases h1
        · exact hg.env_lt t' z l' τ' h1
      chan_lt := hg.chan_lt
      owned_single_thread := fun t1 x1 t2 x2 l' τ1 τ2 h1 h2 hk => by
        rcases envSet_apply_cases s.env t x none t1 x1 (some (l', τ1)) h1 with ⟨_, _, h1'⟩ | h1'
        · cases h1'
        · rcases envSet_apply_cases s.env t x none t2 x2 (some (l', τ2)) h2 with ⟨_, _, h2'⟩ | h2'
          · cases h2'
          · exact hg.owned_single_thread t1 x1 t2 x2 l' τ1 τ2 h1' h2' hk
      mutex_guarded := fun t' z l' τ' m h hk => by
        rcases envSet_apply_cases s.env t x none t' z (some (l', τ')) h with ⟨_, _, h1⟩ | h1
        · cases h1
        · exact hg.mutex_guarded t' z l' τ' m h1 hk
      chan_send := hg.chan_send
      chan_not_mutex := hg.chan_not_mutex
      chan_env_disj := fun c t' z l' τ1 τ2 hc he => by
        rcases envSet_apply_cases s.env t x none t' z (some (l', τ2)) he with ⟨_, _, h1⟩ | h1
        · cases h1
        · exact hg.chan_env_disj c t' z l' τ1 τ2 hc h1
      chan_owned_nodup := hg.chan_owned_nodup
      chan_queue_unique := hg.chan_queue_unique
    }

/-- Reflexive-transitive closure of `TStep`. -/
inductive TSteps : TSt → TSt → Prop where
  | refl (s : TSt) : TSteps s s
  | tail {s1 s2 s3 : TSt} : TSteps s1 s2 → TStep s2 s3 → TSteps s1 s3

/-- **THM-4 over arbitrary execution traces:** every state reachable from
    `TSt.init` by safe multi-threaded steps is data-race-free. -/
theorem stepN_no_data_race {s : TSt} (h : TSteps TSt.init s) : ¬ DataRace s := by
  have good : ∀ {s' : TSt}, TSteps TSt.init s' → TGood s' := by
    intro s' h'
    induction h' with
    | refl => exact TGood.init
    | tail _ hs ih => exact step_preserves_good ih hs
  exact no_data_race (good h)

/-! ## Positive examples and negative rejections -/

-- Positive Send / Shareable proofs:
theorem ex_send_sendClass : Send .sendClass := .sendC
theorem ex_send_shared_atomic : Send (.shared .atomic) := .shared .atomic
theorem ex_send_mutex_sendClass : Send (.mutex .sendClass) := .mutex .sendC
theorem ex_send_chan_pair : Send (.chan (.pair .int .str)) := .chan (.pair .int .str)
theorem ex_shareable_mutex_list : Shareable (.mutex (.int)) := .mutex .int
theorem ex_shareable_shared_int : Shareable (.shared .int) := .shared .int

-- Decidable checks agree:
example : isSend (.mutex (.pair .sendClass (.shared .atomic))) = true := rfl
example : isShareable (.mutex .sendClass) = true := rfl
example : isSend (.plainClass) = false := rfl
example : isSend (.bor .int) = false := rfl
example : isSend (.mutBor .int) = false := rfl
example : isSend (.list .int) = false := rfl
example : isShareable (.list .int) = false := rfl
example : isSend (.shared (.list .int)) = false := rfl
example : isSend (.pair .int .plainClass) = false := rfl
example : isSend (.mutex .plainClass) = false := rfl
example : isSend (.chan (.bor .int)) = false := rfl

-- Negative rejections as theorems:
theorem ex_reject_shared_list : ¬ Send (.shared (.list .int)) := by
  intro h; cases h with | shared hs => exact shareable_not_list .int hs
theorem ex_reject_pair_plain : ¬ Send (.pair .int .plainClass) := by
  intro h; cases h with | pair _ h2 => exact send_not_plain h2
theorem ex_reject_mutex_plain : ¬ Send (.mutex .plainClass) := by
  intro h; cases h with | mutex hm => exact send_not_plain hm
theorem ex_reject_chan_borrow : ¬ Send (.chan (.bor .int)) := by
  intro h; cases h with | chan hc => exact send_not_borrow .int hc

/-- End-to-end trace example: allocate a `sendClass` on thread 0, spawn-move it to
    thread 1, send it over channel 0, receive it on thread 2 — every state along the
    way is proved data-race-free by `stepN_no_data_race`. -/
theorem ex_spawn_and_chan_race_free :
    let s1 : TSt := { TSt.init with env := envSet TSt.init.env 0 0 (some (0, .sendClass)), kind := upd TSt.init.kind 0 .owned, nextId := 1 }
    let s2 : TSt := { s1 with env := envSet (envSet s1.env 0 0 none) 1 0 (some (0, .sendClass)) }
    let s3 : TSt := { s2 with env := envSet s2.env 1 0 none, chans := upd s2.chans 0 [(0, .sendClass)] }
    let s4 : TSt := { s3 with env := envSet s3.env 2 0 (some (0, .sendClass)), chans := upd s3.chans 0 [] }
    ¬ DataRace s4 := by
  intro s1 s2 s3 s4
  apply stepN_no_data_race
  have h1 : TStep TSt.init s1 := .alloc TSt.init 0 0 .sendClass .owned (fun m h => by cases h)
  have h2 : TStep s1 s2 := .spawnMove s1 0 1 0 0 0 .sendClass .sendC
    (by simp [s1]) (by simp [s1, upd])
    (fun z τz hz h => by simp [s1, envSet, upd, hz, TSt.init] at h)
    (by simp [s1, envSet, upd, TSt.init])
  have h3 : TStep s2 s3 := .chanSend s2 1 0 0 0 .sendClass .sendC
    (by simp [s2]) (by simp [s2, s1, upd])
    (fun z τz hz h => by simp [s2, s1, envSet, upd, hz, TSt.init] at h)
  have h4 : TStep s3 s4 := .chanRecv s3 2 0 0 0 .sendClass [] (by simp [s3])
  exact .tail (.tail (.tail (.tail (.refl TSt.init) h1) h2) h3) h4

end Tauraro.Threads
