# 15 — Modules

---

## What Is a Module

A **module** is a `.tr` source file. Every file is a module. Modules have:
- A name derived from their file path
- A public/private boundary enforced by `pub`
- An import system for referencing other modules

There are no explicit module declarations, no separate header files, no build manifests. The file system is the module system.

**When to use modules:**
- Any time you split code across multiple `.tr` files, you're working with modules
- Every non-trivial project uses at least 2 modules — your `main.tr` and at least one helper
- Standard library modules (`std.core.vec`, `std.sys.fs`, etc.) are imported like any other module

---

## Module Naming

A module's name is its file path relative to the project root, with path separators replaced by `.` and no `.tr` extension:

| File path | Module name | Import statement |
|-----------|-------------|-----------------|
| `utils.tr` | `utils` | `import utils` |
| `math/geometry.tr` | `math.geometry` | `import math.geometry` |
| `math/geometry/mod.tr` | `math.geometry` | `import math.geometry` |
| `std/vec.tr` | `std.vec` | `import std.vec` |
| `core/string.tr` | `core.string` | `import core.string` |

The `mod.tr` form: a directory with a `mod.tr` file inside. This lets you split a large module across sub-files while exposing a single import path.

**Best practice:** Use `mod.tr` when a module grows beyond ~300 lines. Break it into sub-files inside a directory, and re-export the public API from `mod.tr` using `from ... import`.

---

## Importing Modules

### When to Use Each Import Style

| Style | When to use |
|-------|-------------|
| `from mod import name` | Using specific names from a module (preferred: it documents the dependency) |
| `from mod import *` | Bringing in *all* of a module's public names |
| `import mod` | Same effect as `from mod import *` |
| `from mod import name as alias` | Calling an imported function or constructor under another name |

**There are no module namespaces.** The program is built as one unit: once a module is imported
(by any of these forms), its `pub` names are visible **unqualified**. `module.symbol` access does
not work (`[N-3]`, which names the fix: `from mod import fn`), and all modules' `pub` names share one
namespace. Two of your modules declaring a `pub def` with the same name is an error (`[N-13]`), as is
`from`-importing one name from two modules.

### `import`

```python
import math.geometry

def main():
    mut area = circle_area(5.0)     # unqualified
    print(f"area = {area}")
```

**Common mistake:** writing the module prefix, as in Python:
```python
import math.geometry
mut area = math.geometry.circle_area(5.0)  # ERROR [N-3]: name 'math' is not defined
```

### `import ... as`

`import math.geometry as geo` is accepted, but `geo` is not usable as a prefix (`geo.circle_area`
is `[N-3]`). Use the unqualified name.

### `from ... import` (selective import)

```python
from math.geometry import circle_area, rect_area
from core.string import to_upper, to_lower

def main():
    mut a = circle_area(5.0)
    mut u = to_upper("hello")
```

**How it works:** `from ... import` checks that each listed name exists in the module and is `pub`
(`[N-7]` / `[V-1]`). It does not hide the module's other `pub` names.

**Common mistake — collision:**
```python
from math.vec import Vec2
from graphics.vec import Vec2   # not diagnosed at the import
```
**Fix:** give `pub` names that are unique across the program. The compiler does not currently
report two modules that export the same public name: one definition is silently used (functions)
or the build fails later with `[C-1]` (types). `as` does not separate them. (Private names are
per-file and can repeat freely.)

### `from ... import *` (wildcard import)

```python
from math.geometry import *
from core.string import *

def main():
    mut a = circle_area(5.0)     # every public name of the module is in scope
    mut u = to_upper("hello")
```

**How it works:** `*` brings in **all** of the module's public (`pub`) declarations — functions,
classes, enums, constants — without listing them. Private (non-`pub`) names are never imported. Works
with dotted paths (`from a.b.c import *`) and alongside other imports on separate lines. The
collision caveat above applies.

**When to prefer it:** pulling in a module whose whole surface you use (a prelude, a math library). For
1–3 names, an explicit `from mod import a, b` reads better and documents the dependency.

### `from ... import ... as` (aliased selective import)

```python
from math.geometry import circle_area as area
from core.string import to_upper as upper_case

def main():
    print(area(5.0))
    print(upper_case("hello"))
```

The alias applies only where the name is **called** (`area(5.0)`, `Alias()`). Using it as a value
(`mut f = area`) is `[N-3]`.

---

## Module Resolution

### How the Compiler Finds Modules

When the compiler encounters `import foo.bar`, it tries these patterns inside each search path:

1. `<search_path>/foo/bar/mod.tr`
2. `<search_path>/foo/bar.tr`
3. `<search_path>/foo/bar/src/bar.tr` (taupkg package layout)

The first match wins.

**Search paths checked (in order):**

| Priority | Path | Notes |
|----------|------|-------|
| 1 | `.`, `tauraro/`, `..`, `../..`, `std/` | Relative to the current working directory |
| 2 | `<compiler_bin>/` | Compiler installation root |
| 3 | `<compiler_bin>/std/` | Built-in standard library |
| 4 | `<compiler_bin>/packages/`, `packages/sites/` | Globally installed third-party packages |
| 5 | `packages/`, `packages/sites/` | Project-local packages (CWD-relative) |
| 6 | `TAURARO_PATH` entries | User-specified extra paths (see below) |
| 7 | Directory of the entry `.tr` file | Lets a project import its own siblings |
| 8 | Its parent and grandparent | Entry file in `src/` or `src/cmd/` |

Because the standard library comes before the entry file's directory, a project module with the
same path as a std module is **shadowed** when you compile from another directory: avoid names such
as `config`, `math` (as a `mod.tr` hub), `log`, `test` or `version` for your own top-level modules.

**Vendored taupkg dependencies:** Immediately after adding the grandparent
search path, the resolver scans the entry file's parent directory
for subdirectories that contain a `src/` folder — the layout `taupkg build`
produces when it vendors dependencies (e.g. `<project>/watax/src/`). Each such
`<pkgname>/src` directory is added as a search path automatically, so a
vendored package's own sibling-relative imports (e.g. `from app import App`
inside `watax.tr`) resolve without any extra configuration, and
`from <pkgname> import X` finds `<pkgname>/src/<pkgname>.tr`.

**The `std.` prefix is optional.** `<compiler_bin>/` and `<compiler_bin>/std/` are BOTH always active, so a standard-library
module resolves either way: `from core.vec import Vec` and `from
std.core.vec import Vec` name the exact same file. Elsewhere in
these docs you'll see both spellings used interchangeably (compare the tables
above, which use the `std.` form, against `examples/28_first_class_functions.tr`
and `std/hal/mmio.c`-importing bare-metal examples, which don't) — neither is
more "correct"; prefer whichever form the nearest example you're extending
already uses, for consistency within that file.

**Recursive resolution:** Each imported module is scanned for its own imports, which are resolved transitively. The compiler builds the full dependency graph before emitting any C.

**Error for missing module:**
```
error: [N-7] Module 'math.geometry' was not found.
  = help: check the module path (dots for directories), or add its directory to TAURARO_PATH.
```

### `TAURARO_PATH` — Extending the Search Path

**When to use:** Add extra module search directories without modifying your project layout.

Set this before running `tauraroc` to add extra search directories — exactly like Python's `PYTHONPATH`. Uses `:` as separator on POSIX, `;` on Windows:

```bash
export TAURARO_PATH=/opt/mylibs:/home/user/pkgs   # Linux / macOS
$env:TAURARO_PATH = "C:\mylibs;C:\pkgs"           # Windows PowerShell
```

**Common mistake:** Using the wrong separator for your platform:
```bash
# Windows — wrong (POSIX separator)
$env:TAURARO_PATH = "/opt/mylibs:/home/user/pkgs"

# Windows — correct
$env:TAURARO_PATH = "C:\mylibs;C:\pkgs"
```

**Best practice:** Put `TAURARO_PATH` in your shell profile (`.bashrc`, `profile.ps1`) for project-persistent paths. For per-project paths, use `packages/` inside the project directory instead.

**`Env.path` in user programs:** `from std.sys.env import Env` gives a running program a `Vec[str]` pre-populated with the standard search directories. Programs can append to it and use the list to build a `TAURARO_PATH` value when spawning a child `tauraroc` process. See [std.sys.env →](../std/env.md).

---

## Visibility: `pub`

### When to Use `pub`

- `pub` on a function, class, or field makes it accessible from other modules
- Everything is **private by default** — only expose what is genuinely part of your module's API
- Think of `pub` as your module's contract with the outside world

### How It Works

```python
# geometry.tr

# Private: only usable inside geometry.tr
def _deg_to_rad(deg: float) -> float:
    return deg * 3.14159 / 180.0

# Public: importable from other modules
pub def circle_area(r: float) -> float:
    return 3.14159 * r * r

# Public class
pub class Circle:
    pub radius: float      # public field
    cached_area: float     # private field — only accessible inside geometry.tr

extend Circle:
    pub def area(self) -> float:       # public method
        return 3.14159 * self.radius * self.radius

    def _cache_area(self) -> void:     # private method
        self.cached_area = self.area()
```

**Visibility matrix:**

| Declaration | `pub` | Accessible from other modules? |
|-------------|-------|-------------------------------|
| `def f()` | No | No |
| `pub def f()` | Yes | Yes |
| `class C` | No | No — cannot be imported (`[V-1]`) |
| `pub class C` | Yes | Yes |
| `pub class C` with field `x` | No `pub` on field | Field not accessible |
| `pub class C` with `pub x` | Yes `pub` on field | Field accessible |
| Method in `extend` without `pub` | No | Not callable from other modules |
| Method in `extend` with `pub` | Yes | Callable from other modules |
| Module-level `mut x = ...` | No | No |
| `pub mut x = ...` / `pub const X = ...` | Yes | Yes |

Privacy is per **source file** and is enforced by the compiler. Two further rules
follow from it:

- A class with any non-`pub` field cannot be built with the bare `C()` constructor
  outside its own file (that would leave the private fields to the caller); provide a
  `pub def init(...)` instead.
- A method that implements an interface method, and the dunder hooks (`__str__`,
  `__eq__`, ...), are public through the interface or the language itself.

**Compiler errors for visibility violations** (`[V-1]` for items, `[V-2]` for fields):
```
error: [V-1] '_deg_to_rad' is private to module 'geometry': it is declared without `pub`, so it cannot be imported.
error: [V-1] method 'Circle._cache_area' is private to geometry.tr: it is declared without `pub`, so other modules cannot call it.
error: [V-2] field 'cached_area' of class 'Circle' is private to geometry.tr: ...
```

### Private constructors

A module controls how its values are built with the same visibility rules - no extra keyword:

- An `init` declared without `pub` is private: `Token.init(...)` and `Token(...)` (which calls
  `init`) are `[V-1]` outside the module. Expose another `pub` factory (`pub def parse(...)`)
  that validates and then calls `init`.
- A class with any non-`pub` field cannot be built field by field with `C()` outside its module
  (`[V-2]`), so callers cannot skip the module's initialisation.

```python
# token.tr
pub class Token:
    text: str                  # private field: no `Token()` outside this file

extend Token:
    def init(text: str) -> Token:            # private constructor
        mut t = Token()
        t.text = text
        return t

    pub def parse(s: str) -> Option[Token]:  # the public way in
        if s.len() == 0: return Option.None
        return Option.Some(Token.init(s))
```

Together with `@sealed` interfaces ([Interfaces → Sealed](10_interfaces.md)) this gives the
smart-constructor and closed-hierarchy patterns of Rust.

### Common Mistakes with Visibility

**Exposing a class but not its fields:**
```python
pub class Config:
    host: str        # private — callers can't read it!
    pub port: int

# in caller:
cfg = Config.init()
print(cfg.host)     # ERROR: 'host' is private
```
**Fix:** Add `pub` to the fields you intend callers to access, or provide public accessor methods.

**Importing a private class:**
```python
# settings.tr:
class InternalConfig:   # no pub!
    pub host: str

# main.tr:
from settings import InternalConfig  # ERROR [V-1]: 'InternalConfig' is private
```

### Best Practices for Visibility

- **Minimal exposure:** Start with everything private. Add `pub` only when another module actually needs it.
- **Accessor methods over public fields:** Prefer `pub def get_host(self) -> str:` over `pub host: str` when you want to validate or transform values.
- **Public API = contract:** Once you `pub` something and ship it, changing it breaks callers. Private things can be freely refactored.

---

## Exporting for C Interop: `export`

### When to Use `export`

- Building a `.so`/`.dll` library callable from C
- Building the Tauraro compiler in self-hosted mode (the runtime calls specific functions by exact C name)
- Interop with dynamic linkers that need known symbol names

### How It Works

```python
pub export def add(a: int, b: int) -> int:
    return a + b

pub export def tauraro_init() -> void:
    print("library initialized")
```

**Without `export`:** A `pub` function keeps its own name in the generated C (no module prefix);
a name that would clash with a C library symbol is mangled (`_tr_fn_<name>`).

**With `export`:** The function is additionally marked for shared-library visibility, so it is
exported from a `--lib` build and listed in the generated header.

**`export` implies `pub`:** You can write `export def f()` without `pub` — the function is still public.

### Common Mistakes with `export`

**Name conflicts across modules:**
```python
# math.tr
pub export def max(a: int, b: int) -> int: ...

# utils.tr
pub export def max(a: float, b: float) -> float: ...  # [N-13]: same name in one program
```
**Fix:** Use distinct names.

### Best Practices for `export`

- Use `export` sparingly — it fixes a public ABI name
- Prefix exported names with your library name to avoid conflicts: `mylib_init()`, `mylib_process()`
- Never `export` internal helpers — only export your stable public API

---

## How Modules Are Compiled

Each module gets its own `.c` file. The compiler:

1. Resolves all imports recursively from the main entry file
2. Builds a unified `HirProgram` (semantic analysis, type checking, ownership inference)
3. Emits **one `.c` file per module** into the `build/` directory:

```
build/
  tauraro_rt.h          — runtime header (copied from the compiler's runtime/)
  tauraro_types.h       — shared type definitions and all forward prototypes
  main.c                — entry-point module
  module_utils.c        — one file for each user/third-party module
  module_math.c
  include/std/io.c      — one file per standard-library module
  include/std/string/str.c
  …
```

4. Compiles each `.c` file to an object file with the detected C compiler, then links them:

```bash
gcc -O2 -c build/module_utils.c -o build/module_utils.o   # one per file
gcc -O2 build/main.o build/module_utils.o … -o program
```

**After a build:** the `.c` and `.o` files stay in `build/`, where unchanged objects are reused by the next build.

**With `--emit c`:** No compilation occurs. The `.c` files are written to `build/`. Use this to inspect generated C or integrate with an external build system.

**Symbol naming:** Module paths do not become part of C symbol names: `circle_area` in module
`math.geometry` is `circle_area` in C (clashes with C library names are mangled).

**Don't rely on C names** — use `export` for names that C code must call.

---

## Organizing a Project

### When to Structure

| Project size | Structure |
|-------------|-----------|
| < 200 lines | Single `main.tr` |
| 200-1000 lines | `main.tr` + 2-4 helper `.tr` files |
| 1000+ lines | Subdirectories with `mod.tr` re-export hubs |

### Small Project

```
project/
  main.tr          # entry point
  utils.tr         # helper functions
  types.tr         # shared data types
```

```python
# main.tr
from utils import format_output
from types import Config

def main():
    mut cfg = Config.init()
    print(format_output(cfg))
```

### Medium Project

```
project/
  main.tr
  settings.tr
  math/
    vec2.tr        # import as: math.vec2
    matrix.tr      # import as: math.matrix
  network/
    http.tr        # import as: network.http
    tcp.tr         # import as: network.tcp
    mod.tr         # re-exports: from network import ...
```

```python
# main.tr
from math.vec2 import Vec2
from math.matrix import Matrix4
from network.http import get, post
```

### `mod.tr` as Re-Export Hub

```python
# linalg/mod.tr   (not math/mod.tr: that would be shadowed by std.math)
from linalg.vec2 import Vec2
from linalg.matrix import Matrix4

# Other files can now do:
# from linalg import Vec2, Matrix4
```

**Best practice:** The `mod.tr` re-export hub is your module's public API. Keep it thin — just re-exports. All implementation lives in sub-files.

### Circular Import Warning

Circular imports (module A imports B, and B imports A) are not diagnosed: each file is loaded
once and the program is resolved as a whole, so mutually importing modules currently build. Prefer
to extract the shared types into a third module that both import.

---

## The Standard Library Modules

The standard library is installed alongside the compiler binary in `<bin>/std/`. It is always on the search path — no `-I` or path configuration needed.

| Module | Import | Contents |
|--------|--------|---------|
| `std.core.vec` | `from std.core.vec import Vec` | `Vec[T]` growable array (OOP class) |
| `std.core.map` | `from std.core.map import Map` | Hash map |
| `std.core.string` | `from std.core.string import StringBuilder` | String builder |
| `std.string.str` | `from std.string.str import Str` | String utilities |
| `std.string.fmt` | `from std.string.fmt import Fmt` | Number formatting |
| `std.io.file` | `from std.io.file import File` | Files |
| `std.io.dir` | `from std.io.dir import Dir` | Directories |
| `std.io.path` | `from std.io.path import Path` | Paths |
| `std.sys.fs` | `from std.sys.fs import Fs` | File-system operations |
| `std.net.http` | `from std.net.http import HttpClient` | HTTP client |
| `std.net.https` | `from std.net.https import HttpsClient` | HTTPS client (opt-in) |
| `std.net.tcp` | `from std.net.tcp import TcpStream, TcpListener` | TCP sockets |
| `std.net.http_server` | `from std.net.http_server import HttpServer` | HTTP server |
| `std.iter.range` | `from std.iter.range import Range` | Integer range iteration |
| `std.iter.transform` | `from std.iter.transform import Transform` | `Vec[int]` transforms |
| `std.iter.float_transform` | `from std.iter.float_transform import FloatTransform` | `Vec[float]` transforms |
| `std.regex` | `from std.regex import Regex` | Regular expressions |
| `std.crypto.hash` | `from std.crypto.hash import Hash` | SHA-256, MD5 |
| `std.crypto.hmac` | `from std.crypto.hmac import Hmac` | HMAC-SHA256 |
| `std.crypto.uuid` | `from std.crypto.uuid import UUID` | UUID v4 generation |
| `std.compress.zlib` | `from std.compress.zlib import Zlib` | zlib compress/decompress |
| `std.unicode` | `from std.unicode import Unicode` | Unicode utilities |
| `std.async.task` | `from std.async.task import Task` | Async task runtime |
| `std.async.pool` | `from std.async.pool import AsyncPool` | Task pool |
| `std.async.mutex` | `from std.async.mutex import Mutex` | Mutex, RWLock |
| `std.async.thread` | `from std.async.thread import Atomic` | Threads and atomics |
| `std.sys.time` | `from std.sys.time import Clock` | Time and clock |
| `std.sys.env` | `from std.sys.env import Env` | Environment variables and `Env.path` |

For the full API of each module see `docs/std/`.

**Third-party packages** installed into `<bin>/packages/` or `packages/` are imported the same way — by their module path. No special syntax distinguishes stdlib from packages.

---

## Common Module Errors

### Module not found

```
error: [N-7] Module 'utils.parser' was not found.
```
**Causes:**
- File is at `utils/parser.tr` but you're running from a different working directory
- File is named `Parser.tr` (wrong case — Tauraro module paths are case-sensitive on Linux)
- Third-party package is not installed in `packages/` or `<bin>/packages/`

**Fix:** Check the file path and working directory. For third-party packages, place them in `packages/<pkg>/mod.tr`.

### Accessing private symbol

```
error: [V-1] 'Config' is private to module 'settings': it is declared without `pub`, so it cannot be imported.
```
**Fix:** Add `pub` to `class Config:` in `settings.tr`

### Two modules with the same public name

See [the collision caveat](#from--import-selective-import): rename one of them.

---

## Best Practices Summary

1. **One concept per file** — don't mix networking and math in one module
2. **Private by default** — only `pub` what callers actually need
3. **Use `mod.tr` for large modules** — keeps a clean public API while splitting implementation
4. **Don't use `export` unless you're building a C library** — it bypasses the module namespace
5. **Prefer `from ... import` with names listed** — it documents what a file depends on
6. **Set `TAURARO_PATH` in your profile** for shared library paths, not per-invocation
7. **Avoid circular imports** — refactor to a shared `types.tr` or `common.tr`
8. **Test imports early** — run `tauraroc --check main.tr` to validate the entire import graph
9. **Keep public names unique** — there is one namespace across modules

---

Next: [Concurrency →](16_concurrency.md)
