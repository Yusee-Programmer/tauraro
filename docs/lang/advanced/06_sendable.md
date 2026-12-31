# Advanced — Sendable

> This is an advanced topic. Core Tauraro development does not require understanding this. See the [Advanced Docs Index](README.md).

---

## Overview

Tauraro enforces thread safety at compile time using the `Sendable` interface. A type is `Sendable` if it is safe to pass across thread boundaries. The compiler rejects any attempt to send a non-`Sendable` type to `spawn`, through a `Chan[T]`, or to a `task_group` worker.

Sendable is **structural** for your own classes (like Rust's auto traits): a class whose fields are all Sendable is Sendable without writing anything. `implements Sendable` is only needed when you want the compiler to *check a promise* (it then reports the field that breaks it, `[T-2]`), and `UnsafeSendable` remains the single audited escape hatch.

Two questions decide whether a value may cross ([Rust's `Send` and `Sync`](https://doc.rust-lang.org/nomicon/send-and-sync.html)):

- **Can it be handed over?** (*Send*) — one thread gives the value to another and stops using it. Everything Sendable can, and so can an unsynchronised collection (`List`, `Dict`, `Set`) of Send elements, or a class holding one. A raw `Pointer`, a function value and a borrow cannot.
- **Can it be shared?** (*Sync*, what `Sendable` means for a shared value) — several threads use it at once. Primitives, `str`, `Atomic`, `Mutex[T]`/`RwLock[T]` (for a Send `T`), `Chan[T]` and classes whose fields are all Sync can; a `List`/`Dict`/`Set` cannot (two threads appending race).

`Shared[T]` hands every holder unsynchronised *mutable* access, so it needs a shareable `T`. `Mutex[T]`/`RwLock[T]` hand the payload from thread to thread behind the lock, so `T` must be Send. A value is **handed over** (not shared) when the spawn is its last use — see [Transfers](#transfers-and-scoped-threads).

This catches entire classes of concurrency bugs — data races, use-after-free from threads, sharing of non-thread-safe resources — at compile time, before the program runs.

---

## When You Need This

- You are writing code that uses `spawn`, `task_group`, or `Chan[T]` and getting [T-1] Sendable errors
- You are building a type that needs to cross thread boundaries and want to declare it safe
- You are auditing concurrent code for thread safety
- You want to understand why `Shared[T]` exists and when to use it over plain ownership

---

## Syntax Reference

### Checking if a type is Sendable

The compiler checks automatically. You don't query it — it tells you via [T-1] errors.

### Declaring a class as Sendable

You usually don't. A class whose fields are all Sendable already is:

```python
class Config:           # Sendable: every field is
    pub port: int
    pub name: str
    pub hits: Atomic[int]
```

Writing `implements Sendable` turns that into a checked promise: the compiler reports the field that breaks it (`[T-2]`), and under `--strict` a plain field that code writes after construction is an error (`[T-3]`).

```python
class MyClass implements Sendable:
    pub data: int     # all fields must be Sendable
```

### Passing across a thread boundary

```python
# Any value passed to spawn must be Sendable
# (spawn and task_group are only allowed inside an `async def`)
async def main():
    task_group:
        spawn my_func(sendable_value)

# Any type used as Chan[T] must be Sendable
mut ch: Chan[MyClass] = Chan.init(16)
```

---

## Built-in Sendable Types

| Type | Sendable | Notes |
|------|----------|-------|
| `int`, `float`, `bool`, `char` | Yes | Primitive — copied on send |
| `str` | Yes | Immutable. A *detached* thread must own it: the spawn must be its last use (it is then moved into the thread) or it must be a literal (`[T-12]`). |
| `Shared[T]` / `Weak[T]` | If `T` is shareable | Reference-counted with an **atomic** refcount (the `Arc` equivalent). Gives every holder unsynchronised access, so `T` must be shareable (Sync): `Shared[List[int]]` is rejected (`[T-1]`). |
| `Chan[T]` | If `T` is | Thread-safe channel; sends a `T` to another thread, so `T` must be Sendable. |
| `Mutex[T]` | If `T` is Send | Lock-protected mutation. Like Rust's `Mutex<T>: Send + Sync` (which needs `T: Send`): `Mutex[List[int]]` is fine, `Mutex[Node]` where `Node` holds a raw `Pointer` is not (`[T-1]`), and a plain class still reachable outside the lock is rejected (`[T-7]`). |
| `RwLock[T]` | If `T` is Send | Read-write lock (same rule as `Mutex[T]`). |
| `Atomic[T]` | Yes | Lock-free atomic operations. |
| `Pointer[T]` | Only with `UnsafeSendable` | Raw pointer — the compiler can't prove it thread-safe; assert `implements Sendable, UnsafeSendable` to take responsibility (Tauraro's `unsafe impl Send`). |
| `List[T]`, `Dict`, `Set` | **Handed over only** | Not shareable (unsynchronised mutation). A fresh collection whose last use is a `task_group` spawn is handed to that thread; to share one, use `Mutex[List[T]]`. |
| a **user class** | If its fields are | Structural: Sendable when every field is (no `implements` needed). A class with a `List` field is Send but not shareable. |
| a **plain class** handed to a *detached* thread | Only if moved | `Thread.spawn`/`ThreadPool.spawn`/`AsyncPool.spawn` may outlive the spawning frame, so a class argument must be moved in (its last use) or shared through `Shared[T]` (`[T-7]`). Under `--strict` the same holds for `task_group` spawns (Rust's `Rc: !Send`). |
| a **borrow** `ref T` / `mut ref T` | Inside `task_group:` only (`ref`) | A detached thread may outlive the borrow (`[T-6]`). `task_group:` threads are scoped — joined before the block exits — so they may take a shared `ref`, never a `mut ref`. |
| a **function value** | If thread-safe | A named function (or a local/parameter/field holding one) may be handed to a thread (`Thread.spawn(f)`, `pool.spawn(f, x)`, a `def` spawn argument) when its effect touches no unsynchronised module-level `mut` (`[T-8]`) — directly, or through any function that spawns or calls its function-typed parameter on another thread. A closure is `[T-6]`: it captures the spawning frame. |

---

## Error Codes

### [T-1] Type is not Sendable

```
error: [T-1] Type 'List' is not Sendable and cannot be safely shared across threads.
```

**Cause:** You attempted to pass a `List[T]`, unprotected class, or other non-Sendable type to a thread boundary.

**How it works:**

```python
# WRONG: the list is used again, so it is shared, and List[int] is not shareable
async def wrong():
    mut items = [1, 2, 3]
    task_group:
        spawn process(items)    # T-1
    print(len(items))

# RIGHT: share it behind a lock (a List is Send, so Mutex[List[int]] is Sendable)
async def locked():
    mut items = [1, 2, 3]
    mut m: Mutex[List[int]] = Mutex.init(items)
    task_group:
        spawn process_locked(m)
        spawn process_locked(m)

# ALSO RIGHT: hand a fresh list to ONE scoped thread (its last use)
async def handed_over():
    mut mine: List[int] = [1, 2, 3]
    task_group:
        spawn process(mine)
```

`Shared[List[int]]` is *not* a fix: `Shared[T]` makes only the reference count atomic, so two threads appending still race — it is rejected with `[T-1]`.

---

### [T-2] Sendable Class Has a Non-Sendable Field

```
error [T-2]: Class 'Counter' declares 'implements Sendable' but field 'data: List[int]' is not Sendable.
      FIX: Wrap 'data' in Mutex[List[int]] for exclusive access, RwLock[List[int]] for reader-writer,
      or Atomic[T] for numeric/flag types.
      Or remove 'implements Sendable' if 'Counter' is only used on one thread.
```

**Cause:** A class declares `implements Sendable`, but one of its fields has a
type that is not itself `Sendable` (e.g. a bare `List[T]` or another
non-Sendable class). This would let the field be shared across threads without
synchronization.

**How it works:**

```python
# WRONG: declares Sendable but has a non-Sendable field
class Counter implements Sendable:
    pub items: List[int]    # T-2: List[int] is not Sendable

# RIGHT: wrap the field
class Counter implements Sendable:
    pub items: Mutex[List[int]]
```

---

### [T-3] Primitive Field in a Sendable Class (warning)

```
warning [T-3]: Sendable class 'Counter' has primitive field 'count: int' that may cause
      data races if mutated from multiple threads.
      FIX: Use 'Atomic[int]' for safe concurrent mutation, or ensure this field
      is written only before the object is shared across threads.
```

**Cause:** A `Sendable` class has a plain numeric/bool field. Unlike
non-Sendable fields (which are a hard `[T-2]` error), primitive fields are
*allowed* — but mutating them from multiple threads without `Atomic[T]` is a
data race. In default mode this is a warning (`[T-8]` reports the concrete
racing writes it can see). **Under `--strict` it is an error** when code writes
the field after construction (outside `__init__`/`init` and the "build it, then
share it" phase on a fresh local), for a declared Sendable class and for a
structurally Sendable class that crosses threads. A field set only while
building the object is immutable once shared, so it is fine.

**How it works:**

```python
# Triggers T-3 warning: 'count' could be raced on
class Counter implements Sendable:
    pub count: int

# Fix: use Atomic[int] for fields mutated from multiple threads
class Counter implements Sendable:
    pub count: Atomic[int]

def increment(c: Counter) -> void:
    c.count.fetch_add(1)

async def main():
    mut counter = Counter()
    counter.count = Atomic.new(0)
    task_group:
        spawn increment(counter)
        spawn increment(counter)
```

### [T-6] Borrow Crosses a Thread Boundary

```
error [T-6]: a borrow (ref/mut ref) cannot cross a thread boundary
```

**Cause:** You passed a `ref`/`mut ref` borrow to `Thread.spawn`/`ThreadPool.spawn`/
`AsyncPool.spawn`. A detached thread is not scoped, so the borrowed value could be
mutated or freed by another thread, or outlive its source — the same reason Rust's
`thread::spawn` requires `'static`. (`[T-1]` doesn't catch it because `ref T` erases
to a Sendable `T`.)

`task_group:` is Tauraro's [`std::thread::scope`](https://doc.rust-lang.org/std/thread/fn.scope.html):
it joins every thread before the block exits, so a `spawn` inside it **may** take a
shared `ref`. A `mut ref` is still `[T-6]` there — two threads (or the code around
them) could write through it at once.

```python
def total(xs: ref List[int]) -> void: ...

async def main():
    mut items = [1, 2, 3]
    mut r: ref List[int] = items
    task_group:
        spawn total(r)      # OK: scoped, shared borrow
        spawn total(r)
```

```python
def run(x: mut ref int):
    mut t = Thread.spawn(worker, x)   # T-6: borrow crosses the boundary
    t.join()
```

**Fix:** pass an *owned* value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]`.

---

### [T-7] Plain Reference-Counted Class Shared With a Thread

```
error [T-7]: 'Job' is a plain reference-counted class that the spawning frame keeps
(and releases) while the thread started by Thread.spawn may still use it
```

**Cause:** a plain class instance crosses a thread boundary while the spawning code
keeps its own reference. Checked in **default mode** (roadmap 3.5) for:

- a **detached** thread (`Thread.spawn`, `ThreadPool.spawn`, `AsyncPool.spawn`): the
  thread may outlive the frame, which releases its reference when it returns — this
  shape used to be a heap use-after-free;
- a value sent on a `Chan[T]`, and a plain class reached **transitively** through a
  `Mutex[T]`, `RwLock[T]`, `List`, `Dict` or another class's field (`Mutex[Node]` whose
  `Node` is still reachable outside the lock is a race the lock cannot prevent).

A `task_group` spawn is joined before its frame can release the value, and retains/
releases are atomic once threads exist, so in default mode it needs only a Sendable
class (`[T-1]`); **under `--strict`** it is `[T-7]` too, as Rust's `Rc` is `!Send`.

```python
class Job:
    pub id: Atomic[int]

def worker(j: Job): ...

# WRONG: the frame keeps using j and releases it on return
mut j = Job()
mut t = Thread.spawn(worker, j)
print(j.id.load())               # T-7

# RIGHT: hand it over (the spawn is its last use) ...
mut j2 = Job()
mut t2 = Thread.spawn(worker, j2)

# ... or share it (Shared[T] has an atomic refcount, like Arc)
shared j3 = Job()
mut t3 = Thread.spawn(worker3, j3.clone())
```

**Fix:** make the spawn the last use of the value (a *transfer*), or use `Shared[T]`.

---

### [T-12] Detached Thread May Outlive Its `str` Argument

```
error [T-12]: 'name' is a `str` the spawning function still owns, but `Thread.spawn`
starts a DETACHED thread that may outlive this frame
```

**Cause:** the `'static` analogue for detached threads (roadmap 3.4). A detached
thread must own its arguments. A `str` argument that the spawning function keeps
using is released when the function returns, under the running thread. A string
literal, a `Shared[T]` handle, or a `str` whose last use is the spawn (it is then
moved into the thread) is fine; so is any argument of a `task_group` spawn.

---

### Transfers and scoped threads

A spawn argument is **handed over** (a *transfer*, Rust's `move`, Swift's "send if
disconnected") when it is a local bound to a fresh value (a constructor, a call
result or a literal), the spawn is its last use (and is not inside a loop the
binding is outside of), and the spawn names it once. If nothing else could have
taken a reference before the spawn (it was only used through `x.f`, `x[i]` or list
methods), it is *disconnected* and may even be an unsynchronised collection.

| | `task_group:` spawn (scoped) | `Thread.spawn` / pool spawn (detached) |
|---|---|---|
| shareable (Sync) value | yes | yes (classes: shared via `Shared[T]` or moved) |
| Send-only value (`List`, a class with a `List` field) | if disconnected and moved | no |
| `ref` borrow | yes | no (`[T-6]`) |
| `mut ref` borrow | no (`[T-6]`) | no (`[T-6]`) |
| owned `str` | yes | if moved or a literal (`[T-12]`) |

---

### `UnsafeSendable` — the audited escape hatch

`UnsafeSendable` is Tauraro's `unsafe impl Send/Sync`. Adding it to a class
(`implements Sendable, UnsafeSendable`) asserts that **you have audited** the
class's cross-thread safety, and opts it out of the automatic field check (`[T-2]`,
including raw `Pointer` fields) **and** the refcount check (`[T-7]`). It is the small,
explicit unsafe core a systems framework needs (like the `unsafe` inside
hyper/tokio) — e.g. a read-only handle shared behind an atomic `Shared[T]`.

```python
class ConnJob implements Sendable, UnsafeSendable:   # audited: read-only App + owned conn
    pub app:  Mutex[App]
    pub conn: Mutex[HttpConn]
```

**The rule that keeps the guarantee honest:** a program that compiles **without**
any `UnsafeSendable` has the *full*, machine-checked `Send`/`Sync` guarantee. Every
`UnsafeSendable` is a labeled, greppable point where a human took responsibility —
exactly like `unsafe` blocks. Use it only at a real framework boundary, never to
silence an error in ordinary code.

---

## Patterns

### Pattern: Shared read-only data

For data loaded once and read by many threads:

```python
async def main():
    mut config = Shared[Config].init(load_config())

    task_group:
        spawn worker_a(config)
        spawn worker_b(config)
        spawn worker_c(config)
```

`Shared[T]` provides shared ownership with atomic reference counting. The config is freed when the last thread drops its reference.

---

### Pattern: Shared mutable counter with Atomic

For a simple counter that many threads increment:

```python
def worker(n: int, counter: Atomic[int]) -> void:
    mut i = 0
    while i < n:
        counter.fetch_add(1)
        i = i + 1

async def main():
    mut total: Atomic[int] = Atomic.new(0)
    task_group:
        spawn worker(100, total)
        spawn worker(200, total)

    print(total.load())    # 300
```

`Atomic[T]` supports: `load()`, `store(val)`, `fetch_add(n)`, `fetch_sub(n)`, `swap(val)`, `cas(expected, new)` (alias `compare_exchange`).

---

### Pattern: Protected mutable state with Mutex

For complex mutable state that needs atomic read-modify-write, put the data inside the lock and pass the `Mutex` to each thread:

```python
def record_hit(stats: Mutex[Dict[str, int]]) -> void:
    with stats.lock() as s:
        s.set("hits", s.get("hits") + 1)

async def main():
    mut stats: Mutex[Dict[str, int]] = Mutex.init(Dict[str, int].init())
    with stats.lock() as s:
        s.set("hits", 0)

    task_group:
        spawn record_hit(stats)
        spawn record_hit(stats)

    with stats.lock() as s:
        print(s.get("hits"))    # 2
```

`with m.lock() as g:` releases the lock when the block ends. A `Mutex` around a plain (non-`Sendable`) class instance is rejected for threads (`[T-7]`): use a collection or primitive payload, or `Atomic` fields.

---

### Pattern: StructuredGroup — catch panics

`StructuredGroup` runs zero-argument functions on their own threads and records the first panic instead of ending the process:

```python
from std.async.structured import StructuredGroup

def main():
    mut group = StructuredGroup.new()

    group.go(fetch_users as Pointer[char])
    group.go(fetch_products as Pointer[char])

    group.wait_all()    # waits for every thread
    if not group.ok():
        print(f"error: {group.first_panic()}")
```

Use `StructuredGroup` when every task should run to completion even if one of them panics. `group.rethrow()` raises the recorded panic in the calling thread.

---

### Pattern: Implementing Sendable on a custom class

Put the protected data *inside* the lock. The class is then Sendable structurally, and `implements Sendable` asks the compiler to check it:

```python
class ThreadSafeQueue implements Sendable:
    pub _items: Mutex[List[str]]

extend ThreadSafeQueue:
    pub def init() -> ThreadSafeQueue:
        mut q = ThreadSafeQueue()
        q._items = Mutex.init(List[str].init())
        return q

    pub def push(self, item: str) -> void:
        with self._items.lock() as items:
            items.append(item)

    pub def pop(self) -> Option[str]:
        mut out: Option[str] = Option.None
        with self._items.lock() as items:
            if len(items) > 0:
                out = Option.Some(items[0])
                items.remove(0)
        return out
```

A version with a separate `_lock: Mutex[int]` next to a bare `_items: List[str]` field is **rejected** (`[T-2]`): a `List` is not shareable, and the compiler cannot see that the lock guards it.

---

## Common Mistakes

**Wrapping a `List[T]` in `Shared[T]` without a lock.** `Shared[T]` provides safe *shared ownership* (the reference count is atomic) but does not protect the inner value from concurrent mutation, so `Shared[List[int]]` is rejected (`[T-1]`). Use `Mutex[List[int]]`.

**Sharing a class instance with a detached thread.** Hand it over (make the spawn its last use) or wrap it in `Shared[T]`; the class itself still needs `Atomic`/`Mutex` fields if several threads mutate it.

**Holding locks across `async` suspension points.** An `async def` that holds a `Mutex` guard and then `await`s suspends the task while holding the lock. Another task may try to acquire the same lock and deadlock. Release the lock before awaiting.

**Declaring `implements Sendable` without making the class actually safe.** The compiler checks that all fields are `Sendable` but cannot verify your algorithmic invariants. If you declare `Sendable` on a class with internal mutable state that is not locked, data races will occur at runtime.

---

## Best Practices

- **Default to owned data per thread, not shared state.** The safest concurrent code is code where each thread owns all its data. Shared state is only needed when threads genuinely need to communicate.
- **Use `Chan[T]` for communication between threads.** Instead of sharing mutable state, send values through a channel. This naturally serializes access and avoids races.
- **Use `Atomic[T]` for simple counters and flags.** Lock-free for the common case. Use `Mutex[T]` only when the update involves reading, computing, and writing multiple values atomically.
- **Use `StructuredGroup` when a panic in one task must not end the process.** `task_group` waits for its threads, and a panic in one ends the process; `StructuredGroup` catches panics and keeps the first message.
- **Minimize the scope of lock guards.** Lock as late as possible, unlock as early as possible. Don't do I/O, computation, or allocation while holding a lock.

---

See also:
- [09 — Safety Specification](09_safety_spec.md) — the normative statement of what Tauraro's concurrency safety guarantees, and the honest remaining gaps
- [16 — Concurrency](../16_concurrency.md)
- [07 — Concurrency Guide](07_concurrency_guide.md) — models, primitives, decision matrix
- [03 — Channel Select](03_channel_select.md)
- [02 — Advanced Ownership](02_advanced_ownership.md)
- [19 — Compiler Errors](../19_compiler_errors.md) (Sendable errors use the `[T-*]` codes)
