# Advanced — Formal Core: Ownership & Safety Semantics

> Companion to the [Safety Specification](09_safety_spec.md). That page states *what*
> is guaranteed; this one gives a **small core calculus**, the **judgments** of the
> two modes, and the **theorems** behind INV-1..INV-3 and THM-ELISION with **proof
> sketches**.
>
> **Status: paper specification with proof sketches, plus a mechanized core.** A Lean 4
> development in [`proof/`](../../../proof/README.md) (core library only, checked in CI by
> the `lean-proof` job, no `sorry`/`admit`/axioms beyond Lean's standard three) proves,
> for a first-order fragment of §1-§4 -- heap cells with refcounts, one owning field, and owned list elements (`lnew`/`lpush`/`lget`/`lset`/`lpop` with multi-element drop glue),
> owned locals, shared borrows, explicit dup/drop/move/store/load, `if`, loops, function
> calls whose parameters borrow / copy (retain) / move, returned owned values, `return`
> from any depth with its cleanup chain, `break`/`continue` (flag-guarded release of the
> exited scope's locals, then the jump), `raise`/`?` as error returns that move the payload
> to the receiver, and drop flags for maybe-moved locals --
> THM-1/INV-1 (a well-typed program never touches a freed cell or frees twice), the
> refcount invariant across all stack frames, INV-2 for programs without field stores,
> INV-2′ (every survivor is reachable from a cycle of field references, so a heap with no
> field cycle leaks nothing), and THM-3/THM-ELISION (the borrowed program and its pure-ARC
> translation produce the same observable trace). Verified lowering of `try`/`except`/`finally` (including handler local
> cleanup, re-raise, and `with` resource scopes) is mechanized in
> `proof/Tauraro/TryFinally.lean` (inheriting INV-1, refcount invariance, and
> THM-ELISION); single-level exclusive `mut ref` borrows (`mborrow`/`mwrite`/`endmb`, Aliasing XOR Mutability `core_mut_exclusive`, and THM-ELISION) are folded directly into `Core.lean`, while multi-level reborrowing chains and explicit lexical region `Outlives` remain in `proof/Tauraro/MutRef.lean`; standalone multi-threaded
> `Send`/`Shareable`, `Mutex`, `Chan`, detached `spawn`, structured-concurrency scoped task groups (`scopeOpen`/`scopeSpawnBor`/`scopeSpawnMut`/`scopeJoin`), and THM-4 data-race freedom are
> mechanized in `proof/Tauraro/Threads.lean`; and decidable core + live Perceus OC-MIR
> translation validators (`§8 A1`) are mechanized in `proof/Tauraro/Validate.lean` and
> `proof/Tauraro/MirValidate.lean`. Closures with refcounted environment cells and `bor`/`cpy`/`mov` capture modes are mechanized in `proof/Tauraro/Closures.lean` (`clo_no_memory_error`, `clo_rc_invariant`, `clo_elision_sound`). What remains **unmechanized** in G-50: proving that the emitted C/LLVM text and runtime C helpers implement the validated model (compiler-to-binary gap; `MirValidate.lean` validates Perceus OC-MIR IR only; the C step has testing-level trace validation for the `tests/proof_validate/` programs, §8 A1); atomic refcounts (`Arc` / cross-thread `dup`/`drop`, since `Threads.lean` stays standalone for nondeterministic interleavings while `Core.lean` is deterministic single-threaded); unifying closures (`Closures.lean`) and multi-level region-indexed reborrowing (`MutRef.lean`) into one combined calculus; user-defined `__del__` destructors, `Weak` references, multi-field structs / enum & tuple payloads, allocator reuse, `unsafe`/`Pointer`/FFI, static `[S-2]` cycle-checker soundness, and liveness (termination / deadlock / OOM). The rest of this page remains a paper argument.
> The model is a *faithful abstraction* of the compiler, not the compiler: where the
> implementation is weaker, the divergence is listed in §8 and in
> [Known Soundness Gaps](10_known_soundness_gaps.md) (G-50). An executable model of
> §1-§4 lives in `tests/spec/core_model.py`; it randomly tests THM-1..THM-3 on the
> calculus (it is a test of the *paper*, not of `tauraroc`).

Source of truth in the compiler: move/borrow analysis `src/movecheck.tr`, MIR and
borrow checker `src/mir.tr`, types/regions/Send `src/sema.tr`, retain/release/drop
codegen `src/codegen/c.tr`, runtime `runtime/tauraro_rt.h` (`_TR_RC_INC`, `_tr_mt_active`,
`_tr_str_retain/_release`, collection `__rc`).

---

## 1. Syntax of the core

```
x, y        ::= variable names           a ∈ Addr   heap addresses
τ           ::= int | Obj | Rc[τ] (class/str/List/Dict) | ref τ | mut ref τ
              | Shared[τ] | Mutex[τ] | Chan[τ] | Ptr[τ]
v           ::= n | a | ()                values (a is an owning or borrowed handle)
p (place)   ::= x | p.f | *p              places (local, field, deref)
e           ::= v | p | new τ(e..) | e ⊕ e | f(e..)
              | &p | &mut p              borrows   (surface: ref / mut ref)
              | move p                   ownership transfer (a use that is a last-use transfer)
s           ::= let x = e | p := e | e | return e | break | continue | raise e
              | if e s s | while e s | { s.. }
              | spawn(e)                 detached thread     | scope{ spawn(e).. }   (task_group)
              | unsafe { s.. }
```

**Runtime state** (the abstract machine): `⟨H, R, S, T⟩`

* `H : Addr ⇀ (rc, kind, fields)` — heap; `rc ∈ ℕ` is the reference count.
  `kind` ∈ {instance, str, list, dict, set, box}.
* `R : Name ⇀ Cell` — the frame's locals; `Cell = (val, owned, flag)` where
  `owned ∈ {0,1}` (does this local hold a count?) and `flag ∈ {live, moved}` is the
  **drop flag** (a local whose ownership was transferred on only some paths is
  released conditionally; `src/movecheck.tr` `MvState` tracks *definitely* vs *maybe*
  moved, `src/codegen/c.tr` emits the guarded release).
* `S` — stack of frames. `T` — set of threads, each with its own `S`.

**Primitive ARC steps** (the entire memory-affecting vocabulary of safe code):

| step | effect | enabled when |
|---|---|---|
| `retain a` | `rc(a) += 1` (atomic iff `_tr_mt_active`) | `rc(a) ≥ 1` |
| `release a` | `rc(a) -= 1`; if `0`: run drop glue (release each owned field, `__del__`), free | `rc(a) ≥ 1` |
| `read/write a` | access the object | `a ∈ dom H` (`rc(a) ≥ 1`) |

A **memory error** is a step whose "enabled when" fails: `retain`/`release` on a
freed address (*double free*), a `read`/`write` of a freed address (*use after free*).
A **leak** is an `a ∈ dom H` unreachable from any live frame when the program ends
(and not part of a reference cycle, see INV-2′).

## 2. Evaluation of binding forms (the ARC discipline)

Writing `⇓` for the effect on `⟨H,R⟩`, the code generator's rules are:

| form | default mode (ARC floor) | `--strict` |
|---|---|---|
| `let y = new τ` | `rc := 1`; `y` owned | same |
| `let y = x` (x: Rc) | `retain a`; `y` owned (both own) | **move** if `τ` non-Copy: `x.flag := moved`, no count change |
| `let y = &x` | retain (ARC) unless *proved* elidable, then `owned = 0` | same; unprovable ⇒ error (`[B-*]`/`[L-*]`) |
| `p.f := x` / `c.push(x)` | `retain a`; container owns a count; old field value released | same |
| `p := e` (local) | release old value, then bind | same |
| scope exit / `return` / `break` / `raise` / `?` | for each local in reverse order with `owned ∧ flag = live`: `release` | same |
| last-use transfer to a callee/field/thread | *transfer*: caller drops its release (no retain emitted) | same, and checked |

The *escape rule* (INV-3) is the row "retain **or** transfer, never both, never
neither": every position that stores/captures/returns/spawns a handle is classified
by the exhaustive walkers in `src/codegen/c.tr` (`[E-1]`).

**Elision.** A borrow `let b = &x` is *elidable* iff (E1) `x` is live and not
reassigned/moved/mutated between the borrow and the last use of `b`, and (E2) `b`
does not escape its frame (return, field store, spawn) — or escapes only into a
declared region that outlives it (`from`/`outlives`). An elided borrow generates **no**
retain/release (`owned = 0`).

## 3. Static judgments

### 3.1 Default mode — the ARC floor

Judgment `Γ ⊢ s ok` is ordinary typing plus Send/escape rules (§5). There is **no**
borrow judgment: aliasing binds retain, so every program the type checker
accepts is *memory-safe by construction of the evaluation rules* in §2 (the burden
is on codegen being faithful to the table). One default-mode ownership check does
exist: use of a **moved value** is rejected (`[M-*]`) after a binding transfer
(`mut y = x` for a class, enum, `List`, `Dict` or `Set`; `y = x` for a class or enum).

### 3.2 `--strict` — move, borrow and region judgments

State: `Δ = (Moved, Loans)` where `Moved ⊆ Name` (definitely moved ∪ maybe moved,
joined by union at control-flow merges — `mv_merge`), `Loans : Borrow → (Place, kind, region)`.

```
 x ∉ Moved                                  x ∉ Moved   no loan on x live
 ─────────────────  [use]                   ─────────────────────────────  [move]
 Δ ⊢ use x                                  Δ ⊢ let y = move x   ⇒  Moved ∪= {x}

 no live  mut-loan or move on p              no live loan at all on p
 ────────────────────────────  [shared]      ───────────────────────────  [excl]
 Δ ⊢ let b = &p   ⇒ Loans += (b, p, shr)     Δ ⊢ let b = &mut p ⇒ Loans += (b, p, mut)

 p written/moved/reassigned while a loan (b,p,_) has a later use  ⇒ reject   [B-1]/[M-*]
 write through a `ref` (shared) borrow ⇒ reject                              [B-3]
 returned borrow's region ∉ {params' regions} ∪ {from r}   ⇒ reject         [L-1..5]
```

Loans end at **last use** (non-lexical, computed on the MIR CFG, `src/mir.tr`).
`reassign x` after `Moved ∋ x` removes `x` from `Moved` (re-initialisation).
Anything the checker cannot analyse is an error (**fail closed**, `[B-4]`).

## 4. Safety theorems

Let `⊢_d P` / `⊢_s P` mean `P` passes the default / `--strict` static judgments of §3
and the Send rules of §5, and is free of `unsafe` blocks and `UnsafeSendable`.
"Run" means execution of the generated code, which is assumed to realise §2 (§8, A1).

**THM-1 (no use-after-free, no double free — INV-1).** For `⊢_d P` or `⊢_s P`, no
run of `P` reaches a memory error.

*Proof sketch.* Define the **ownership invariant** `Inv(H,R,S)`: for every `a ∈ dom H`,
`rc(a) = #{owned live cells holding a} + #{heap fields holding a, counted} + #{in-flight
transfers (arguments, thread boxes) holding a}`, and every non-owning cell (`owned = 0`,
i.e. an elided borrow) holds an `a` whose count is held by some owning cell that
outlives it.
*Preservation*: each rule of §2 preserves the equation — bind-retain adds one cell and
one count; `move` re-labels one owner (net 0); scope exit removes owned cells and
releases exactly those; the drop flag makes release conditional on the path actually
taken (a maybe-moved local is released iff its flag is `live`); storing into a
container adds a counted field, and drop glue removes it when the container reaches
zero. `raise`/`?`/`break` use the same epilogue as fall-through because they are
lowered to the same cleanup chain.
*Progress*: a `release`/`read` is enabled when `rc ≥ 1`; by `Inv`, a cell with
`owned = 1` witnesses `rc ≥ 1`. For `owned = 0` cells (elided borrows) the witness is
the lender, whose survival through the borrow's last use is exactly THM-3's premise
(E1); in default mode without `--strict`, unprovable borrows are *not* elided
(ARC fallback), so the premise holds by construction of the elider. ∎ (sketch;
the case analysis over all expression/statement forms is what the exhaustive
walkers `[E-1]` enforce in the implementation.)

**THM-2 (no leaks of tractable forms — INV-2 / INV-2′).** If additionally `P` has no
strong ownership cycle (`[S-2]` under `--strict`, otherwise by inspection), every
object is freed when the last owner dies.
*Sketch.* By `Inv`, when the last owning cell/field disappears `rc` hits `0` and drop
glue frees the object and recursively releases its fields; acyclicity makes the
recursion well-founded. Weaker in the implementation: payloads outside the
analysis (G-04) are conservatively *not* released — they trade a leak for safety, so
THM-1 is unaffected.

**THM-3 (elision soundness — THM-ELISION).** If every elided borrow satisfies (E1)
and (E2), then for every run, the elided program and the `--no-elide` (pure ARC)
program produce the same observable trace, and neither has a memory error.
*Sketch.* Simulation: relate the two machines by forgetting the extra `+1` the ARC
program holds for each elided borrow. (E1) ensures the lender cell is not released,
moved or overwritten before the borrow's last use, so each `read` through the borrow
hits a live object in both machines and reads the same value (no intervening write,
by `[B-1]`); (E2) ensures no count is ever needed beyond the lender's life. The
extra count in the ARC machine only delays a free, which is unobservable in the core
(no finalizer ordering is promised across elided borrows except through `__del__`,
see §8 A4). ∎ (sketch). Empirical backing: the differential oracle and `--ub-oracle`.

**THM-4 (no data race in safe code).** For `⊢_s P` (and, for the listed shapes,
`⊢_d P`), a run has no two concurrent accesses to the same non-atomic location where
one is a write.
*Proof sketch.* Safe code can hand data to another thread only via `spawn`,
`task_group` spawn, `Chan.send`, or a `Shared`/`Mutex`/`RwLock`/`Atomic` handle (§5).
Define `Local(τ)` = types reachable only by the owning thread. The rules ensure what
crosses has type in `Send`, whose members are: scalars; `Sendable` classes whose
fields are Send (`[T-1]`/`[T-2]`, transitively through `Shared`/`Weak`/`Chan`);
`Shared[τ]` with `τ` shareable (atomic count); `Mutex/RwLock[τ]` with `τ` Send
(access serialised by the lock); `Atomic`. A *borrow* never crosses a detached spawn
(`[T-6]`); a plain refcounted class is never shared (`[T-7]`) — so no location is
reachable from two threads except through an atomic handle or a lock. The
reference counts themselves become atomic once a second thread exists
(`_tr_mt_active`, set before the first `pthread_create`), so the ARC steps of §1 are
race-free. Mutable module-level state touched by a function value run on a thread is
rejected (`[T-8]`). Hence concurrent conflicting accesses are impossible except
inside an `unsafe`/`UnsafeSendable` region. ∎ (sketch; **partial**: gaps in
[Known Soundness Gaps § Concurrency](10_known_soundness_gaps.md#concurrency).)

## 5. Threads, Send and Sync (core rules)

```
 Send(int) Send(float) Send(bool)         Send(str) [immutable value, atomic/copied]
 ∀ field f: Send(τ_f)   class C : Sendable          Shared(τ)
 ───────────────────────────────────────  ────────────────────
 Send(C)                                  Send(Shared[τ])  ∧  Shared[τ] needs Shareable(τ)
 Send(τ)                                  Send(τ)
 ─────────────────  ─────────────────
 Send(Mutex[τ])     Send(Chan[τ])
 spawn(e)  requires Send(typeof e)  ∧  e ≠ borrow  ∧  (plain class e ⇒ e is a transfer)   [T-1,T-6,T-7]
 scope{ spawn(e) } requires Send(typeof e) ∧ e ≠ mut-borrow      (joined before scope ends)
```
`Shareable(List/Dict/Set)` is false; `Shareable(Atomic)`, `Shareable(Mutex[τ])` hold.

## 6. `unsafe`

`unsafe { s }` and `unsafe def` are the **only** forms in which raw `Ptr` deref/write/offset
(`[P-1]`,`[P-2]`), `alloc/dealloc` (`[U-1]`) and calls of `unsafe def` (`[U-3]`) are
typable; they have no ARC discipline. Theorems THM-1..THM-4 are stated for programs
**without** `unsafe` outside the trusted roots; for a program with `unsafe`, they hold
iff each block upholds the contract in
[Unsafe and Pointers § UB](../14_unsafe_and_pointers.md#undefined-behaviour-and-the-trusted-contract)
(**Safe-wrapper theorem, assumed not proven:** a `@trusted`/std function that is UB-free
for all safe-typable arguments is observationally a safe function, so safe callers
retain THM-1..THM-4). `UnsafeSendable` likewise discharges `[T-*]` by assertion.

## 7. Invariants → theorems

| Invariant (09 §2/§3/§5) | Theorem | Strength |
|---|---|---|
| INV-1 no UAF / double free | THM-1 | sketch; tested by ASan/UBSan accept corpus |
| INV-2 / INV-2′ no leaks (no cycles) | THM-2 | sketch; weaker in implementation (G-04); leak gate |
| INV-3 escape safety | the `Inv` bookkeeping row "retain xor transfer" of §2 | sketch; `[E-1]` exhaustiveness is the mechanical check |
| THM-ELISION | THM-3 | sketch; differential oracle + `--ub-oracle` |
| data-race freedom (safe code) | THM-4 | sketch, **partial** (gaps page, Concurrency) |

## 8. Outside the core / assumed

* **A1 — Codegen fidelity.** The C/LLVM emitted by `src/codegen/*` realises §2 (every
  retain/release/drop-flag guard placed as the rules say). `proof/Tauraro/Validate.lean`
  now provides a decidable, machine-checked translation validator (`checkWTL`,
  `checkFnOK`, `checkFns`, `checkProg`, `checkProgEmpty`) over the core calculus's
  `Stmt`/`FnTab` representation, with soundness theorems linking validator acceptance
  directly to `no_memory_error`, `rc_invariant`, `leak_only_cycles`,
  `no_leak_store_free`, and `elision_sound`. `tauraroc --emit-proof <out.lean>`
  (`src/proof_emit.tr`) lowers live programs directly from `HirProgram`,
  `MirSummary`, `proven_borrows`, and live Perceus-annotated OC-MIR
  (`perceus_program(lower_program(hir), msum)`) into self-contained Lean 4.15.0
  files checked by BOTH `Tauraro.Validate` (core calculus, including
  `try`/`except`/`finally`, `with`, `defer`, `for ... in range(...)`, and
  literal/wildcard/bind/or `match` lowering) and `Tauraro.MirValidate` (live
  OC-MIR/Perceus CFGs with `mDup`, `mDrop`, edge drops, and certified join
  invariants) using pure kernel reduction (no `sorry`, `admit`, custom axioms,
  or `native_decide`). Proves `emitted_valid`, `emitted_no_memory_error`,
  `emitted_rc_invariant`, `emitted_leak_only_cycles`, `emitted_elision_sound`,
  (when store/raise-free) `emitted_no_leak_store_free`, `emitted_mir_valid`,
  `emitted_mir_no_error`, `emitted_mir_no_leak`, and `emitted_mir_balanced_join`.
  Programs outside the core subset are rejected with `[PROOF-UNSUPPORTED]`.
  Verified and gated in CI by `scripts/check_translation_validation.sh` (13/13
  positive, 3/3 unsupported rejected, 8/8 core+MIR proof corruptions rejected).
  **The step from the exported model to the emitted C is checked at testing
  level, not proved.** `scripts/check_c_validation.sh` (CI, next to the
  translation-validation step) compiles the unchanged emitted C of those
  programs with a recording layer (`-DTAURARO_OWN_TRACE`, end of
  `runtime/tauraro_rt.h`, compiled out by default; `-finstrument-functions`
  for activations) and `scripts/cval_check.py` checks each run's class-object
  refcount events against the object-level consequences of the exported,
  Lean-validated model: V1 a per-object refcount automaton (no retain/release
  of a freed object, counts consistent with the event history, free exactly at
  0), V2 nothing live at exit, V3 no object allocated inside an activation of a
  function the OC-MIR gives no escape route survives that activation, V4 only
  exported+validated functions run; plus equal stdout with the default build.
  13/13 accepted programs, 7/7 corrupted-C variants rejected (missing,
  duplicated and one-path-only releases, missing and extra retains, a raw count
  change bypassing the primitives). It found one real divergence, since fixed:
  `tests/proof_validate/13_with_defer.tr` leaked the `with` resource in C although
  the exported model releases it (now an accepted program). This is
  not an operation-level refinement check: `src/codegen/c.tr` is HIR-driven
  with its own parameter convention (class parameters borrowed, caller
  releases) and does not implement the exported OC-MIR operation by operation
  (e.g. no drop flag in the C of `04_branch_dropflag`). Not covered: paths not
  executed, strings/collections/payload boxes, use-after-free through plain
  field reads (ASan/UBSan gates), release timing within the allowed window,
  and observable behaviour beyond stdout equality (comparing the model's
  output with the C's by hand found that `12_try_except_finally` skipped
  `finally` on an early `return`; fixed). Emitted C/LLVM in general remains backed by
  corpus, ASan/UBSan and leak gates.
* **A2 — Backend compilers and linker.** `cc`/`clang`/LLVM are trusted to compile the
  emitted code without introducing UB-dependent miscompilation. The C output is
  intended to be UB-free for safe programs, but is not machine-checked to be.
* **A3 — Runtime.** `runtime/tauraro_rt.h`, `tauraro_llvm.c`, libc and pthreads are
  trusted (allocator, atomics, string/collection primitives, channel and lock
  implementations). Atomic-count correctness is assumed (acquire/release subtleties
  of the relaxed-increment/ordered-decrement scheme are not modelled).
* **A4 — Finalizer timing and cycles.** `__del__` order and run-time of elided vs
  retained values is not specified; reference cycles leak (INV-2′), and `Weak`
  upgrade races are modelled only as "returns null or a fresh count".
* **A5 — `unsafe`, `UnsafeSendable`, `@trusted` modules, std** (std modules pass the
  `--strict` checks as user code, G-24, but their `unsafe` cores are trusted), **FFI** (`extern` functions and C shims are opaque, with
  no ownership contract beyond the declared parameter passing), inline `asm`,
  GPU blocks, `--freestanding` allocators.
* **A6 — Termination and panics.** The theorems are partial-correctness safety
  statements; liveness (deadlock freedom, termination, stack overflow, OOM) is out
  of scope. A runtime abort (bounds check, unwrap of `None`) is a *defined* stop, not
  a memory error.
* **A7 — The implementation is one compiler.** It is also the self-hosted subject
  (fixpoint), so a defect in the checker can be bootstrapped; there is no
  independent second implementation.
* **Not modelled:** the full type system (generics, interfaces, enums with
  payloads), region polymorphism beyond a single `from` parameter, `Weak`, macros —
  each reduces in the implementation to the forms above but the reduction is not
  argued here. (Closures' capture modes are mechanized separately, in
  `proof/Tauraro/Closures.lean`.)

## 9. Executable model

`python3 tests/spec/core_model.py` interprets a fragment of the calculus
(alloc, aliasing bind, borrow, use, container store, blocks, branches) with an
explicit refcounted heap, a `--strict` style checker (use-after-move, mutate/move
while borrowed, no moving out of a borrow) and a default-mode (ARC floor) semantics
that elides a borrow only if the checker proves it. On 20,000 random programs it
checks: accepted programs hit no memory error (THM-1), free every object (THM-2) and
trace identically with and without elision (THM-3). The model has caught real
specification bugs in earlier drafts (e.g. a self-borrow `a := &a`, moving out of a
borrow), which is why those rules appear in §3.2. It is *not* cross-checked against
`tauraroc` automatically; the relation to the compiler is the one in §8 A1.

Mechanized so far (roadmap 5.3): the first-order core above, in `proof/` (Lean 4), including
calls, return cleanup chains, `break`/`continue`/`raise`/`?` exits, drop flags and the INV-2′
cycle lemma. A decidable translation validator for the core calculus's `Stmt`/`FnTab`
representation (`proof/Tauraro/Validate.lean`, see §8 A1), verified lowering for
`try`/`except`/`finally` and `with` resource-scope blocks
(`proof/Tauraro/TryFinally.lean`), an exclusive `mut ref` borrow and
region/outlives core (`proof/Tauraro/MutRef.lean`, proving Aliasing XOR Mutability,
reborrowing acyclicity, region outlives, refcount preservation, and memory safety),
and a multi-threaded `Send`/`Shareable`/`Mutex`/`Chan`/`spawn`/scoped-task-group model
(`proof/Tauraro/Threads.lean`, proving THM-4 data-race freedom `no_data_race` /
`stepN_no_data_race` and `ex_scoped_task_group_race_free`) are now mechanized.
Live refcount-annotated Perceus OC-MIR export and validation
(`proof/Tauraro/MirValidate.lean`, `tauraroc --emit-proof`) is now mechanized and
gated in CI by `scripts/check_translation_validation.sh`. Future work, in order
of value: emitted C/LLVM backend fidelity, combining the separate developments,
and differential-testing the model against `tauraroc` on the reject/accept corpora.
