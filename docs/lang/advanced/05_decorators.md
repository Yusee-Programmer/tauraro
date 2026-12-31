# Advanced — Decorators

> This is an advanced topic. Core Tauraro development does not require understanding this. See the [Advanced Docs Index](README.md).

---

## Overview

Decorators are compile-time annotations applied with the `@name` syntax. Built-in decorators instruct the compiler (and the C backend) to treat a declaration in a specific way. Custom decorators (`decorator def`) name a C attribute to put on a function. An unknown `@name` is an error (`[N-9]`).

All decorators are resolved and applied during the compilation phase — they have zero runtime overhead.

---

## When You Need This

- You want to give the compiler hints about inlining or hot path treatment for performance-critical code
- You are writing class methods and want to mark them as static methods
- You want a named shorthand for a C function attribute

---

## Syntax Reference

```python
@decorator_name
def function_name(...) -> ReturnType:
    ...

@decorator_name(argument)
def function_name(...) -> ReturnType:
    ...
```

Several decorators may be listed, one per line. They are annotations, not function calls, so
`@outer` / `@inner` does not wrap one function in another.

---

## Built-in Decorators

### @inline

Asks the C compiler to inline this function at every call site (C `always_inline`).

```python
@inline
def clamp(x: int, lo: int, hi: int) -> int:
    if x < lo: return lo
    if x > hi: return hi
    return x
```

**When to use:** Small functions called in tight, measured hot loops. Functions with 1–5 expressions.

**When NOT to use:**
- Functions containing `try/except` — prevents inlining
- Functions called from only one place — the C compiler already inlines these at `-O2`
- Large functions — code bloat hurts CPU instruction cache

---

### @noinline

Prevents the C compiler from inlining this function even when it would normally do so automatically.

```python
@noinline
def debug_dump(x: int) -> void:
    print(f"debug: x = {x}")
    # ... more diagnostic output
```

**When to use:**
- Debug or diagnostic functions that should stay as distinct call frames (visible in stack traces)
- Functions you are profiling and need to appear as a separate entry in the profile
- Very large functions you want to guarantee are never duplicated

---

### @hot

Marks a function as performance-critical (emits the C `hot` attribute).

```python
@hot
def process_packet(buf: Pointer[char], n: int) -> int:
    # inner loop for packet parsing
    mut i = 0
    while i < n:
        # ... 
        i = i + 1
    return i
```

**When to use:** Functions that appear in measured hot paths. The effect is whatever your C compiler does with `hot` (typically more aggressive optimization of that function).

---

### @staticmethod

Marks a method as a static class method — it has no `self` parameter and is called on the class name, not an instance.

```python
class MathUtils:
    pass

extend MathUtils:
    @staticmethod
    pub def gcd(a: int, b: int) -> int:
        mut x = a
        mut y = b
        while y != 0:
            mut t = y
            y = x % y
            x = t
        return x

mut g = MathUtils.gcd(48, 18)    # called on class, not instance
```

Note: A method without a `self` parameter is automatically treated as a static method. `@staticmethod` is the explicit form — use it when you want to be clear about intent.

---

### @property

`@property` is accepted by the parser but **has no effect today**: the method must still be called
with `()`, and reading it as a field is `[E-7]`.

```python
class Circle:
    pub radius: float

extend Circle:
    pub def area(self) -> float:
        return 3.14159265 * self.radius * self.radius

def main():
    mut c = Circle()
    c.radius = 5.0
    print(c.area())
```

---

### @value_type

Applied to a **class** (not a function). Makes the class a **stack value type** —
like a C struct or Rust's `Copy` types (`&str`, `Point`, `NaiveDate`). Instead of
the default *reference* semantics (heap-allocated, reference-counted, shared by
pointer), a `@value_type` class is:

- **stack-allocated** — constructing one allocates nothing on the heap;
- **passed and returned by value** — a struct copy, no refcount traffic;
- **stored inline in collections** — `List[Point]` packs the structs in one
  buffer (like Rust's `Vec<Point>`), not an array of pointers;
- **has no destructor** — `__del__` on a value type is `[D-1]`.

```python
@value_type
pub class Point:
    pub x: int
    pub y: int

@value_type
pub class StrView:          # the stdlib zero-copy string view
    pub data: Pointer[char]  # borrowed
    pub len:  int
```

**When to use it.** A small, immutable, *value-semantics* type that is
constructed or copied frequently — points, colors, dates/times, ranges, borrowed
views:
each `StrView` substring view avoids heap-allocating a struct.

**Rules to follow (the compiler does not check the first):**

- **Prefer POD fields.** Use primitives (`int`/`float`/`bool`/`char`), `Pointer[T]`
  or other `@value_type`s. The compiler releases owned `str`/class fields of value
  types in some shapes, but not all: copies and collections of value types with
  `str` or `List` fields can still **leak**, and the compiler does not reject them.
- **Treat it as immutable.** Methods receive `self` **by value**, so mutating
  `self.field` inside a method does **not** persist to the caller's copy. Model
  changes as methods that *return a new value* (`def with_x(self, x) -> Point`),
  not in-place mutation.
- **Value semantics on assignment.** `b = a` copies the struct; later changes to
  one do not affect the other. That's correct for points/dates/views, but wrong
  for anything you intend to share and mutate through aliases.

**Mutating methods are supported.** A method that writes `self.field` is given a
*pointer* `self` automatically and the call passes the receiver by reference, so
the write persists (the compiler detects self-mutation and rewires both sides):

```python
@value_type
pub class Counter:
    pub count: int

extend Counter:
    pub def bump(self):
        self.count = self.count + 1   # persists to the caller's value

mut c = Counter()
c.bump()                              # c.count is now 1
```

Note the value-semantics caveat still applies on **assignment/copy**: `b = a`
copies, so `b.bump()` does not affect `a`.

**Generic value types** (`Box[T]`) are supported — `List[Box[int]]` stores the
boxes inline. Use an explicit annotation at the binding site
(`mut b: Box[int] = Box[int].of(42)`), since bare inference can't yet substitute
the receiver's type args.

**Value types in `Dict`/`Map` values and `Set` elements** are supported and stored
**inline** — `Dict[str, Point]` and `Set[Point]` keep the structs in the table
itself (no per-entry boxing), like Rust's `HashMap<K, V>` / `HashSet<T>`:

```python
mut d: Dict[str, Point] = Dict[str, Point].init()
d.set("origin", Point())
mut p: Point = d.get("origin")        # returns a copy, by value

mut seen: Set[Point] = Set[Point].init()
seen.add(Point())                     # hashed by raw bytes, compared with memcmp
```

Restrictions: the value/element must be a **non-generic** value type, and dict
keys must be `str` or `int`. Set membership uses byte-wise equality, so it's exact
for POD value types (which is all a value type may contain).

**Not yet supported (avoid for now):** *generic* value types as a `Dict`/`Map`
value or `Set` element (e.g. `Dict[str, Box[int]]`). Reference (default) classes
have none of these limits.

**Best practice.** Default to a normal (reference) class. Reach for
`@value_type` only for a small, immutable, copy-friendly type on a measured hot
path — that's where it turns ARC's refcount traffic and per-instance heap
allocation into free stack copies.

---

## Bare-metal decorators

A family of decorators exists for **freestanding / bare-metal** builds (`--freestanding`). They let you write firmware — the boot entry, the allocator, the output sink, interrupt handlers — as plain Tauraro functions, and the compiler generates all the startup/linker glue:

| Decorator | Purpose |
|---|---|
| `@entry` | The boot entry — the compiler emits the reset trampoline + `.isr_vector` table |
| `@allocator` / `@free` / `@realloc` / `@calloc` | Wire the runtime's pluggable allocator to your functions |
| `@output` | Route `print()` (`_TR_WRITE`) to your byte sink (e.g. a UART) |
| `@section("name")` | `__attribute__((section("name")))` — place a symbol in a linker section |
| `@naked` | `__attribute__((naked))` — no prologue/epilogue (expert / inline-asm) |
| `@interrupt` | `__attribute__((interrupt))` — an interrupt service routine |
| `@used` | `__attribute__((used))` — keep a symbol the linker would drop |

These are covered in full — with a complete firmware example — in **[11 — Bare-Metal & Freestanding](11_bare_metal.md)**. Note `@interrupt`/`@naked` are target-specific and do not compile on hosted x86.

---

## Custom Decorators

Custom decorators name a C attribute for the generated function. They are declared with `decorator def` and must return a `str` naming a C compiler attribute:

```python
decorator def hot_fn() -> str:
    return "hot"

@hot_fn
def compute_sum(n: int) -> int:
    mut s = 0
    mut i = 0
    while i < n:
        s = s + i
        i = i + 1
    return s
```

The compiler reads the return value (`"hot"`) and emits `__attribute__((hot))` on the generated C function. This is equivalent to writing `@hot` directly, but lets you define reusable decorator names in Tauraro code.

### How it works

1. `decorator def name() -> str:` declares a decorator.
2. The body must be a single `return "attribute_string"` statement.
3. `@name` applied to a `def` inserts `__attribute__((attribute_string))` on the generated C function.

### Custom decorator with a C attribute string

```python
decorator def fast() -> str:
    return "optimize(\"O3\",\"unroll-loops\")"

@fast
def inner_loop(data: Pointer[int], n: int) -> void:
    mut i = 0
    while i < n:
        # ...
        i = i + 1
```

### Limitation

Custom decorators in Tauraro are C attribute injectors — they do not wrap function bodies or intercept calls at runtime. For runtime wrapping behavior (logging, retry, timing), write a higher-order function and call it explicitly rather than using a decorator. To generate code from a declaration, use a [macro](10_macros.md).

---

## Examples

### Combining built-in decorators on a class method

```python
class Vec3:
    pub x: float
    pub y: float
    pub z: float

extend Vec3:
    @inline
    pub def dot(self, other: Vec3) -> float:
        return self.x * other.x + self.y * other.y + self.z * other.z

    pub def length_sq(self) -> float:
        return self.dot(self)

    @hot
    pub def normalize(self) -> Vec3:
        mut len_sq = self.length_sq()
        if len_sq == 0.0: return self
        mut inv = 1.0 / (len_sq ** 0.5 as float)
        mut v = Vec3()
        v.x = self.x * inv
        v.y = self.y * inv
        v.z = self.z * inv
        return v
```

---

## Common Mistakes

**Applying `@inline` to everything.** Over-inlining bloats code and hurts I-cache performance. Use `@inline` only on small, hot functions identified by profiling.

**Reading a `@property` method as a field.** It has no effect yet; call the method.

**Expecting custom decorators to run at runtime.** A custom decorator only adds a C attribute. It cannot run code, depend on runtime values, or wrap the call.

---

## Best Practices

- **Use built-in decorators by measurement, not intuition.** Profile first, then apply `@inline` or `@hot` to the proven hot path.
- **Document custom decorators.** A doc comment on the `decorator` declaration saying which attribute it adds, and why, helps readers.

---

See also:
- [05 — Functions](../05_functions.md)
- [08 — Classes](../08_classes.md)
- [20 — Advanced Patterns](../20_advanced_patterns.md) (for `@inline` guidance)
