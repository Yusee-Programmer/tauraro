# Advanced — Sendable

> This is an advanced topic. Core Tauraro development does not require understanding this. See the [Advanced Docs Index](README.md).

---

## Overview

Tauraro enforces thread safety at compile time using the `Sendable` interface. A type is `Sendable` if it is safe to pass across thread boundaries. The compiler rejects any attempt to send a non-`Sendable` type to `spawn`, through a `Chan[T]`, or to a `task_group` worker.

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

```python
class MyClass implements Sendable:
    pub data: int     # all fields must be Sendable or primitives
```

By declaring `implements Sendable`, you take responsibility for ensuring the class is genuinely thread-safe. The compiler checks that all fields are also `Sendable`.

### Passing across a thread boundary

```python
# Any value passed to spawn must be Sendable
task_group:
    spawn my_func(sendable_value)

# Any type used as Chan[T] must be Sendable
mut ch: Chan[MyClass] = Chan[MyClass].init(16)
```

---

## Built-in Sendable Types

| Type | Sendable | Notes |
|------|----------|-------|
| `int`, `float`, `bool`, `char` | Yes | Primitive — copied on send |
| `str` | Yes | Owned + read-only on the worker; the caller keeps ownership. Safe when the caller outlives the thread (the structured APIs `join`); a *detached* thread must not outlive it. |
| `Shared[T]` / `Weak[T]` | If `T` is | Reference-counted with an **atomic** refcount (the `Arc` equivalent). Sendable **only if `T` is Sendable** — checked transitively, so non-thread-safe data can't be reached through the handle. |
| `Chan[T]` | If `T` is | Thread-safe channel; sends a `T` to another thread, so `T` must be Sendable. |
| `Mutex[T]` | Yes | Lock-protected mutation (serializes access to `T`). Today the compiler accepts any `T`; Rust requires `T: Send`, and Tauraro will too ([gap G-14](10_known_soundness_gaps.md#concurrency)). |
| `RwLock[T]` | Yes | Read-write lock (same caveat as `Mutex[T]`). |
| `Atomic[T]` | Yes | Lock-free atomic operations. |
| `Pointer[T]` | Only with `UnsafeSendable` | Raw pointer — the compiler can't prove it thread-safe; assert `implements Sendable, UnsafeSendable` to take responsibility (Tauraro's `unsafe impl Send`). |
| `List[T]`, `Dict`, `Set` | **No** | Not thread-safe (unsynchronized mutation) — wrap in `Shared[T]` / `Mutex[T]`. |
| a **plain class** instance | **No** (`[T-7]`) | Every heap class is reference-counted; a *plain* class uses a **non-atomic** refcount, so it is `!Send` exactly like Rust's `Rc` — two threads retaining/releasing it would race the count. Use `Shared[T]` (atomic `Arc`). |
| a **borrow** `ref T` / `mut ref T` | **No** | A borrow can dangle or race across threads (`[T-6]`); send an owned value or a handle. |

---

## Error Codes

### [T-1] Type is not Sendable

```
error [T-1]: type 'List[int]' is not Sendable — cannot pass to spawn
```

**Cause:** You attempted to pass a `List[T]`, unprotected class, or other non-Sendable type to a thread boundary.

**How it works:**

```python
mut items = [1, 2, 3]

# WRONG: List[int] is not Sendable
task_group:
    spawn process(items)    # T-1

# RIGHT: share it behind a lock
mut shared_items = Shared[Mutex[List[int]]].init(Mutex.init(items))
task_group:
    spawn process(shared_items)    # OK: Shared[Mutex[...]] is Sendable
```

If you only need to read the list from multiple threads:

```python
# Pass by value (copy) if the list is small:
task_group:
    spawn process(clone(items))    # each thread gets its own copy
```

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
data race. This is a warning, not an error, because read-only or
single-writer usage is safe.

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

task_group:
    spawn increment(shared_counter)
    spawn increment(shared_counter)
```

### [T-6] Borrow Crosses a Thread Boundary

```
error [T-6]: a borrow (ref/mut ref) cannot cross a thread boundary
```

**Cause:** You passed a `ref`/`mut ref` borrow to `Thread.spawn`/`ThreadPool.spawn`/
`spawn`. Spawn is not scoped, so the borrowed value could be mutated or freed by
another thread, or outlive its source — the same reason Rust's `thread::spawn`
requires `'static`. (`[T-1]` doesn't catch it because `ref T` erases to a Sendable `T`.)

```python
def run(x: mut ref int):
    mut t = Thread.spawn(worker, x)   # T-6: borrow crosses the boundary
    t.join()
```

**Fix:** pass an *owned* value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]`.

---

### [T-7] Plain Reference-Counted Class Crosses a Thread

```
error [T-7]: 'Node' is a plain reference-counted class — its refcount is
thread-local (non-atomic), so it is not 'Send' (exactly why Rust's 'Rc' is '!Send')
```

**Cause:** You passed a plain class instance across a thread boundary. Its refcount
is non-atomic (fast, but single-thread-only); two threads adjusting it would race.
Checked **transitively** — a plain class reached through a `Mutex[T]`, `Vec[T]`,
`Dict`, or another class's field is rejected too.

```python
class Node:
    pub v: int

def worker(n: Node): ...

# WRONG:
mut n = Node(...)
Thread.spawn(worker, n)          # T-7: Node's rc is non-atomic → !Send

# RIGHT: Shared[T] has an atomic refcount (Arc)
shared n = Node(...)
Thread.spawn(worker, n.clone())  # OK
```

**Fix:** use `Shared[T]` for anything shared across threads.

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
mut total = Atomic[int].init(0)

def worker(data: List[int], counter: Atomic[int]) -> void:
    for item in data:
        counter.fetch_add(1)

task_group:
    spawn worker(slice_a, total)
    spawn worker(slice_b, total)

print(total.load())
```

`Atomic[T]` supports: `load()`, `store(val)`, `fetch_add(n)`, `fetch_sub(n)`, `compare_exchange(expected, new)`.

---

### Pattern: Protected mutable state with Mutex

For complex mutable state that needs atomic read-modify-write:

```python
class Stats:
    pub hits:   int
    pub misses: int

extend Stats:
    pub def init() -> Stats:
        mut s = Stats()
        s.hits   = 0
        s.misses = 0
        return s

mut stats_lock = Shared[Mutex[Stats]].init(Mutex.init(Stats.init()))

def record_hit(lock: Shared[Mutex[Stats]]) -> void:
    mut guard = lock.get().lock()
    guard.get().hits = guard.get().hits + 1

def record_miss(lock: Shared[Mutex[Stats]]) -> void:
    mut guard = lock.get().lock()
    guard.get().misses = guard.get().misses + 1
```

The `Mutex[T]` guard is released automatically when `guard` goes out of scope (end of function or block).

---

### Pattern: StructuredGroup — collect all errors

`StructuredGroup` spawns multiple tasks and collects all errors, not just the first:

```python
from std.async import StructuredGroup

def main():
    mut group = StructuredGroup.init()

    group.spawn(lambda: fetch_users()?)
    group.spawn(lambda: fetch_products()?)
    group.spawn(lambda: fetch_orders()?)

    mut errors = group.wait()    # waits for all, collects all errors
    if len(errors) > 0:
        for e in errors:
            print(f"error: {e}")
```

Use `StructuredGroup` when all tasks must complete (or fail) before proceeding and you want to see every error, not just the first one.

---

### Pattern: Implementing Sendable on a custom class

If you build a class that is genuinely thread-safe (e.g., it wraps an OS primitive or uses internal locking), declare it `Sendable`:

```python
class ThreadSafeQueue implements Sendable:
    pub _lock:  Mutex[int]    # internal lock — also Sendable
    pub _items: List[str]     # protected by _lock

extend ThreadSafeQueue:
    pub def init() -> ThreadSafeQueue:
        mut q = ThreadSafeQueue()
        q._lock  = Mutex.init(0)
        q._items = []
        return q

    pub def push(self, item: str) -> void:
        mut guard = self._lock.lock()
        self._items.append(item)

    pub def pop(self) -> Option[str]:
        mut guard = self._lock.lock()
        if len(self._items) == 0: return Option.none()
        mut val = self._items[0]
        self._items = self._items[1:]    # remove first
        return Option.some(val)
```

By declaring `implements Sendable`, you assert this class is thread-safe. The compiler verifies that all fields (`_lock`, `_items`) are themselves `Sendable`.

---

## Common Mistakes

**Wrapping a `List[T]` in `Shared[T]` without a lock.** `Shared[T]` provides safe *shared ownership* (the reference count is atomic) but does not protect the inner value from concurrent mutation. Two threads mutating a `Shared[List[int]]` simultaneously is a data race. By the table above `Shared[List[int]]` is not Sendable, but the `spawn` check does not reject it yet ([gap G-14](10_known_soundness_gaps.md#concurrency)), so use `Shared[Mutex[List[int]]]`.

**Sending raw class instances to threads.** Plain classes are not `Sendable`. Wrapping them in `Shared[T]` makes the reference safe to copy across threads; the class itself still needs synchronization if mutated.

**Holding locks across `async` suspension points.** An `async def` that holds a `Mutex` guard and then `await`s suspends the task while holding the lock. Another task may try to acquire the same lock and deadlock. Release the lock before awaiting.

**Declaring `implements Sendable` without making the class actually safe.** The compiler checks that all fields are `Sendable` but cannot verify your algorithmic invariants. If you declare `Sendable` on a class with internal mutable state that is not locked, data races will occur at runtime.

---

## Best Practices

- **Default to owned data per thread, not shared state.** The safest concurrent code is code where each thread owns all its data. Shared state is only needed when threads genuinely need to communicate.
- **Use `Chan[T]` for communication between threads.** Instead of sharing mutable state, send values through a channel. This naturally serializes access and avoids races.
- **Use `Atomic[T]` for simple counters and flags.** Lock-free for the common case. Use `Mutex[T]` only when the update involves reading, computing, and writing multiple values atomically.
- **Use `StructuredGroup` for parallel work that must all complete.** `task_group` fires-and-forgets; `StructuredGroup` collects and surfaces every error.
- **Minimize the scope of lock guards.** Lock as late as possible, unlock as early as possible. Don't do I/O, computation, or allocation while holding a lock.

---

See also:
- [09 — Safety Specification](09_safety_spec.md) — the normative statement of what Tauraro's concurrency safety guarantees, and the honest remaining gaps
- [16 — Concurrency](../16_concurrency.md)
- [07 — Concurrency Guide](07_concurrency_guide.md) — models, primitives, decision matrix
- [03 — Channel Select](03_channel_select.md)
- [02 — Advanced Ownership](02_advanced_ownership.md)
- [19 — Compiler Errors](../19_compiler_errors.md) (Sendable errors use the `[T-*]` codes)
