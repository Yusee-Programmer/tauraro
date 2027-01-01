# 04 — Control Flow

---

## Indentation-Based Scoping

### When to use
Always — indentation is mandatory in Tauraro. It is not a style choice; it defines block scope.
Every block-opening construct (`if`, `elif`, `else`, `while`, `for`, `match`, `case`, `def`,
`class`, `extend`, `with`, `unsafe`) requires an indented body.

### How it works

Tauraro uses **significant whitespace** — indentation defines block scope. The rule: indent
further to open a new block (4 spaces by convention). All lines in the block must share the same
indentation.

```python
if x > 0:
    print("positive")   # inside the if block
    y = x * 2           # still inside
print("always runs")    # outside the if block
```

**Why significant whitespace?** It eliminates mismatched braces and inconsistent formatting.
The indentation you see is the indentation the compiler sees — no hidden block structure.

**Compiler rule:** Inconsistent indentation (a line that lines up with no enclosing block) is a
**parse error**, not a warning. The error message will indicate the offending line number.

### Common Mistakes

```python
if x > 0:
print("positive")    # ERROR: expected indented block
```

```python
if x > 0:
    print("positive")
  y = x * 2          # ERROR: de-indentation does not match any outer block
```

### Best Practices

- Configure your editor to insert 4 spaces for the Tab key.
- Do not mix tabs and spaces. The compiler counts a tab as 4 columns and rejects only lines that
  end up misaligned.

---

## Conditionals

### `if` / `elif` / `else`

#### When to use
Use `if`/`elif`/`else` for branching on boolean conditions. For branching on a discrete set of
values or enum variants, prefer `match` — it is more exhaustive and compiles more efficiently.

#### How it works

```python
score = 85

if score >= 90:
    print("A")
elif score >= 80:
    print("B")
elif score >= 70:
    print("C")
else:
    print("F")
```

- `if` is always required
- `elif` is optional and can appear multiple times
- `else` is optional and must be last

Branches are evaluated top to bottom. The first matching condition executes and the rest are
skipped.

#### Common Mistakes

```python
# Forgetting that conditions are evaluated top-down:
if score >= 70:     # matches 70, 80, 90 — the elif below never runs!
    print("C")
elif score >= 80:
    print("B")
```

Order matters. More specific (higher) conditions must come first.

#### Best Practices

- Put the most likely condition first to help branch prediction.
- If the branches are equally likely, sort from most specific (narrowest range) to least
  specific.
- When there are more than 4 or 5 discrete values, use `match` instead.

---

### Inline (Single-Statement) `if`

#### When to use
Use inline `if` only for very short guards (early returns, assignments, assertions) where the
intent is obvious at a glance. Never use inline `if` for multi-step logic.

**Important:** The inline form only works when the block contains **exactly one statement**. Do
not chain inline `if` with `elif` or `else` on the same line — this is a known parser
limitation. Use the indented multi-line form instead.

#### How it works

```python
if x < 0: x = 0
if flag: return
if n == 0: raise("division by zero")
```

#### Common Mistakes

```python
# Parser limitation: inline if followed by elif on same line FAILS
if x > 0: print("pos") elif x < 0: print("neg")   # PARSE ERROR

# Use multi-line form:
if x > 0:
    print("pos")
elif x < 0:
    print("neg")
```

#### Best Practices

- Use inline `if` only for guard clauses at the top of a function body.
- Avoid inline `if` in the middle of complex logic — use the multi-line form.

---

### Ternary Expression

#### When to use
Use the ternary expression when you need to choose between two values inline, without a full
`if`/`else` block. Both branches must produce the same type.

#### How it works

```python
label   = "pass" if score >= 60 else "fail"
sign    = 1 if x > 0 else -1
abs_val = x if x >= 0 else -x
```

The syntax is: `value_if_true if condition else value_if_false`.

**Compiler rule:** If the two branches produce incompatible types, the compiler reports `[E-5]`
(`int` and `float` are compatible: the result is a `float`).

#### Common Mistakes

```python
# Type mismatch in branches:
result = "ok" if success else 0    # ERROR: branches have types str and int
result = "ok" if success else "error"   # CORRECT
```

#### Best Practices

- Keep ternary expressions short — if either branch needs parentheses or is more than a few
  tokens, use a full `if`/`else` block.
- Do not nest ternary expressions. Use `if`/`elif`/`else` instead.

---

### Compound Conditions

```python
# Range check
if x >= 0 and x < 100:
    process(x)

# Privileged check
if role == "admin" or role == "root":
    allow_access()

# Null-safe pattern (short-circuit prevents null dereference)
if ptr != none and ptr.value > 0:
    use(ptr)

# Negation
if not valid:
    raise("invalid input")
```

---

## `while` Loops

### When to use
Use `while` when the number of iterations is not known in advance: reading until EOF, retrying
on failure, processing a queue until empty, running a game or event loop indefinitely.

### How it works

```python
mut i = 0
while i < 10:
    print(f"  i = {i}")
    i = i + 1
```

**Infinite Loops**

```python
while true:
    mut cmd = read_command()
    if cmd == "quit": break
    execute(cmd)
```

**`break` and `continue`**

```python
mut n = 0
while n < 20:
    n = n + 1
    if n % 2 == 0: continue    # skip even numbers (jump to condition check)
    if n > 15: break           # stop at 15
    print(n)                   # prints: 1 3 5 7 9 11 13 15
```

- `break` exits the innermost loop immediately
- `continue` skips to the next iteration of the innermost loop
- Both work for `while` and `for` loops

**Breaking out of nested loops:**

`break` and `continue` affect only the innermost enclosing loop. There is no labeled break.
Use a flag variable to break out of nested loops:

```python
mut found = false
mut i = 0
while i < rows and not found:
    mut j = 0
    while j < cols and not found:
        if grid[i * cols + j] == target:
            found = true
        j = j + 1
    i = i + 1
```

### Common Mistakes

```python
# Forgetting to advance the loop variable — infinite loop:
mut i = 0
while i < 10:
    print(i)
    # BUG: i is never incremented

# Condition uses assignment instead of comparison (syntax error in Tauraro, unlike C):
while n = read():    # ERROR: assignment is not a boolean expression
while n != 0:        # CORRECT
```

### Best Practices

- Always verify the loop termination condition is reachable before writing the loop body.
- For event loops and retry loops, prefer `loop:` (an infinite loop that exits only via `break`)
  over `while true:` — it states the intent directly.
- Use `while not done:` idiom for queue-draining loops rather than manually managing an index.
- A loop can also **produce a value** via `break <value>` (and a `while … else:` clause) — see
  [Block Expressions](#block-expressions-do--if--match--loop--while-as-values).

---

## `for` Loops

### When to use
Use `for` for:
- Counting over a range of integers (`range`)
- Iterating over all elements of a list
- Iterating with an index via `enumerate`

Use `while` when the iteration is not linear or when the loop body itself determines whether to
continue.

### How it works

**Ranging Over Integers:**

```python
for i in range(10):         # 0, 1, 2, ..., 9
    print(i)

for i in range(1, 6):       # 1, 2, 3, 4, 5
    print(i)

for i in range(0, 10, 2):   # 0, 2, 4, 6, 8
    print(i)

for i in range(10, 0, -1):  # 10, 9, 8, ..., 1 (countdown)
    print(i)
```

`range(n)` → `range(0, n, 1)`
`range(start, stop)` → `range(start, stop, 1)`
`range(start, stop, step)` → from `start` up to (but not including) `stop`, stepping by `step`

`range` compiles to a direct loop variable — zero allocation, maximum speed.

**Iterating Over a List:**

```python
names = ["Alice", "Bob", "Charlie"]
for name in names:
    print(f"  Hello, {name}!")

scores = [90, 85, 72, 61, 95]
for score in scores:
    if score >= 90: print("A")
    elif score >= 80: print("B")
    else: print("other")
```

List iteration compiles to a direct index loop with no allocation and no iterator object
overhead.

**Iterating with `enumerate`:**

```python
items = ["a", "b", "c"]
for i, v in enumerate(items):
    print(f"  [{i}] = {v}")
```

`enumerate()` provides a zero-based index alongside each element.

**Range with `..` syntax:**

```python
for i in 0..10:    # 0, 1, 2, ..., 9
    print(i)
```

`0..10` is equivalent to `range(0, 10)`.

### When to Use `for` vs `while`

| Scenario | Prefer |
|----------|--------|
| Fixed range of integers | `for i in range(n):` |
| Iterate all elements of a list | `for x in items:` |
| Loop until a condition changes | `while condition:` |
| Complex multi-step state in loop | `while` with explicit variables |
| Retry / event / input loops | `while true:` + `break` |
| Enumerate with index | `for i, x in enumerate(items):` |

### Common Mistakes

```python
# Modifying a list while iterating over it:
for i in range(len(items)):
    if condition(items[i]):
        items.remove(i)       # BUG: skips elements after removal (remove takes an index)

# Correct: iterate a copy or collect indices first
for i in range(len(items) - 1, -1, -1):    # iterate backwards
    if condition(items[i]):
        items.remove(i)
```

```python
# Using range(len(items)) instead of iterating directly:
for i in range(len(items)):
    print(items[i])    # verbose — prefer:

for item in items:
    print(item)        # cleaner
```

### Best Practices

- Prefer `for x in items:` over `for i in range(len(items)):` when you do not need the index.
- Use `enumerate` when you need both the index and the element.
- Use `range` with a step for stride patterns (every nth element, countdown).
- Never modify the list you are iterating — collect changes and apply them after the loop.

---

## List Comprehensions

### When to use
Use list comprehensions to build a new list by transforming or filtering an existing one. They
are a concise alternative to a `for` loop that appends to a list.

### How it works

**Transform (map):**
```python
items = [1, 2, 3, 4, 5]
doubled = [x * 2 for x in items]       # [2, 4, 6, 8, 10]
strs    = [f"item {x}" for x in items] # ["item 1", "item 2", ...]
```

**Filter:**
```python
positives = [x for x in items if x > 0]
evens     = [x for x in items if x % 2 == 0]
```

**Transform and filter:**
```python
large_doubled = [x * 2 for x in items if x > 2]   # [6, 8, 10]
```

### Common Mistakes

```python
# A conditional expression inside a comprehension must be parenthesized:
# [x if x > 0 else -x for x in items]      # parse error
[(x if x > 0 else -x) for x in items]      # CORRECT
```

### Best Practices

- Keep comprehensions to a single transformation and/or a single filter condition. When the
  logic is more complex, use a `for` loop with explicit `append`.
- Do not nest comprehensions — nested comprehensions are hard to read and debug.

---

## Pattern Matching with `match`

### When to use
Use `match` as the primary way to dispatch on enum variants and discrete values.
Prefer `match` over a chain of `if`/`elif` whenever you are testing the same variable against
multiple specific values. It compiles to a direct switch on the tag integer — the most efficient
possible dispatch.

### How it works

**Basic Value Matching:**

```python
code = 200

match code:
    case 200: print("OK")
    case 201: print("Created")
    case 400: print("Bad Request")
    case 404: print("Not Found")
    case 500: print("Server Error")
    case _:   print(f"Unknown: {code}")
```

`case _:` is the wildcard arm — it matches anything not covered by earlier cases.

**Matching Enum Variants with Destructuring:**

This is the most powerful use of `match`. Each arm can destructure the data fields from an
enum variant:

```python
enum Shape:
    Circle(radius: int)
    Rect(width: int, height: int)
    Triangle(base: int, height: int)
    Point

def area(s: Shape) -> int:
    match s:
        case Shape.Circle(r):
            return r * r * 3
        case Shape.Rect(w, h):
            return w * h
        case Shape.Triangle(b, h):
            return b * h / 2
        case Shape.Point:
            return 0
        case _:
            return 0
```

The destructuring names (`r`, `w`, `h`, etc.) are bound as local immutable variables in the
arm body.

**Binding Patterns:**

```python
match maybe_val:
    case MaybeInt.Some(v):
        print(f"got: {v}")
    case MaybeInt.Nothing:
        print("nothing")
```

**Wildcard in Nested Position:**

Use `_` inside a variant pattern to ignore specific fields:

```python
match shape:
    case Shape.Rect(w, _):    # match any Rect, bind width, ignore height
        print(f"width = {w}")
    case _:
        pass
```

**Or-Patterns:**

Use `|` in a case to match multiple values with the same arm:

```python
match direction:
    case Direction.North | Direction.South:
        print("vertical")
    case Direction.East | Direction.West:
        print("horizontal")
```

**Guard Expressions:**

Add a boolean condition to a case arm with `if`:

```python
match value:
    case Shape.Circle(r) if r > 100:
        print("large circle")
    case Shape.Circle(r):
        print(f"small circle, radius {r}")
    case _:
        pass
```

### `pass` — Explicit No-Op

When a match arm or block needs to be empty, use `pass`:

```python
match event:
    case Event.KeyPress(k): handle_key(k)
    case Event.MouseMove:   pass     # ignore mouse moves
    case Event.Quit:        Process.exit(0)   # from std.sys.process import Process
```

`pass` compiles to nothing in C. It is purely a syntax marker for intentionally empty blocks.

### Exhaustiveness

A `match` on an `enum`, `Option` or `Result` must cover every variant or have a wildcard arm,
otherwise it is `[E-1] Non-exhaustive match`. A `match` *statement* over an `int`, `str`,
`float` or `bool` value may simply match nothing, so add `case _:` there when that matters:

```python
match direction:
    case Direction.North: go_north()
    case Direction.South: go_south()
    case _: pass   # East, West and any future variants; without this line: [E-1]
```

### Common Mistakes

```python
# Accessing variant fields outside match:
if s is Status.Failed:
    print(s.code)    # ERROR: use match to destructure

# Omitting case _: when not all variants are covered:
match status:
    case Status.Ok: handle_ok()
    # ERROR [E-1]: Status.Pending and Status.Failed are missing
```

```python
# Guard expression does not replace the variant test — both are required:
match shape:
    case _ if area(shape) > 100:    # valid but defeats the purpose of match
        print("large")
```

### Best Practices

- When you handle every variant of an enum, leave `case _:` out: adding a variant later then
  produces an `[E-1]` error at each `match` that has to be updated.
- Use guard expressions sparingly — they are most useful when the variant alone does not carry
  enough information for the decision.
- For enums with many variants, `match` is faster than an equivalent `if`/`elif` chain because
  it compiles to a switch statement.

---

## Block Expressions (`do` / `if` / `match` / `loop` / `while` as values)

Every control-flow block can be used as an **expression** — it produces a value you can
assign, return, or pass as an argument. This removes the "declare-then-assign-in-each-branch"
boilerplate common in C/Java/Python.

```python
# Instead of:
mut grade = ""
if score >= 90: grade = "A"
elif score >= 80: grade = "B"
else: grade = "C"

# Write:
mut grade = if score >= 90:
    "A"
elif score >= 80:
    "B"
else:
    "C"
```

### When to use

- Initialising a variable whose value depends on a condition, a match, or a computed loop.
- Returning a computed value directly (`return if …` / `return match …`).
- Replacing a temporary mutable accumulator that exists only to be assigned in branches.

### How it works

The **last bare expression** of a block is its value. Each form lowers to a zero-cost inline
block (a GCC statement-expression) — there is no function call, no allocation, no overhead
versus writing the statements by hand.

**`do:` — a block that yields its last expression.** Use it to run several statements where
only an expression is allowed:

```python
mut total = do:
    mut s = 0
    for x in items:
        s = s + x
    s                      # value of the do-block
```

**`if` / `elif` / `else` as a value.** `else` is required (every path must produce a value):

```python
mut label = if n % 2 == 0: "even" else: "odd"
```

**`match` as a value.** Each arm's last expression is its result:

```python
mut name = match color:
    case Color.Red:   "red"
    case Color.Green: "green"
    case _:           "other"
```

**`loop:` and `while` with `break <value>`.** `loop:` is an infinite loop whose value comes
from `break v`; a `while` expression takes its value from `break v`, or from an `else:` block
on normal exit (when the condition becomes false):

```python
mut first_big = loop:
    n = n + 1
    if n * n > 1000:
        break n              # the loop's value

mut found = while i < len:
    if items.get(i) == target:
        break i              # break path value
    i = i + 1
else:
    -1                       # normal-exit (not-found) value
```

`loop:` is also a plain statement (an infinite loop) when you don't use its value; a bare
`break` (no value) just exits, exactly as in a `while`/`for` loop.

**They capture their surroundings.** A block expression reads (and a `do:` may compute from)
any variable in scope — it is inline code, not a closure:

```python
mut limit = 10
mut acc = do:
    mut t = 0
    for j in range(limit):    # reads outer `limit`
        t = t + j
    t
```

### Paren-nesting

Block expressions can appear inside `( … )` (e.g. as an operand or argument). Put the closing
parenthesis on its **own dedented line** so the block's body stays indentation-delimited:

```python
mut msg = "result=" + (match code:
    case 0: "ok"
    case _: "err"
)
```

### Common Mistakes

```python
# Missing else in a value-position if — there is no value on the false path:
mut x = if c: 1            # WRONG (as an expression)
mut x = if c: 1 else: 0    # OK

# Closing paren on the last arm's line instead of a dedented line:
mut v = (match n:
    case 0: "a"
    case _: "b")           # WRONG — put ) on its own dedented line
```

### Best Practices

- Reach for a block expression when a value **depends on** control flow; keep plain statements
  for side-effecting flow.
- Prefer `do:` over a throwaway `mut` accumulator that exists only to be assigned in branches.
- Keep branches short — if a branch needs many statements, a named helper function is clearer.
- For exhaustive enum results, omit `case _:` so the compiler's `[E-1]` exhaustiveness check
  catches a forgotten variant; for open/int/str subjects, always provide `case _:`.

---

## Scoping and Variable Lifetime

### When to use
Variable lifetime follows block scope automatically. You do not need to manage it explicitly
in most cases — the compiler inserts `free()` at the end of the block where an `Own` variable
was declared.

### How it works

Variables declared inside a block exist only in that block:

```python
mut x = 10
if true:
    mut y = 20      # y declared inside the if block
    print(x + y)    # OK: x is in outer scope
# y is out of scope here — free() injected if y was Own
print(x)            # OK
print(y)            # ERROR: 'y' is not in scope
```

**Ownership implication:** When an `Own` variable goes out of scope, the compiler injects a
`free()` call at the end of that block. See [Memory & Ownership](13_memory_and_ownership.md)
for details.

### Variable Shadowing

Declaring a new variable with the same name in an inner scope creates a new binding:

```python
mut x = 10
if true:
    x = 20          # reassigns the outer x (an error, [M-8], if x were immutable)
if true:
    mut x = 30      # a new x that shadows the outer one inside this block
    print(x)        # 30
print(x)            # 20
mut x = 40          # ERROR [N-2]: re-declaring a name in the same scope
```

In Tauraro, re-declaring with `mut` in the **same scope** is an error; an inner block may
declare its own variable of the same name. Assigning without `mut` in an inner block updates the
outer variable, which works only if it is `mut`.

### Common Mistakes

```python
# Declaring a variable inside an if and using it after:
if condition:
    result = compute()
print(result)    # ERROR: 'result' not in scope here

# Fix: declare before the if
mut result = 0
if condition:
    result = compute()
print(result)    # OK
```

### Best Practices

- Declare variables as close to their first use as possible. Narrow scope = fewer bugs.
- When a variable needs to be set inside a branch and used outside, declare it with `mut` in
  the outer scope before the branch.

---

## The `with` Statement

### When to use
Use `with` for any resource that needs deterministic cleanup: file handles, locks, network
connections, database transactions. A class that implements `__enter__` and `__exit__` gets the
context-manager protocol. A class without them can still be used: the alias is then an ordinary
local that is released at the end of the block (running `__del__` if the class has one).

### How it works

```python
with Resource.init("path") as res:
    res.do_something()
# __exit__ is called automatically here, even if an exception was raised
```

For a class with `__exit__`, `with X as alias:` means:
1. Evaluate `X` (a variable or field is used in place; anything else is held in a temporary)
2. Call `X.__enter__()` (if the class has it) and bind the result to `alias`
3. Run the body inside a `try`
4. In its `finally`, call `X.__exit__()` — it runs when the body ends, `return`s, `break`s,
   `continue`s, raises, or leaves through `?`. Its parameters (if any, up to three `str`) receive
   empty strings, and its return value is ignored: it cannot suppress the error.

`with a as x, b as y:` is `with a as x:` around `with b as y:`, so `b` is exited first.

```python
from std.io.file import File

with File.init("data.txt", "r") as f:
    content = f.read()
    process(content)
# f is released here; File's __del__ closes it
```

### Common Mistakes

```python
# Without 'with', the file stays open until 'f' is released (end of its scope):
f = File.init("data.txt", "r")
content = f.read()
process(content)

# 'with' makes the lifetime explicit and short:
with File.init("data.txt", "r") as g:
    process(g.read())
```

### Best Practices

- Always use `with` for file I/O, locks, and any resource with a corresponding `close()` or
  `release()`.
- Implement `__enter__` and `__exit__` on your own resource classes to make them composable
  with `with`.
- See [21 — Operator Overloading](21_operator_overloading.md) for how to implement the context
  manager protocol.

---

## Complete Examples

### FizzBuzz

```python
def fizzbuzz(n: int) -> void:
    mut i = 1
    while i <= n:
        if i % 15 == 0:     print("FizzBuzz")
        elif i % 3 == 0:    print("Fizz")
        elif i % 5 == 0:    print("Buzz")
        else:               print(f"{i}")
        i = i + 1
```

### Binary Search

```python
def binary_search(arr: List[int], target: int) -> int:
    mut lo = 0
    mut hi = len(arr) - 1
    while lo <= hi:
        mut mid = (lo + hi) / 2
        if arr[mid] == target:   return mid
        elif arr[mid] < target:  lo = mid + 1
        else:                    hi = mid - 1
    return -1
```

### Collatz Sequence

```python
def collatz_length(n: int) -> int:
    mut steps = 0
    mut x = n
    while x != 1:
        if x % 2 == 0: x = x / 2
        else:          x = x * 3 + 1
        steps = steps + 1
    return steps
```

### Enum Dispatch with `match`

```python
from std.sys.process import Process

enum Command:
    Quit
    Move(dx: int, dy: int)
    Print(text: str)

def run(cmd: Command) -> void:
    match cmd:
        case Command.Quit:
            Process.exit(0)
        case Command.Move(dx, dy):
            player.x += dx
            player.y += dy
        case Command.Print(text):
            print(text)
        case _:
            pass
```

---

Next: [Functions →](05_functions.md)
