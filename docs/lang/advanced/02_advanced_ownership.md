# Advanced — Advanced Ownership

> This is an advanced topic. Core Tauraro development does not require understanding this. See the [Advanced Docs Index](README.md).

---

## Overview

[Chapter 13](../13_memory_and_ownership.md) introduces Tauraro's ownership model. This doc goes deeper: how the compiler infers ownership automatically, when a pass is a move vs. a borrow, when to reach for `Shared[T]`, and how the explicit `move` syntax works.

---

## When You Need This

- You are getting [M-1] (use after move) errors and don't understand why
- You need to pass a value to multiple functions
- You are building data structures or concurrent systems that share mutable state
- You want to understand why your code compiles when you expected it not to

---

## How Ownership is Inferred Automatically

Every heap-allocated value has exactly one owner. The compiler tracks ownership through assignments and function calls.

### Rule 1: A binding transfer moves ownership

```python
mut a = make_data()    # a owns the data (say, a List)
mut b = a              # b now owns the data — a is no longer valid
print(len(a))          # M-1: a was moved into b
```

### Rule 2: Passing to a function is always a borrow

A call never moves its arguments - even a callee that stores the parameter in a
field or a collection only takes its own reference-counted reference; the
caller's variable stays valid.

```python
def consume(data: List[int]) -> void:
    print(len(data))

mut items = [1, 2, 3]
consume(items)          # a borrow for the duration of the call
print(len(items))       # OK
```

### Rule 3: Reading through a function is a borrow too

```python
def read_only(data: List[int]) -> int:
    return len(data)    # does not hold onto data

mut items = [1, 2, 3]
mut n = read_only(items)    # borrow — items still valid afterward
print(len(items))           # OK
```

### How the compiler decides: move vs. borrow

In default mode only a *binding transfer* moves: `mut b = a` for a `List`, `Dict`, `Set`, class or enum value,
and also the plain assignment form `b = a` for class and enum values. `str`, scalars and classes made only of
copyable fields are never moved. A callee that keeps its
parameter (stores it in a field/collection, or hands it to another thread) takes
its own reference, so no annotation is needed at the call site. Use `Shared[T]`
when several owners must outlive one another across threads.

Under `--strict` a by-value argument of a move type is **consumed** as well (Rust-style):
declare read-only parameters `ref T` and editing parameters `mut ref T`, and `clone()` when
you need the value both before and after a consuming call. The exact rules, the Copy table and
the default/strict comparison are in [Memory & Ownership](../13_memory_and_ownership.md#consuming-calls-under---strict).

---

## Syntax Reference

### Clone

```python
mut copy = original.clone()    # List / Dict: a new container — original is still valid
```

`.clone()` on a `List` or `Dict` allocates a new container. It is a shallow copy: nested collections and class
instances are shared with the original. A class has no automatic `clone()`; write one, or generate it with a
[macro](10_macros.md). Use it under `--strict` when you need to pass the same data to two consuming calls.

### Borrow annotation

```python
def read_only(data: ref List[int]) -> int:
    return len(data)
```

A `ref T` parameter is a *shared* borrow (read-only, checked by `[B-3]` under `--strict`); `mut ref T` is an exclusive one.

---

## Shared[T] — Reference-Counted Ownership

`Shared[T]` wraps a value in a reference-counted container. All copies of a `Shared[T]` point to the same underlying value. The value is freed when the last `Shared[T]` goes out of scope.

### When to use Shared[T]

- Multiple functions or data structures need to own the same value simultaneously
- You need to pass the same value across thread boundaries (see [06 — Sendable](06_sendable.md))
- The value has a non-trivial lifetime that does not fit a simple owner → callee flow

### Creating and using Shared[T]

```python
class Tally:
    pub items: List[int]

def main():
    mut t = Tally()
    t.items = [1, 2, 3]

    shared a = t
    shared b = a           # a second handle to the same object

    a.items.append(4)
    print(len(b.items))    # 4 — b sees the mutation
```

Fields are reached through the handle directly. `Shared[T].init(value)` also builds a handle; copy it with
`shared b = a` or `a.clone()`, because a plain `mut b = a` is treated as a move.

### Shared[T] and threads

`Shared[T]` can cross thread boundaries only when `T` is safe to *share*, and its reference count is updated
atomically. A `List` is not, so `Shared[List[int]]` is rejected (`[T-1]`). To let several threads mutate a list,
pass them the `Mutex` that guards it:

```python
def process(m: Mutex[List[int]]) -> void:
    with m.lock() as xs:
        xs.append(1)

async def main():
    mut m: Mutex[List[int]] = Mutex.init([1, 2, 3])

    task_group:
        spawn process(m)
        spawn process(m)
```

`Shared[T]` alone makes only the *reference count* thread-safe, not the inner value.

---

## Patterns

### Pattern: Share read-only data across threads

```python
# Configuration loaded once, read by many threads
async def main():
    mut config = Shared[Config].init(load_config())

    task_group:
        spawn worker_a(config)
        spawn worker_b(config)
        spawn worker_c(config)
```

### Pattern: Shared mutable state with Mutex

A `Mutex` handle can be passed to several threads directly:

```python
def increment(c: Mutex[int]) -> void:
    mut v = c.get()      # locks
    c.set(v + 1)         # stores and unlocks

async def main():
    mut counter: Mutex[int] = Mutex.init(0)

    task_group:
        spawn increment(counter)
        spawn increment(counter)
```

### Pattern: Passing ownership explicitly

```python
# A binding transfer makes the hand-off explicit:
def process(data: List[int]) -> int:
    return len(data)

mut items = [1, 2, 3]
mut raw_data = items        # items is moved into raw_data
mut n = process(raw_data)
# items is invalid after the transfer
```

### Pattern: Clone before passing to multiple consumers

```python
# --strict: by-value parameters consume their argument
def send_to_both(data: List[int]) -> void:
    mut copy = data.clone()
    consumer_a(data)      # data moved here
    consumer_b(copy)      # copy moved here
```

---

## Common Mistakes

**Assuming a call consumes (or never consumes) its argument.** In default mode, passing a value to a function, method, `append`, a field store or `Shared.init(...)` never invalidates the caller's variable: the receiver takes its own reference-counted reference, and only a binding transfer (`b = a`) moves. Under `--strict` the same calls *do* consume a by-value argument of a move type - write `ref T` parameters (or `.clone()` at the call site) when you need the variable afterwards.

```python
class Cache:
    pub data: List[int]

extend Cache:
    pub def set(self, data: List[int]) -> void:
        self.data = data    # the field takes its own reference; the caller's `data` stays valid
```

**Using a value after a binding transfer.**

```python
mut items = [1, 2, 3]
mut other = items
print(len(items))    # M-1: items was moved into other
```

```python
# --strict only: a consuming call
def take(xs: List[int]): print(len(xs))
mut items = [1, 2, 3]
take(items)
print(len(items))    # M-1 (--strict): moved into argument 1 of 'take'
```

**Reaching for clone() before understanding the ownership flow.** `clone()` allocates memory. Many apparent "need to clone" situations are actually "need to reorder the calls so the borrow doesn't conflict."

---

## Best Practices

- **Prefer ownership over borrowing for class fields.** A class that owns its data is simpler than one that borrows — no lifetime constraints to reason about.
- **Use `Shared[T]` for shared state; avoid raw shared mutable globals.** Raw global mutable state has no protection and causes data races in concurrent code.
- **Use `clone()` sparingly.** Each clone is a memory allocation. Measure before adding clones in hot paths.
- **Guard mutable state shared across threads with `Mutex[T]` or `RwLock[T]`.** `Shared[T]` alone is not a lock.
- **The compiler's move detection is conservative.** If it emits M-1, re-examine the data flow; the usual fix is a structural change (reorder calls, use Shared, or clone).

---

See also:
- [13 — Memory and Ownership](../13_memory_and_ownership.md)
- [16 — Concurrency](../16_concurrency.md)
- [01 — Lifetimes](01_lifetimes.md)
- [06 — Sendable](06_sendable.md)
- [Compiler Error M-1](../19_compiler_errors.md#m-1-use-after-move)
