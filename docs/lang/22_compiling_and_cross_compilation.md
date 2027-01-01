# Compiling, Backends & Cross-Compilation

**What it is** → How Tauraro turns your `.tr` source into a runnable binary: the code
generators (backends), the bundled toolchain, and how to cross-compile to any target —
Linux, Windows, macOS, ARM/RISC-V, WebAssembly, and bare metal — from a single download.

**When to use it** → Any time you build something that isn't "run on my machine": shipping
a binary for another OS/CPU, targeting WebAssembly, or writing firmware.

---

## TL;DR

```sh
tauraroc app.tr                              # compile for THIS machine (C backend)
tauraroc app.tr --backend llvm               # ... via the LLVM backend
tauraroc app.tr --target linux-arm64         # cross-compile for ARM64 Linux
tauraroc app.tr --backend llvm --target wasm-wasi -o app.wasm   # WebAssembly
tauraroc app.tr --freestanding --emit c      # bare-metal firmware (no OS, no libc)
tauraroc app.tr --run                        # compile and run in one step
```

**One download = the whole toolchain.** The release SDK bundles **zig** beside the
compiler. `zig cc` is a complete C/LLVM code generator + `lld` linker + a libc for
*every* target, so `--backend llvm` and `--target <anything>` work straight out of the
unzip with **no system C compiler, no LLVM, and no per-target sysroot to install.**

---

## Backends — `--backend <b>`

A *backend* turns your checked program into a binary. The C backend generates C from the
type-checked syntax tree; the LLVM and native backends share a lower-level IR (taumir LIR).
Pick one with `--backend`:

| Backend | Flag | What it does | Use it when |
|---|---|---|---|
| **C** *(default)* | *(none)* / `--backend c` | Emits portable C, compiled by `gcc`/`clang`/`zig cc`. Widest feature coverage. | Almost always. The reference backend; every language feature works here. |
| **LLVM** | `--backend llvm` | Lowers to LLVM IR, compiled by `clang`/`llc`/`zig cc`. Covers a subset of the language. | When you want LLVM IR or the LLVM optimizer; measure your own program. |
| **native** | `--backend native` | Direct x86-64 → ELF (no C). | Under construction — use C or LLVM for now. |

The **C backend is the default and the most complete** — the compiler self-hosts on it.
The **LLVM backend** is not generally faster: in the recorded comparison
(`benchmarks/results_llvm.md`, 2026-08-30) it beat the C backend clearly only on Collatz,
was level or slower on the other core benchmarks, and failed on the sieve. It covers a large feature subset — including fixed-size arrays `[T; N]`, which lower to an
inline stack region (`alloca [N x i64]` with `getelementptr` access, **no heap**), so an
array-heavy `--no-heap` firmware build stays heap-free on the LLVM backend too. If the LLVM
backend can't lower something yet it tells you clearly — fall back to `--backend c`.

CI runs a differential oracle (`LLVM ≡ C`): every program in `tests/native/` must print
byte-identical output under both backends. It covers that test set, not every program.

---

## The bundled toolchain (zig) — nothing else to install

Every release `tauraroc-<platform>.zip` ships a `zig/` folder next to the binary. On
startup the compiler detects `<exe_dir>/zig/` and puts it on `PATH`, so **all** compiler
and linker invocations can use it:

- **`zig cc`** is `clang` (it even compiles the LLVM `.ll` directly) + `lld` (a universal
  cross-linker) + a libc for every target.
- Because it bundles the target libc, **hosted cross targets need no sysroot.**

**Toolchain selection is automatic**, per build:

- **Host builds** prefer a fast system `gcc`/`clang` when present, and fall back to the
  bundled `zig cc` — so Tauraro can compile with **absolutely nothing else installed**.
- **Cross builds** prefer `zig cc` (its bundled per-target libc is the whole point), then
  an installed `<triple>-gcc` / Android NDK, then `clang`. Override the libc/headers with
  `--sysroot <path>`.

> First cross-compile to a given target is slower: zig compiles that target's libc from
> source once, then caches it. Subsequent builds are fast.

If you build from source instead of a release, install any C compiler (or drop a `zig/`
next to `tauraroc` yourself) — the compiler finds whatever is available.

---

## Cross-compilation — `--target <name>`

One flag, **both** the C and LLVM backends. The generated code is target-neutral, so a
single program cross-compiles to every supported architecture; the output gets the right
extension automatically (`.exe` / `.wasm` / bare ELF).

```sh
tauraroc app.tr --target linux-arm64                 # ARM64 Linux (C backend)
tauraroc app.tr --backend llvm --target linux-riscv64  # RISC-V 64 Linux (LLVM backend)
tauraroc app.tr --target windows-x64 -o app.exe      # Windows from Linux/macOS
tauraroc app.tr --target aarch64-linux-musl --static # fully static ARM64 binary
```

### Supported target shorthands

| Category | Names |
|---|---|
| **Linux** | `linux-x86_64`, `linux-arm64`, `linux-arm32`, `linux-riscv64` |
| **Windows** | `windows-x64`, `windows-arm64` |
| **macOS** | `macos-arm64`, `macos-x86_64` |
| **Android** | `android-arm64`, `android-arm32`, `android-x86_64`, `android-x86` |
| **Apple mobile** | `ios`, `ios-sim` |
| **WebAssembly** | `wasm`, `wasm-wasi` |
| **Bare-metal** | `embedded-arm`, `embedded-arm64`, `embedded-riscv32`, `embedded-riscv64` |
| **UEFI** | `uefi-x64` — turnkey: the compiler generates its own UEFI boot glue, pair with `--freestanding` for a self-contained `.efi` binary, no `--emit-ld`/hand-written stub needed |

Or pass a **raw LLVM triple**: `--target aarch64-linux-gnu`, `--target
x86_64-linux-musl`, `--target aarch64-linux-android34`, etc.

### Static binaries

`--static` links a fully static binary (no shared-library dependencies at runtime). On
a Linux cross build, pass a `*-musl` triple. The `linux-*` shorthands name **glibc** triples,
and `--static` does not switch them to musl:

```sh
tauraroc app.tr --target aarch64-linux-musl --static   # runs anywhere, incl. bare qemu-user
```

*(zig cannot static-link glibc; musl static-links cleanly.)*

### Notes

- **Android** additionally uses the NDK's clang wrapper if `ANDROID_NDK_ROOT` /
  `ANDROID_NDK_HOME` is set.
- **macOS/iOS** cross targets link Apple frameworks, which need Apple's SDK on the build
  machine; the compiled objects themselves are produced by the bundled toolchain.
- The **LLVM backend** needs a clang-family compiler for the target (bundled `zig cc` or
  a system `clang`); a plain GNU `gcc` cannot consume LLVM IR (the C backend can use gcc).

---

## WebAssembly

`--target wasm-wasi` with the LLVM backend produces a real `.wasm` linked against
wasi-libc:

```sh
tauraroc app.tr --backend llvm --target wasm-wasi -o app.wasm
wasmtime app.wasm        # or: node --experimental-wasi-unstable-preview1 …
```

The runtime ships a **WASI profile** — single-threaded execution, no BSD sockets, no
subprocess, and a wasm-safe exception path — so the full standard runtime compiles and
runs inside the sandbox. (Threading, networking, and process APIs are unavailable on
this target and degrade to no-ops/errors, as WASI itself has none.)

---

## Bare-metal & freestanding

Tauraro compiles all the way down to firmware with **no OS and no C library**. Three
runtime tiers (mirroring Rust `std`/`alloc`/`core`):

| Tier | Flag | Has | Needs |
|---|---|---|---|
| `std` | *(default)* | ARC + collections + files/threads/net | an OS + libc |
| `alloc` | `--no-std` | collections via a pluggable allocator; no OS services | an allocator |
| `core` | `--freestanding` | no OS, **no libc** — you supply allocator + I/O | nothing |

```sh
# Cortex-M firmware, 100% Tauraro — emits C + a linker script:
tauraroc firmware.tr --freestanding --emit c --emit-ld build/app.ld
# then compile the emitted C with any freestanding toolchain (the bundled zig works):
#   zig cc -target thumb-freestanding-eabi -mcpu=cortex_m3 -ffreestanding ... build/*.c
# or a system arm-none-eabi-gcc.
```

`--freestanding` emits `#define TAURARO_KERNEL`; `--no-std` emits `#define
TAURARO_NO_OS` — you never hand-pass those. Bounds checks, null safety, the `[P-2]`
raw-pointer quarantine, and `@value_type` safety stay on at every tier (the
[known soundness gaps](advanced/10_known_soundness_gaps.md) apply here too). See **[Advanced — Bare-Metal & Freestanding](advanced/11_bare_metal.md)**
for the full guide (reset vector, allocator wiring, `@entry`, RISC-V, qemu).

### `--no-heap` — a compile-time zero-heap guarantee

For the strictest firmware, `--no-heap` makes the compiler **reject every heap-allocating
construct** with a clear `[H-1]` diagnostic, turning "stay off the heap" from a discipline
into an enforced wall:

```sh
tauraroc firmware.tr --no-heap --freestanding --emit c
```

Rejected: `List`/`Dict`/`Set`/`Vec`/`Map` literals *and* constructors, list comprehensions,
f-strings, string `+`/`*`, and heap (`non-@value_type`) class construction. Allowed:
`@value_type` structs, fixed arrays `[T; N]` (local **and** global), raw `Pointer[T]`,
`StrView`, scalars, and bit ops. See `examples/freestanding/zero_heap/`.

**Tuples and enums under `--no-heap`.** On the **C backend** (the recommended freestanding
path) tuples and enums are stack value structs — a `TrTuple` compound literal and a stack
tagged union — so `--no-heap` accepts them. The **LLVM and native backends** currently
heap-box them (via the object allocator), so under `--backend llvm --no-heap` a tuple or
enum construction is rejected with `[H-1]`, keeping the zero-heap guarantee honest. Use the
C backend for a zero-heap build that needs tuples/enums, or return values via out-params /
`@value_type` structs on the LLVM path. (Fixed arrays `[T; N]` are stack-allocated on **all**
backends — see the note above — so array-heavy firmware stays heap-free everywhere.)

---

## CLI reference

### Output & mode
| Flag | Meaning |
|---|---|
| `-o <path>` | Exact output path (its directory is honored; overrides `-d`). |
| `-d <dir>` | Output directory (default: the current working directory). |
| `--run` | Compile then immediately execute. |
| `--check` | Semantic analysis only — no codegen. |
| `--lib` | Build a shared library (`.so`/`.dll`/`.dylib`) of `export def`s + a C header. |
| `--emit c\|ast\|mir\|perceus` | Emit generated C (to `build/`), the AST, MIR, or Perceus dup/drop MIR, and stop. |
| `--emit-proof <path>` | Emit a Lean 4 translation-validation proof and stop. |
| `--export-cpp` | Also emit a C++ header for calling Tauraro from C++ (implies `--lib`). |
| `--coverage` | Instrument for line coverage (see [Coverage](#coverage)). |
| `--explain <CODE>` | Explain a diagnostic code and exit. |
| `--emit-ld <path>` | Also write a linker script (bare-metal `@entry` builds). |
| `--verbose` | Print every pipeline phase (and the chosen toolchain). |

### Backend & target
| Flag | Meaning |
|---|---|
| `--backend c\|llvm\|native` | Choose the code generator (default `c`). |
| `--target <name\|triple>` | Cross-compile (see the matrix above). |
| `--sysroot <path>` | Override the cross toolchain's sysroot. |
| `--static` | Statically link (for Linux cross builds use a `*-musl` triple). |
| `--wasm-memory <MB>` | Initial linear memory for `--target wasm` (default 64). |

### Optimization
| Flag | Meaning |
|---|---|
| `-O0`/`-O1`/`-O2`/`-O3` | Optimization level (default `-O2`). |
| `-Os` | Optimize for size. |
| `--dev` | Fast-iteration build: `-O1` unless an `-O` level is given. |
| `--debug` | AddressSanitizer + bounds-check assertions; implies `--ub-oracle`. |
| `--ub-oracle` | Run-time UB oracle: every read of a borrow whose refcount was elided checks that its source is still live and unmodified, and raw pointers are checked against their `alloc` block. A violation aborts, naming the site. |
| `--prof` | Auto-wrap `main()` with CPU sampling; prints a flat profile to stderr on exit (zero source changes). See [`std.prof`](../std/prof.md). |

### Linking
| Flag | Meaning |
|---|---|
| `--link <path>` | Link a file by path (`.c .o .a .dll .lib .so`). |
| `-l<name>` / `-l <name>` | Link a library by name (e.g. `-luser32`). |

### Safety & tiers
| Flag | Meaning |
|---|---|
| `--strict` | Opt-in proofs: borrows `[B-*]`, regions `[L-*]`, moves `[M-*]`, strong cycles `[S-2]`, plus the thread checks that are strict-only; implies `--checked-pointers`. (`[U-1]`, alloc/dealloc outside `unsafe:`, is on in every build.) |
| `--checked-pointers` | Range-check raw `Pointer[T]` access against its `alloc` block in release builds. |
| `--no-heap` | Reject all heap-allocating constructs (`[H-1]`). |
| `--no-std` | `alloc` tier — pluggable allocator, no OS services. |
| `--freestanding` | `core` tier — no OS, no libc. |

### Subcommands
| Command | Meaning |
|---|---|
| `tauraroc fmt [-w\|--check] <file>` | Format source (to stdout, in place with `-w`; `--check` exits 1 if it would change). |
| `tauraroc lint <file> [-A/-W/-D <lint>]` | `--check`, then the named lints ([26 — Lints](26_lints.md)). |
| `tauraroc audit <file\|dir>... [--json] [--sites] [--std] [--forbid]` | Unsafe-surface report per module, dependencies included ([25 — audit](25_audit.md)). |
| `tauraroc doc <file-or-dir>... [-o DIR] [--html]` | API documentation from source: every `pub const` / `def` / `class` (fields and `extend` methods) / `enum` / `interface` with the comment block above it and the module's leading comment. Markdown on stdout, or one page per module plus an index in `DIR` (`--html` writes HTML, default `docs/api`). |
| `tauraroc cov <file> [--lcov FILE] [--include-std] [options]` | Build with coverage instrumentation, run, and print per-file line coverage with the missed lines; `--lcov` also writes an LCOV tracefile (for genhtml, Codecov, editors). `std/` modules are left out unless `--include-std`. |
| `tauraroc bindgen <header> [-o out.tr] [-h cpp] [--pkg <name>]` | Generate FFI bindings from a C or C++ header ([24 — bindgen](24_bindgen.md)). |
| `tauraroc --version` | Print the compiler version. |

### Coverage

`--coverage` builds with the C compiler's gcov instrumentation at `-O0` and emits `#line` directives,
so gcov reports `.tr` line numbers; `tauraroc cov` adds the run and the report:

```text
$ tauraroc cov app.tr --lcov coverage.info
...program output...

File       Lines   Hit  Cover  Missing
app.tr        12     8  66.7%  3, 9-11
TOTAL         12     8  66.7%
```

Requires `gcov` (GCC) or `llvm-cov gcov` (clang). Whether a line ran is exact; execution counts can
include a loop's condition re-check on the line after it.

---

## C type diagnostics are errors

The C backend compiles the C it generates with these diagnostics turned into errors. Each one means a
value is being used as a type it does not have. A C compiler that only warns would build a program that
silently does the wrong thing, so the build fails instead, with `[C-1]` (mapped to your `.tr` line) or
`[ICE]`.

| C flag (`-Werror=...`) | What it catches |
|------|------|
| `incompatible-pointer-types` | e.g. a `Pointer[int]` used as a `Pointer[float]`, or one class used as another |
| `int-conversion` | a pointer stored in an integer, or an integer in a pointer, without `as` |
| `implicit-function-declaration` | a call to a function that does not exist |
| `implicit-int` | a declaration with no type |
| `int-to-pointer-cast`, `pointer-to-int-cast` | a C cast between a pointer and an integer of another size |
| `return-mismatch` (gcc 14+, recent clang) | a value returned from a `void` function, or none from a non-`void` one |
| `incompatible-function-pointer-types` (clang) | a function pointer with the wrong signature (gcc reports these as `incompatible-pointer-types`) |
| `int-to-void-pointer-cast` (clang) | the `void*` case of `int-to-pointer-cast` |

- The flags in the last three rows are used only if the C compiler accepts them. gcc older than 14 has
  no `return-mismatch` flag, so `tauraroc` reads its warning and fails the build itself (this relies on
  the C compiler's messages being in English).
- An explicit `as` between a pointer and an integer is allowed at any width (`p as i32`).
- All other C warnings are not shown (`TAURARO_SHOW_C_ERRORS=1` or `--verbose` prints them).
- The flags apply to the generated C only. Files passed with `--link`, and shims, are not affected.
- A checker gap that passes `--check` usually shows up here. Please report it.
- `--emit c` only writes the C. If you compile it yourself, add the flags above and do not pass `-w`,
  which also silences `-Werror=`.

---

## How output paths work

Given no `-o`/`-d`, the executable lands in the **current working directory** with the
source's base name (all backends). `-d <dir>` redirects the directory; `-o <path>` sets
the exact path (its directory is created if missing). The output extension follows the
**target** (`.exe` for Windows, `.wasm` for WebAssembly, bare for ELF/Mach-O).

```sh
cd ~/project
tauraroc src/app.tr                 # → ~/project/app  (or app.exe on Windows)
tauraroc src/app.tr -d dist         # → ~/project/dist/app
tauraroc src/app.tr -o out/myprog   # → ~/project/out/myprog
```

---

## Common recipes

```sh
# Run a script instantly
tauraroc script.tr --run

# Release build, this machine
tauraroc app.tr -O3 -o app

# Ship a Linux ARM64 binary that runs anywhere (static)
tauraroc app.tr --target aarch64-linux-musl --static -o app-arm64

# Windows .exe from Linux/macOS
tauraroc app.tr --target windows-x64 -o app.exe

# WebAssembly module
tauraroc app.tr --backend llvm --target wasm-wasi -o app.wasm

# A shared library for C/Rust/Python to load
tauraroc lib.tr --lib -o mylib          # → mylib.so + mylib.h

# Provably zero-heap firmware
tauraroc fw.tr --no-heap --freestanding --emit c --emit-ld build/fw.ld

# Inspect what the compiler generates
tauraroc app.tr --emit c                 # C sources in build/
tauraroc app.tr --backend llvm -o app.ll # textual LLVM IR
```

---

## Build speed

Tauraro's front end (parse, type-check, emit C) takes a fraction of a second; almost all of a
build is the C compiler. The driver is built around that:

| What | How it helps |
|------|--------------|
| **Parallel C compile** | The generated modules and the C/C++ shims (TLS, crypto, ...) compile on a worker pool. A cold build of a program that pulls in HTTP + TLS + crypto went from ~18 s serial to ~7 s on 8 cores. Output is replayed in module order so diagnostics stay deterministic. |
| **Per-module object cache** | `build/` keeps each module's `.o`. Editing a function body rebuilds in ~0.6 s; only changed modules recompile. (Changing a class or other shared type regenerates the shared header and rebuilds every module.) |
| **Precompiled header** | With gcc on Linux/macOS-gcc the shared runtime header is precompiled once per build directory and reused by every module (~5-13% faster). Falls back automatically if it cannot be built. |
| **`--dev`** | Fast-iteration profile: `-O1` unless you pass an explicit `-O` level, ~30% less C-compile time than `-O2` (a cold build of the program above: ~4 s). Use `-O2`/`-O3` for release builds. |

Environment variables:

* `TAURARO_JOBS=N` -- worker count for the C compile pool. Default: CPU count, capped at 16.
  `TAURARO_JOBS=1` forces a serial build (handy for readable logs or very small CI runners).
* `TAURARO_NO_PCH=1` -- do not use a precompiled header.

```sh
tauraroc app.tr --dev --run          # quickest edit-compile-run loop
tauraroc app.tr -O3 -o app           # release build
TAURARO_JOBS=4 tauraroc app.tr       # limit parallelism
```

## Troubleshooting

- **"the LLVM backend can't lower this program yet"** — that feature isn't in the LLVM
  subset. Use `--backend c` (the default) for that program.
- **"target … needs its libc headers/sysroot"** — a hosted cross target has no libc
  available. Install `zig` (or use the bundled one), or pass `--sysroot <path>`.
- **"could not compile the LLVM IR"** — no clang-family compiler was found. Use the
  release SDK (bundled zig), install `clang`/`llc`, or install `zig`.
- **Cross build is slow the first time** — zig is compiling that target's libc; it's
  cached after the first build.

---

## See also

- [Introduction](01_intro.md) — the pipeline and quick start.
- [Advanced — Bare-Metal & Freestanding](advanced/11_bare_metal.md) — full firmware guide.
- [Extern & FFI](17_extern_and_ffi.md) — linking against C libraries.
- [Modules](15_modules.md) — `TAURARO_PATH` and importing external libraries.
