# Advanced — Known Soundness Gaps

> This page is the public list of places where Tauraro's safety checks do not yet
> deliver what the [Safety Specification](09_safety_spec.md) intends. It plays the
> role of Rust's `I-unsound` issue label: every gap that is known is written down
> here, with the mode it affects and its status. When a doc page makes a safety
> claim, the claim holds **except for the open entries below**.
>
> The list comes from the November 2026 Rust-parity review of the compiler
> ("Roadmap n.n" below refers to its work items; the `p..`/`b..`/`u..` names are
> the probe programs used there). It is
> meant to shrink: when you close a gap, change its **Status** to `fixed (<commit>)`
> and name the regression test that now guards it. Do not delete fixed rows until
> the next release, so readers can see what changed.

**Status values:** `open` · `partial` (some shapes fixed, others not) · `fixed (<commit>)`.
**Mode:** `default` = affects programs compiled with no flags; `strict` = only
weakens what `--strict` proves (the ARC floor still keeps the program memory-safe);
`docs` = the implementation is fine but a guarantee is stated too strongly.

## Memory safety (the ARC floor)

| ID | Gap | Mode | Status | Guarded by / notes |
|---|---|---|---|---|
| G-01 | A class field declared `ref str` / `ref Node` skips the retain on store; storing a local into it and returning the object is a heap use-after-free (`p09`, `p13`). Roadmap 0.1. | default | fixed (b31d0e7) | a `ref` field owns its value at runtime (store retains, drop releases); `oracle/ref_field_retain.tr` checks the emitted C, `runtime_san/ref_field_owning.tr` runs the old UAF shapes under ASan+LSan. Classes of the trusted std keep borrowed views (std `JsonRef.doc`) on the audited-std contract |
| G-02 | `return None` from a `-> Class` function compiles and segfaults; a class-typed field left uninitialised is null; an unannotated `o = None` prints `(null)` (`p06b`, `p06c`, `p10d`). `[M-7]` fires only at annotated declarations. Roadmap 0.4. | default | fixed | `[M-7]` on return / argument / field store / assignment, `[I-2]` for class-typed fields, untyped `None` prints `None`; `reject/none_*.tr`, `reject/unset_class_field_read.tr` |
| G-03 | `[I-2]` misses fields initialised through a method call, giving a null access (`b14`, `b15`). Roadmap 0.4. | default | fixed | per-callee `[I-2]` summaries (certain reads in the straight-line prefix); `reject/unset_field_read_via_*.tr`, `accept/unset_field_set_by_method.tr` |
| G-04 | Leaks: collections in `Result`/tuple/enum payloads, closure captures or generic class instances, `Option` payloads not built in place, generic enums, maybe-moved locals and strong reference cycles (default mode) are never freed. Leaks are memory-safe, but the docs used to promise none. Roadmap 1.2–1.3. | default | partial | collections carry a refcount header and nested collections are co-owned by their container (`tests/regression/coll_rc_nested.tr`); collection fields own their value (stores retain, overwrites park the old value until the frame exits, `_trdrop_T` releases through generated drop glue) and alias-bound collection locals own a reference: `tests/regression/coll_rc_fields.tr`; a `str` return evaluates into a temporary before the other locals are released. Tracked by `tests/asan_leak_allow.list` size |
| G-05 | User `__del__` / `drop` methods never run. Roadmap 1.5. | default | fixed | `def __del__(self)` runs when the count reaches zero, before the fields (released in declaration order), on the C, LLVM and native backends; `[D-1]`/`[D-2]`/`[D-3]`; `--debug` exit report of cycle-held objects; `drop()` stays an ordinary method. Still not run for objects that are leaked (G-04, G-07). `tests/lang/158_destructors.tr`, `tests/native/destructors.tr`, `scripts/debug_runtime_check.sh` |
| G-06 | `Shared[T]`/`Weak[T]`: the last strong drop and the last weak drop on different threads can both free the control block (found by reading the code; not reproduced). Roadmap 0.3. | default | fixed (101d67f) | strong handles hold one implicit weak; `tests/concurrency/rt` stress harness |
| G-07 | More leaks found while adding destructors (each means a `__del__` silently never runs): a `Shared[T].init(...)` local (the `shared x = ...` form is released), an `Option[Class]` local (neither on reassignment nor at scope exit), and, on the native/LLVM backends only, an object returned by a user function. Heap locals declared inside an `if`/`elif`/`else` branch are never released either. Releasing them is a one-line sema change, but it removes leaks that currently mask over-releases elsewhere: e.g. a `while`-body local bound from a call that returns a collection element without a retain (`cc = ws.cell_at(r, c)` in `std/encoding/xlsx.tr`, where `cell_at` returns `self.cells[i]` or a fresh cell) is released at the end of each iteration; with branch locals released, `tests/lang/139_xlsx.tr` hits a use-after-free. Needs the 1.2–1.4 ownership work first. Roadmap 1.2–1.3. | default | partial | branch locals released at the branch end, `Shared[T].init(..)` and `Option.Some(<fresh instance>)` locals at scope exit, native/LLVM object returns are fresh, the `cell_at` over-release is fixed, and an instance moved into a detached thread is released after the worker: `tests/regression/g07_drops.tr`, `tests/regression/spawn_moved_release.tr`, `tests/native/obj_return_del.tr`. Still open: an `Option[Class]` local reassigned (to `None` or another value) |

## Concurrency

| ID | Gap | Mode | Status | Guarded by / notes |
|---|---|---|---|---|
| G-10 | `racecheck` follows only direct calls: a spawned function that writes a module-level `mut` through a function value (`f = bump; f()`) or a global `List.append` reached that way races under TSan (`p01`, `p06`). Roadmap 0.6 / 3.2. | default | fixed (b053719) | `reject/race_global_via_fn_value*.tr`, `reject/race_global_list_via_fn_value.tr`; since roadmap 3.2 a type rule instead of "every value-taken function": function-typed parameters that run on another thread are marked thread-run and every caller must pass a thread-safe function, so user spawn wrappers inherit it (`reject/spawn_wrapper_fn_value.tr`, `reject/spawn_wrapper_relay_fn_value.tr`). Calls through a `def` field, a global, a local and a collection element resolve to the functions ever stored there (traced through function and method parameters); only an untraceable value (a call result, a closure) keeps the conservative rule: `reject/race_fn_field_effect.tr`, `reject/race_fn_global_effect.tr`, `accept/race_fn_field_safe.tr`, `accept/race_fn_collection_safe.tr`. Function values themselves cross threads (`accept/thread_fn_value_spawn.tr`); a closure handed to a thread-run parameter is `[T-6]` (`reject/spawn_closure_to_wrapper.tr`) |
| G-11 | Guard tracking is per-name, so an aliased `Mutex.get()` guard used after `unlock()` is accepted (`p03`). Roadmap 0.6 / 3.3. | default | fixed (b053719) | `reject/guard_alias_after_unlock.tr` |
| G-12 | Lock-order analysis covers module-level mutexes only; `ab(m1, m2)` and `ab(m2, m1)` spawned together deadlock (`p09b`). Roadmap 3.5. | default | fixed | parameter-sensitive lock order since b053719 (`reject/lock_order_inversion_params.tr`); also through calls (a lock held across a call orders every lock the callee acquires, mapped through its arguments), nested `with m.lock()` blocks, `Shared[Mutex[T]]` parameters and `.clone()` handles at spawn sites: `reject/lock_order_via_helper.tr`, `reject/lock_order_param_helper.tr`, `reject/lock_order_with_blocks.tr`, `reject/lock_order_shared_clone.tr` (p09), `accept/lock_order_helpers_consistent.tr`; locks reached through fields (`self.a`, keyed by class and field) and through module-level collections of locks with a literal or named index (`locks[0]`): `reject/lock_order_through_fields.tr`, `reject/lock_order_through_collection.tr`, `accept/lock_order_*_consistent.tr`. Elements picked by a computed index (`locks[(i + 1) % n]`) are not distinguished |
| G-13 | A `Mutex` guard held across `await` compiles with no diagnostic (`p12b`). Roadmap 3.3. | default | fixed (b053719) | `reject/mutex_held_across_await.tr` |
| G-14 | Sendable was nominal: `Mutex[T]`/`RwLock[T]` were Sendable for any `T`, `Shared[List[int]]` passed the spawn check (`p05`), there was no `Sync`, and `[T-3]` (unsynchronised mutable field in a Sendable class) was only a warning. Roadmap 3.1. | default | fixed | structural Sendable for user classes; Send vs shareable (Sync); `Mutex[T]`/`RwLock[T]` need a Send `T`; `Shared[T]` needs a shareable `T`; `[T-3]` is an error under `--strict` for fields written after construction. `reject/shared_list_spawn.tr`, `reject/mutex_nonsend_payload.tr`, `reject/mutex_plain_class_alias.tr`, `reject/sendable_mutable_field_strict.tr`, `reject/auto_sendable_mutable_field_strict.tr`, `accept/auto_sendable_shared.tr` |
| G-15 | `[T-7]` (a plain refcounted class crossing threads) was checked only under `--strict`, so default-mode code could share one with a thread that outlives it. Roadmap 3.5. | default | fixed | `[T-7]` runs in default mode for detached spawns, `Chan[T]` payloads and the transitive (`Mutex`/collection/field) case; `task_group` spawns of a Sendable class stay default-legal (joined; refcounts are atomic once threads exist). `reject/detached_spawn_shared_class.tr`, `reject/mutex_plain_class_alias.tr` |
| G-16 | A detached `Thread.spawn` given an owned `str`/class whose source scope ends first could dangle (spec §5 item 1; a class argument was a heap use-after-free in default mode). Roadmap 3.4. | default | fixed | detached spawns need owned arguments: `[T-12]` (`str`), `[T-7]` (class), `[T-1]` (collections); a transferred argument (the spawn is its last use) moves into the thread. `task_group:` is scoped and may lend `ref`s. `reject/detached_spawn_str_dangle.tr`, `reject/detached_spawn_shared_class.tr`, `reject/task_group_mut_ref.tr`, `accept/thread_transfer_moved_*.tr`, `accept/task_group_ref_borrow.tr`. A moved argument is not yet released when the thread ends (a leak, not a dangle) |
| G-17 | `Once.do_once()` returns `false` to losing threads immediately, so they can run ahead of the initialisation. Roadmap 0.3. | default | fixed (101d67f) | three-state blocking `Once`; `tests/concurrency/rt/once_stress.c` |
| G-18 | The work-stealing deque's buffer slots are plain loads/stores (formally a C11 data race). Roadmap 3.5. | default | fixed (cb77dce) | relaxed-atomic slots + release-store publish |
| G-19 | `UnsafeSendable` cores are trusted, not proven (by design, like `unsafe impl Send`). | — | by design | |

## `--strict` completeness

These weaken what `--strict` *proves*. The program stays memory-safe at runtime,
because every unproven borrow falls back to refcounting.

| ID | Gap | Mode | Status | Guarded by / notes |
|---|---|---|---|---|
| G-20 | The MIR borrow check is skipped for any function containing `pass`, `defer`, `spawn`, `task_group`, `select`, `free`, `asm` or a GPU block (`p02`–`p04`). Roadmap 0.2. | strict | fixed (b31d0e7) | `pass`/`defer`/`spawn`/`task_group`/`chan_select`/`free`/GPU are lowered for the checks; `asm` outside `unsafe:` is `[B-4]` under `--strict`; `reject/borrow_check_not_skipped_*.tr`, `reject/borrow_alias_xor_mut_pass.tr`, `reject/strict_unchecked_asm.tr` |
| G-21 | Borrows are tracked by annotation, not by type: `r = head(xs); xs.clear(); use(r)` is accepted while `r: ref str = head(xs)` is rejected (`b03`, `b06`). Roadmap 2.1. | strict | fixed (cdcf23e) | the borrow follows the callee's `-> ref .. from p` signature into an un-annotated binding (direct calls); `reject/borrow_unannotated_ref_call.tr`, `reject/borrow_unannotated_mut_ref_call.tr`; method-call returns (`r = obj.m(xs)`, `-> ref T from self`) too: `reject/borrow_unannotated_method_call.tr` |
| G-22 | Region checks `[L-3]`/`[L-4]` cover `-> ref str` only; `where a outlives b` is trusted, not verified at call sites (`b13`). Roadmap 2.2. | strict | fixed | `[L-3]`/`[L-4]` for any `T` and for objects holding a parameter's borrow in a `ref` field (`p15`/`p16`); `where` bounds and multi-region `from` make the call's result borrow every possible source; `class C from r` binds the instance's region to its constructor arguments: `reject/region_wrong_param_*.tr`, `reject/ref_field_param_escape_*.tr`, `reject/ref_field_local_via_call.tr`, `reject/where_outlives_call_site.tr`, `reject/region_class_ctor_binding.tr`, `accept/where_outlives_ok.tr`. A method storing a parameter into a `ref` field of `self` needs a class region and binds the receiver to the argument: `reject/method_ref_field_store_*.tr`, `accept/method_ref_field_store_ok.tr` |
| G-23 | Borrow-vs-borrow overlap is checked only when both borrows are in the same basic block; `[B-3]` mutation inference sees only direct `self.field` stores (`b14`). Roadmap 2.3–2.4. | strict | partial | mutation inference is transitive (self calls, collection-field mutators, class-field methods) and `ref T = c.items[i]` borrows `c.items`: `reject/b2_transitive_mutation.tr`, `reject/b3_transitive_mutation.tr`. Cross-block borrow-vs-borrow overlap is checked with CFG liveness: `reject/borrow_overlap_cross_block.tr`, `accept/borrow_cross_block_ok.tr`. Constant indices are separate places and reborrows keep the source borrowed: `accept/index_distinct_const.tr`, `reject/index_*.tr`, `reject/reborrow_source_mutated.tr`; NLL problem cases 1-3: `accept/nll_case*.tr`, `reject/nll_case*.tr`. Still open: distinct non-constant indices (`xs[i]` vs `xs[j]`) are treated as overlapping, and origins are not Polonius-style loan sets |
| G-24 | std is trusted wholesale: when std modules are checked as user code, 161 of 295 fail `--strict`. `--strict` guarantees stop at the std boundary. Roadmap 2.7. | strict | partial | `scripts/std_strict_metric.sh` (Verify workflow) checks every std module as user code (`--audit-std`) and fails if a module listed in `tests/std_strict_clean.list` regresses: 287 of 296 modules (97.0%) are strict-clean (31.4% when the metric was introduced). Raw-pointer cores in collections (list, btree, trie), image codecs and font are small `unsafe def`s with per-site `# SAFETY:` justifications. Self-owning trees (`TlsServerConfig` routes, MIME parts, cli subcommands, parsed-document nodes) use roadmap 2.5's `Box[T]` unique owners. Remaining: one style object shared by several tables in encoding/xlsx, the bootstrap `std/core` raw-pointer code (`[P-5]`), and genuinely shared graphs (`YamlValue` anchors, which std/config also imports; the `_Call` keepalive in async/retry and std/async) |

## Trust boundary and encapsulation

| ID | Gap | Mode | Status | Guarded by / notes |
|---|---|---|---|---|
| G-30 | `pub` is not enforced across modules: a non-`pub` function can be imported and a non-`pub` field of an imported class assigned (`p27`, `p29`), so a safe wrapper around `unsafe:` code cannot rely on privacy. Roadmap 0.5. | default | fixed (b053719) | `[V-1]`/`[V-2]`; `reject/private_*.tr`; inherited members and static methods used as values: `reject/private_inherited_method.tr`, `reject/private_static_method_value.tr` |
| G-31 | Any user file may write `# @trusted` and opt out of `[P-1]`/`[P-2]`, even under `--strict` (`u01`). Roadmap 0.6. | default | fixed (b053719) | `[U-2]`, `--allow-trusted=<module>`; `reject/trusted_pragma_user_module.tr` |

## Type system and diagnostics

| ID | Gap | Mode | Status | Guarded by / notes |
|---|---|---|---|---|
| G-40 | Generic bodies are not checked against their bounds; bound satisfaction compares method names only; any one-letter class name passes every bound; generic interfaces and `v = idt(3)` fail late with `[ICE]`/`[C-1]`. Roadmap 4.1. | default | partial | definition-site `[G-1]` for methods outside the bounds, arity/return-type-compared satisfaction, declared one-letter classes checked, `v = idt(3)` and generic interfaces generate code; unbounded generics record the body's uses of each type parameter (methods, operators, fields) and check every call's concrete type against them (`[G-1]` at the call; a method no type provides is `[G-1]` at the definition): `reject/generic_unbounded_*.tr`. Generic methods of classes and uses of values not typed `T` by sema (e.g. elements of a `List[T]`) are still checked only by the C compiler |
| G-41 | `Option`/`Result`, `int` and `bool` matches are not checked for exhaustiveness (`p05`). Roadmap 0.4. | default | fixed | `[E-1]` for `Option`/`Result`; match expressions over int/str/bool need `case _:`; nested payload patterns use a pattern-matrix check: `reject/nested_pattern_*.tr`, `accept/nested_patterns.tr` |
| G-42 | Silent value changes: `c: int = 2.5` truncates despite Rule T-1, and `dict[missing]` returns `0`. Roadmap 4.3. | default | fixed | float->int is `[E-5]`; `d[k]` on a missing key panics (KeyError); `--debug`/`--strict` trap integer overflow (`wrapping_*`/`saturating_*` for intent) |
| G-43 | About 2.5% of fuzzed invalid programs reach the C compiler and surface as `[C-1]` instead of a Tauraro diagnostic. The fuzzers now run in CI (`.github/workflows/fuzz.yml`). Roadmap 4.2. | default | partial | `tests/fuzz/ci_fuzz.sh` in the `verify` workflow |

## Verification and documentation

| ID | Gap | Mode | Status | Guarded by / notes |
|---|---|---|---|---|
| G-50 | Nothing is formally proven: INV-1..INV-3 and THM-ELISION are tested (ASan/UBSan, leak gate, `elide ≡ arc` differential), not mechanized. Single implementation. | — | open | spec §6 |
| G-51 | `--strict` is not purely check-only: it also turns on release-build raw-pointer checks (`--checked-pointers`), so the emitted C differs. Harmless, and now stated in the spec. | docs | fixed (docs) | spec §3 |

## How to use this page

- **Users:** if your program depends on a guarantee, check the rows marked
  `default` here. The usual workaround is in the row or in the linked chapter.
- **Contributors:** when you close a gap, update the row in the same commit as the
  fix, add the probe as a `tests/soundness/reject/` or `accept/` test, and name it
  in the last column. When you find a new gap, add a row with the next free ID in
  its section.
