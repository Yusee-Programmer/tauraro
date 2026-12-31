<div align="center">
  <img src="assets/tauraro-img.jpg" alt="Tauraro Logo" width="180" style="border-radius: 16px;"/>

  <h1>Tauraro</h1>
  <p><strong>Compiled · Statically Typed · Python Syntax · C Performance</strong></p>

  <p>
    <img src="https://img.shields.io/badge/license-MIT%20%2F%20Apache%202.0-blue?style=flat-square" alt="License"/>
    <img src="https://img.shields.io/badge/version-v0.1.0-brightgreen?style=flat-square" alt="Version"/>
    <img src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS%20%7C%20Android(termux)-lightgrey?style=flat-square" alt="Platform"/>
    <img src="https://img.shields.io/badge/backends-C%20%C2%B7%20LLVM%20%C2%B7%20WASM%20%C2%B7%20bare--metal-red?style=flat-square" alt="Backends"/>
    <img src="https://img.shields.io/badge/self--hosted-yes-purple?style=flat-square" alt="Self-hosted"/>
  </p>

  <p>
    <a href="docs/lang/README.md"><strong>Documentation</strong></a>
    &nbsp;·&nbsp;
    <a href="examples/"><strong>Examples</strong></a>
    &nbsp;·&nbsp;
    <a href="https://github.com/tauraro/tauraro/releases"><strong>Releases</strong></a>
    &nbsp;·&nbsp;
    <a href="https://github.com/tauraro/tauraro/issues"><strong>Issues</strong></a>
  </p>
</div>

---

## What Is Tauraro?

Tauraro is a compiled, statically-typed language with Python-style indentation syntax — Python's readability, with performance close to hand-written C on the compute benchmarks below.

It ships as a **batteries-included, cross-platform toolchain**: one download compiles for your machine *and* cross-compiles to Linux/Windows/macOS, ARM/RISC-V, **WebAssembly**, and **bare-metal firmware** — with **nothing else to install**. The default **C** backend (`gcc`/`clang`) has the widest coverage; an **LLVM** backend (`--backend llvm`) covers a subset of the language and reports programs it cannot lower yet. A bundled **zig** provides clang + `lld` + a libc for every target, so `--backend llvm` and `--target <anything>` work straight out of the box. See **[Compiling, Backends & Cross-Compilation](docs/lang/22_compiling_and_cross_compilation.md)**.

```python
def greet(name: str) -> str:
    return f"Hello, {name}!"

def main():
    print(greet("world"))
```

---

## Installation

Download the latest binary from the [Releases](https://github.com/tauraro/tauraro/releases) page:

<div align="center">

| Platform | File |
|----------|------|
| Windows (x64) | `tauraroc-windows-x64.zip` |
| Linux (x64) | `tauraroc-linux-x64.zip` |
| Linux (arm64) | `tauraroc-linux-arm64.zip` |
| macOS (arm64) | `tauraroc-macos-arm64.zip` |

</div>

Extract and place `tauraroc` (or `tauraroc.exe` on Windows) somewhere on your `PATH`.

**No prerequisites.** The release SDK bundles a full toolchain (a `zig/` folder beside the
binary = clang + `lld` + a libc for every target), auto-detected at runtime — so
`--backend llvm` and cross-compilation work with **nothing else installed**. A system
`gcc`/`clang`, if present, is preferred for faster *host* builds but isn't required.

Verify your installation:

```sh
tauraroc --version
# tauraroc v0.1.0
```

---

## Quick Start

**hello.tr**
```python
def main():
    print("Hello, world!")
```

```sh
tauraroc --run hello.tr
```

---

## Language Features

<div align="center">

| Feature | Description |
|---------|-------------|
| **Classes** | Method dispatch, inheritance (`extends`), interfaces, operator overloading |
| **Enums** | Tagged unions with pattern matching |
| **Generics** | Monomorphized at compile time — no boxing |
| **F-strings** | `f"result = {value}"` — interpolation parsed at compile time |
| **Ownership** | Automatic reference counting (ARC) with compile-time elision, no tracing GC (a cycle collector reclaims reference cycles); opt-in Rust-style borrow/region/move checks under `--strict`. Some shapes still leak — see the [known gaps](docs/lang/advanced/10_known_soundness_gaps.md) |
| **Error handling** | `Result[T,E]`, `throws`, `?` operator |
| **Concurrency** | `spawn` and `task_group:` (inside `async def`), `await_all`, `Thread.spawn`, `AsyncPool` (work-stealing, multi-core), `Chan[T]`, `Mutex[T]`, `Atomic[T]` |
| **Data race safety** | `Sendable` checked at compile time where values cross threads (`spawn`, `Thread.spawn`, pools, `Chan[T]`), plus a static check for unsynchronised global/shared state — see the [safety spec](docs/lang/advanced/09_safety_spec.md) and its [known gaps](docs/lang/advanced/10_known_soundness_gaps.md) |
| **Unsafe** | `unsafe:`, `Pointer[T]`, inline `asm()` |
| **GPU** | `gpu:` blocks → OpenMP parallel loops; `std.gpu` portable compute (CUDA/OpenCL/CPU) + `@kernel` → PTX/SPIR-V |
| **FFI** | `extern "C"` for calling C libraries; `bindgen` for C/C++ headers |
| **Closures** | First-class anonymous functions with capture |
| **Profiling** | `std.prof` — CPU sampling, memory stats, metrics (`Counter`/`Gauge`/`Histogram`); also `tauraroc --prof` |

</div>

---

## CLI Reference

```
tauraroc <file.tr> [options]
tauraroc fmt [-w|--check] <file.tr>  Format source (stdout, -w in place,
                                --check: exit 1 if it would change)
tauraroc lint <file.tr>         Check, then run named lints (-A/-W/-D <lint>, tauraroc lint --lints)
tauraroc audit <file.tr|dir>   Count unsafe code per module, dependencies included (--json, --forbid)
tauraroc doc <file|dir>... [-o DIR] [--html]   API docs from pub items + comments
tauraroc cov <file.tr> [--lcov FILE]           Run with line coverage and report it
tauraroc bindgen <header>       Generate FFI bindings from a C/C++ header

  --version              Print compiler version and exit
  --run                  Compile and immediately execute
  --check                Semantic analysis only, no output
  --backend c|llvm|native  Code generator (default: c)
  --target <name|triple> Cross-compile: linux-arm64, windows-x64, macos-arm64,
                         android-*, ios, wasm-wasi, embedded-arm/riscv*,
                         uefi-x64 (turnkey .efi), … or a raw triple
  --static               Statically link (musl on Linux)
  --sysroot <path>       Override the cross toolchain's sysroot
  -o <path>              Exact output path (dir honored; overrides -d)
  -d <dir>               Output directory (default: current dir)
  --lib                  Build a shared library (.so/.dll) + a C header
  --emit c|ast|mir|perceus
                         Emit generated C (to build/) / AST / MIR / Perceus MIR and stop
  --emit-proof <out.lean>  Emit a Lean translation-validation file and stop
  --explain <CODE>       Explain a diagnostic code
  --dev                  Fast-iteration build (-O1 unless -O is given)
  --emit-ld <path>       Also write a linker script (bare-metal @entry)
  -O0/-O1/-O2/-O3        Optimization level (default: -O2)
  -Os                    Optimize for size
  --debug                AddressSanitizer + bounds-check assertions; implies --ub-oracle
  --ub-oracle            Check elided borrows and raw-pointer accesses at run time
  --checked-pointers     Range-check raw Pointer[T] offsets in release builds
  --coverage             gcov instrumentation mapped to .tr lines (see `cov`)
  --strict               Opt-in proofs: borrows [B-*], regions [L-*], moves
                         [M-*], no strong cycles [S-2]; adds integer-overflow
                         traps and implies --checked-pointers
  --no-heap              Reject all heap-allocating constructs [H-1]
  --prof                 Auto-wrap main() with CPU sampling; prints a flat
                         profile to stderr on exit (see std.prof)
  --no-std               `alloc` tier — pluggable allocator, no OS services
  --freestanding         `core` tier — no OS, no libc (bare metal)
  --link <path>          Link a file (.c/.o/.a/.dll/.so)
  -l<name>               Link a library by name (e.g. -luser32)
  --verbose              Show all pipeline phases
```

Full details, the target matrix, static binaries, WebAssembly, and bare-metal:
**[Compiling, Backends & Cross-Compilation](docs/lang/22_compiling_and_cross_compilation.md)**.

---

## Example Program

```python
class Counter:
    pub total: i64

extend Counter:
    pub def init(n: i64) -> Counter:
        mut c = Counter()
        c.total = n
        return c

    pub def add(self, n: i64) -> void:
        self.total = self.total + n

    pub def show(self) -> void:
        print(f"total = {self.total}")

def main():
    mut c = Counter.init(0)
    for i in range(10):
        c.add(i)
    c.show()    # total = 45
```

---

## Compiler Pipeline

```
.tr source
    │
    ▼
  Lexer          tokenize source text
    │
    ▼
  Parser         build AST
    │
    ▼
  Sema           type-check, resolve names
    │
    ▼
  HIR            typed intermediate representation
    │
    ├─────────────┬───────────────────┐
    ▼             ▼                   ▼
  C Codegen    LLVM Codegen        (native x86-64, WIP)
    │             │
    ▼             ▼
  gcc/clang/    clang/llc/          ← bundled zig provides all of these +
  zig cc        zig cc                a libc for every --target
    │             │
    └──────┬──────┘
           ▼
     Executable / .wasm / bare-metal firmware
```

All stages are written in Tauraro itself — the compiler is **self-hosted** through the C
backend (CI checks that stage 2 and stage 3 emit identical C).

---

## Performance

Single-machine microbenchmarks (Linux x86_64, gcc 14.2.0, rustc 1.85.1, median of 5, measured 2026-12-27). C is `gcc -O3`, Rust is `rustc -C opt-level=3 -C target-cpu=native`, Tauraro is `tauraroc -O3`. Wall-clock seconds, lower is better.

| Benchmark | C (s) | Rust (s) | Tauraro (s) | Tau/C | Tau/Rust |
|-----------|------:|---------:|------------:|------:|---------:|
| Fibonacci | 0.319 | 0.313 | 0.314 | 0.98× | 1.00× |
| Float Multiply | 1.256 | 1.257 | 1.262 | 1.00× | 1.00× |
| XOR Shift PRNG | 1.882 | 1.882 | 1.884 | 1.00× | 1.00× |
| Newton Sqrt | 6.843 | 6.717 | 6.719 | 0.98× | 1.00× |
| Mandelbrot | 0.436 | 0.429 | 0.438 | 1.00× | 1.02× |
| Sieve 50M | 0.231 | 0.219 | 0.218 | 0.94× | 1.00× |
| N-Body (3 bodies) | 0.292 | 0.259 | 0.272 | 0.93× | 1.05× |
| Collatz 10M | 2.846 | 1.863 | 1.845 | 0.65× | 0.99× |
| Matrix Multiply 400×400 | 0.015 | 0.014 | 0.014 | 0.93× | 1.00× |

Across all 27 head-to-head benchmarks against Rust the wall-time tally is **14 wins, 9 ties and 4 losses** (the losses: a dictionary-lookup loop, Mandelbrot and two N-Body variants), after the [fairness corrections](benchmarks/results.md#fairness-corrections-2026-12-31) of 2026-12-31. Peak memory was lower than the Rust versions measured at the time in all 27. Full results are in [`benchmarks/results.md`](benchmarks/results.md).

---

## Documentation

The full language reference lives in [`docs/lang/`](docs/lang/):

| # | Topic |
|---|-------|
| 01 | [Introduction & CLI](docs/lang/01_intro.md) |
| 02 | [Variables & Types](docs/lang/02_variables_and_types.md) |
| 03 | [Operators](docs/lang/03_operators.md) |
| 04 | [Control Flow](docs/lang/04_control_flow.md) |
| 05 | [Functions & Closures](docs/lang/05_functions.md) |
| 06 | [Strings & F-Strings](docs/lang/06_strings.md) |
| 07 | [Collections](docs/lang/07_collections.md) |
| 08 | [Classes & Extend](docs/lang/08_classes.md) |
| 09 | [Enums](docs/lang/09_enums.md) |
| 10 | [Interfaces](docs/lang/10_interfaces.md) |
| 11 | [Generics](docs/lang/11_generics.md) |
| 12 | [Error Handling](docs/lang/12_error_handling.md) |
| 13 | [Memory & Ownership](docs/lang/13_memory_and_ownership.md) |
| 14 | [Unsafe & Pointers](docs/lang/14_unsafe_and_pointers.md) |
| 15 | [Modules](docs/lang/15_modules.md) |
| 16 | [Concurrency](docs/lang/16_concurrency.md) |
| 17 | [Extern & FFI](docs/lang/17_extern_and_ffi.md) |
| 18 | [GPU & Inline Assembly](docs/lang/18_gpu_and_asm.md) |
| 19 | [Compiler Error Reference](docs/lang/19_compiler_errors.md) |
| 20 | [Advanced Patterns](docs/lang/20_advanced_patterns.md) |
| 21 | [Operator Overloading](docs/lang/21_operator_overloading.md) |
| 22 | [Compiling, Backends & Cross-Compilation](docs/lang/22_compiling_and_cross_compilation.md) |
| 23 | [Casting with `as`](docs/lang/23_casting_with_as.md) |
| 24 | [`bindgen` — C/C++ Header Binding](docs/lang/24_bindgen.md) |
| 25 | [Auditing Unsafe Code](docs/lang/25_audit.md) |
| 26 | [Lints](docs/lang/26_lints.md) |

Safety: the normative [Safety Specification](docs/lang/advanced/09_safety_spec.md) states what is guaranteed and how it is tested; [Known Soundness Gaps](docs/lang/advanced/10_known_soundness_gaps.md) lists what is not yet delivered.

Standard library reference lives in [`docs/std/`](docs/std/README.md).

---

## License

Tauraro is dual-licensed under your choice of:

- **MIT License** — see [`LICENSE-MIT`](LICENSE-MIT)
- **Apache License, Version 2.0** — see [`LICENSE-APACHE`](LICENSE-APACHE)

You may use, distribute, and modify Tauraro under the terms of either license.

<div align="center">

<sub>Built with ❤️ — Python syntax · C performance</sub>

</div>
