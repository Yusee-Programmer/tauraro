# 18 — Parallelism (`std.gpu`) and Inline Assembly

---

## Overview

Tauraro provides three mechanisms for parallel and hardware-specific code:

| Feature | Purpose |
|---------|---------|
| `std.gpu.Gpu` | OpenMP-backed parallel dispatch — run work across CPU cores |
| `@kernel def` | GPU kernels — compiled to PTX (CUDA) / SPIR-V (OpenCL) and launched via `std.gpu` |
| `asm(...)` | Inline assembly — put it inside `unsafe:` (enforced by `--strict`) |

> **The device API and CPU dispatch live in the standard library** (`std.gpu`);
> only the `@kernel` decorator is a language-level marker (it selects a function
> for GPU code generation). There is no `gpu:` block — the deprecated keyword was
> retired in favour of `std.gpu`. For raw OpenMP pragmas beyond `std.gpu`, drop
> to `extern "C"`.

See the [`std.gpu` library reference](../std/gpu.md) for the full device,
buffer, and kernel-launch API. This chapter covers the language-facing pieces:
CPU dispatch (`Gpu.parallel`), GPU kernels (`@kernel`), and inline `asm`.

---

## `std.gpu.Gpu` — Parallel Dispatch

### When to use

Use `Gpu.parallel` when you have `n` independent units of work — a
data-parallel transform, an embarrassingly parallel simulation, a matrix
operation where rows are independent, or per-pixel image processing — and you
want to run them across all available CPU cores via OpenMP.

Do **not** use it for loops with loop-carried dependencies (where iteration
`i` reads results written by iteration `i-1`).

### How it works

```python
from std.gpu import Gpu

print(f"openmp available: {Gpu.has_openmp()}")
print(f"threads: {Gpu.num_threads()}")
```

`Gpu.parallel(n, fn_ptr)` runs `n` iterations in parallel via
`_tr_gpu_openmp_parallel_i64`, where `fn_ptr` is a `Pointer[void]` to a
function taking a single `int` (the iteration index). On builds without
OpenMP, it runs the same `n` iterations sequentially — no code changes
needed, and no error or warning. A default `tauraroc` build is such a build.

```python
from std.gpu import Gpu

def square_at(i: int) -> void:
    dst[i] = src[i] * src[i]   # dst/src must be in scope (e.g. globals)

def main():
    unsafe:
        Gpu.parallel(n, square_at as Pointer[void])
```

**Enabling OpenMP at build time:** `tauraroc` has no OpenMP switch (`-fopenmp` is ignored), so
generate C and compile it yourself:
```bash
tauraroc program.tr --emit c
gcc -O2 -fopenmp -fwrapv -fno-strict-aliasing -w -Ibuild build/*.c $(find build/include -name '*.c') -lm -o program
```
Use a fresh `build/` directory so no other program's files are picked up.
`Gpu.num_threads()` is OpenMP's `omp_get_num_threads()`, so it reads 1 outside a parallel region.

Control thread count at runtime:
```bash
OMP_NUM_THREADS=8 ./program.exe
```

### Common Mistakes

**Mistake: a loop-carried dependency inside the dispatched function.**
```python
mut acc = 0
def add_at(i: int) -> void:
    acc += src[i]      # RACE — multiple threads write acc concurrently
```
Use `Atomic[int]` for reductions:
```python
mut acc: Atomic[int] = Atomic.new(0)
def add_at(i: int) -> void:
    acc.add(src[i])
```

**Mistake: expecting `Gpu.parallel` to help for small `n`.**
For small workloads the thread dispatch overhead can exceed the benefit.
Check `Gpu.has_openmp()` and benchmark with and without OpenMP.

**Mistake: writing to a shared collection from the dispatched function.**
```python
def append_at(i: int) -> void:
    shared_list.append(i)    # RACE — append is not thread-safe
```
Write to pre-allocated indexed positions (`dst[i] = ...`) instead.

### Best Practices

1. Only dispatch functions where every iteration writes to a different memory location.
2. Pre-allocate the output array before calling `Gpu.parallel` — do not call `append` from inside it.
3. Wrap the `Gpu.parallel` call in `unsafe:` (it takes a raw `Pointer[void]`).
4. Benchmark with and without OpenMP to verify the parallelism is helping.

---

## GPU Kernels: `@kernel`

A `@kernel`-decorated function is compiled to GPU IR (NVPTX → PTX for CUDA, or
SPIR-V for OpenCL/Vulkan) by the `--emit gpu` backend, then loaded and launched
through `std.gpu`. The **same function is also valid host code**. Calling it directly on the
host runs **one** work-item (`gpu_global_id(d)` returns 0 there), so to use it as a CPU
reference you must supply the index loop yourself.

### Writing a kernel

```python
from std.gpu import gpu_global_id

@kernel
def saxpy(y: Pointer[f32], x: Pointer[f32], a: f32, n: i32):
    mut i = gpu_global_id(0)
    if i < n:
        unsafe:
            y.offset(i).write(a * x.offset(i).read() + y.offset(i).read())
```

A kernel is a *data-parallel leaf*. It may use:

- **Parameters** — `Pointer[T]` (a global-memory buffer) and scalars
  (`i32`, `i64`/`int`, `f32`, `f64`/`float`, `bool`); no `self`; returns nothing.
- **Body** — local `mut` variables, arithmetic/comparisons, `if`/`while`, and
  indexed access `p.offset(i).read()` / `p.offset(i).write(v)` inside `unsafe:`.
- **Index/sync builtins** (from `std.gpu`): `gpu_global_id(d)`,
  `gpu_local_id(d)`, `gpu_group_id(d)`, `gpu_local_size(d)`,
  `gpu_global_size(d)`, `gpu_num_groups(d)`, `gpu_barrier()`.

Anything outside this subset (heap allocation, `str`, `List`/`Dict`, closures,
recursion, exceptions) is a compile error from the GPU backend — never a silent
miscompile.

> **Type widths matter.** `float` = `f64` and `int` = `i64`, so use `f32`/`i32`
> for 32-bit GPU buffers and match the buffer element type to the kernel
> parameter type. See [`std.gpu` — Type-width rules](../std/gpu.md#type-width-rules).

**Multi-dimensional grids** — every index builtin takes a dimension argument
(`0`/`1`/`2` = x/y/z), so a 2-D or 3-D kernel is just:

```python
@kernel
def transpose(dst: Pointer[f32], src: Pointer[f32], w: i32, h: i32):
    mut x = gpu_global_id(0)
    mut y = gpu_global_id(1)
    if x < w:
        if y < h:               # `and` / `or` are not supported in kernels
            unsafe:
                dst.offset(y + x * h).write(src.offset(x + y * w).read())
```

Launch it with a 2-D `Dim3`: `kernel_launch("transpose", Dim3.of(bx, by), Dim3.of(16, 16), dst, src, w, h)`.

**`@device` helper functions** — factor shared logic out of a kernel with a
plain `@device` function; it compiles to an ordinary GPU-side function (not a
kernel entry point) that any `@kernel` or other `@device` fn can call, in
either declaration order:

```python
@device
def scale_bias(v: f32, k: f32, b: f32) -> f32:
    return v * k + b

@kernel
def apply(a: Pointer[f32], k: f32, b: f32, n: i32):
    mut i = gpu_global_id(0)
    if i < n:
        unsafe:
            a.offset(i).write(scale_bias(a.offset(i).read(), k, b))
```

A `@device` fn can return a scalar or `Pointer[T]` — unlike a `@kernel`, which
always returns nothing.

### Compiling a kernel

**Easiest — `--gpu-embed`:** the compiler auto-compiles every `@kernel` and bakes
the module into the binary; load it with `Module.embedded()` (no file, no `llc`
step in your workflow):

```bash
tauraroc app.tr --gpu-embed spirv -o app     # OpenCL / Vulkan
tauraroc app.tr --gpu-embed nvptx -o app     # CUDA
```

**Explicit — compile to a `.spv`/`.ptx` file:**

```bash
# helper wraps `tauraroc --emit gpu | llc`
bash scripts/gpu_compile.sh kernels.tr spirv kernels.spv    # OpenCL / Vulkan
bash scripts/gpu_compile.sh kernels.tr nvptx kernels.ptx    # CUDA (SM=sm_80 for arch)

# or by hand
tauraroc kernels.tr --emit gpu --gpu-target spirv | llc -mtriple=spirv64-unknown-unknown -filetype=obj -o kernels.spv
tauraroc kernels.tr --emit gpu --gpu-target nvptx | llc -mtriple=nvptx64-nvidia-cuda -mcpu=sm_50 -o kernels.ptx
```

`--emit gpu` prints LLVM IR for every `@kernel` in the file (targeting
`--gpu-target spirv` or `nvptx`); `llc` lowers it to a loadable module. Both routes need LLVM's
`llc` on the `PATH`, with the NVPTX or SPIR-V target built in (many distribution packages of
LLVM 18 and earlier ship without SPIR-V).

### Launching a kernel

```python
from std.gpu import Device, Buffer, Module

mut m = Module.embedded()                        # if built with --gpu-embed
# mut m = Module.load_file("kernels.spv")        # or a precompiled file
mut k = m.kernel("saxpy")
k.arg_buffer(0, y.handle).arg_buffer(1, x.handle).arg_f32(2, 3.0).arg_i32(3, n)
k.launch1d(n, 64)                                 # ceil(n/64) blocks × 64 threads
Device.synchronize()
mut result = y.download()
```

`launch1d(n, bs)` pads the launch up to a multiple of `bs`, so the kernel must
guard `if i < n`. Full buffer/launch API in the
[`std.gpu` reference](../std/gpu.md).

**One-liner with `kernel_launch`** (kernels must be `--gpu-embed`'d): the compiler
marshals each argument by the kernel's signature — a `Buffer[T]` is bound as a
device buffer, scalars by width — so load + bind + launch collapse to:

```python
from std.gpu import Dim3
kernel_launch("saxpy", Dim3.of(blocks), Dim3.of(256), y, x, 2.0, n)
```

Passing the wrong number of trailing args fails the **build** (at link time), not the run; the
undefined symbol's name carries the kernel and the expected/actual counts:

```
error: [LNK-1] link failed: undefined symbol '_tr_gpu_kernel_launch_ARG_COUNT_MISMATCH_saxpy_wants4_got3'.
```

### How it works

The `@kernel` marker selects the function for the GPU backend
(`src/codegen/gpu`), which walks its HIR and emits LLVM IR with GPU calling
conventions, `addrspace(1)` buffer pointers, and hardware intrinsics for the
index builtins. The GPU index builtins are ordinary `std.gpu` functions with
trivial host bodies, so the kernel type-checks and runs on the CPU unchanged.
See the developer note [09 — GPU backend](../dev/09_gpu_backend.md).

---

## Inline Assembly: `asm()`

### When to use

Use `asm()` when you need to:

- Issue CPU-specific instructions not available through Tauraro's standard library (`rdtsc`, `cpuid`, `pause`, `hlt`)
- Emit precise memory barriers in lock-free data structures or device drivers
- Write bare-metal OS code (port I/O, TLB invalidation, interrupt control)

Put inline assembly inside `unsafe:`. `--strict` rejects `asm` outside it (`[B-4]`); a default
build currently accepts it.

### How it works

**Simple form — no operands:**
```python
unsafe:
    asm("nop")     # no-op instruction
    asm("pause")   # x86 spin-loop hint (reduces power in busy-wait loops)
    asm("hlt")     # x86 halt CPU (use in bare-metal OS kernels only)
    asm("cli")     # x86 disable interrupts
    asm("sti")     # x86 enable interrupts
```

**Extended form — with operands:**
```
asm(code, outputs, inputs, clobbers)
```

All four are **string literals**, pasted into the matching section of GCC's `__asm__ volatile`,
so operand lists are written in GCC syntax inside a string with escaped quotes.

| Argument | Description |
|----------|-------------|
| `code` | The assembly instruction string |
| `outputs` | Output operands: `"\"=constraint\"(var)"`, comma-separated inside the one string |
| `inputs` | Input operands: `"\"constraint\"(expr)"` |
| `clobbers` | One clobbered register, or `"memory"` |

**GCC constraint notation:**

| Constraint | Meaning |
|-----------|---------|
| `"r"` | Any general-purpose register |
| `"m"` | Memory operand |
| `"i"` | Immediate integer constant |
| `"a"` | `rax`/`eax` register |
| `"d"` | `rdx`/`edx` register |
| `"=r"` | Output: write to a register, save to variable |
| `"=m"` | Output: write to memory |
| `"=A"` | Output: `edx:eax` pair on 32-bit x86 only; on x86-64 use `"=a"` and `"=d"` |
| `"+r"` | Read-write operand in a register |
| `"Nd"` | 8-bit constant or `dx` register (for `in`/`out` port instructions) |

**Memory barrier — compiler only (no instruction emitted):**
```python
unsafe:
    asm("", "", "", "memory")
```
Prevents the compiler from reordering memory accesses across this point. Use in lock-free algorithms and device drivers where the compiler must not cache values in registers across the barrier.

**Hardware memory fences:**
```python
unsafe:
    asm("mfence")    # full fence — all loads and stores ordered
    asm("lfence")    # load fence
    asm("sfence")    # store fence
```

**x86 timestamp counter:**
```python
def rdtsc() -> int:
    mut lo: u32 = 0
    mut hi: u32 = 0
    unsafe:
        asm("rdtsc", "\"=a\"(lo), \"=d\"(hi)", "", "")
    return (hi as int << 32) | lo as int
```

**CPUID:**
```python
def cpuid(leaf: u32) -> void:
    mut eax: u32 = 0
    mut ebx: u32 = 0
    mut ecx: u32 = 0
    mut edx: u32 = 0
    unsafe:
        asm("cpuid", "\"=a\"(eax), \"=b\"(ebx), \"=c\"(ecx), \"=d\"(edx)", "\"a\"(leaf)", "")
    print(f"EAX={eax} EBX={ebx} ECX={ecx} EDX={edx}")
```

**x86 port I/O (bare-metal OS):**
```python
def inb(port: u16) -> u8:
    mut data: u8 = 0
    unsafe:
        asm("inb %1, %0", "\"=a\"(data)", "\"Nd\"(port)", "")
    return data

def outb(port: u16, data: u8) -> void:
    unsafe:
        asm("outb %0, %1", "", "\"a\"(data), \"Nd\"(port)", "")
```

**TLB invalidation (OS paging):**
```python
def invlpg(addr: usize) -> void:
    unsafe:
        asm("invlpg (%0)", "", "\"r\"(addr)", "memory")
```

### Common Mistakes

**Mistake: using `asm()` outside `unsafe:`.**
```python
asm("hlt")    # [B-4] under --strict (not rejected by a default build)
```

**Mistake: omitting the `"memory"` clobber on a barrier.**
```python
unsafe:
    asm("")          # NOT a barrier — compiler can reorder across it
    asm("", "", "", "memory")    # correct compiler barrier
```

**Mistake: using the wrong constraint for output operands.**
```python
unsafe:
    mut val: u32 = 0
    asm("rdtsc", "\"a\"(val)", "", "")    # WRONG — "a" is an input constraint
    asm("rdtsc", "\"=a\"(val)", "", "")   # correct — "=a" is output
```

**Mistake: forgetting to declare all clobbered registers.**
If the assembly modifies a register you did not declare in the clobber list, the compiler may use that register for something else — producing wrong code with no warning.

### Best Practices

1. Wrap every `asm()` invocation in a named function (`rdtsc()`, `invlpg()`, `inb()`) so call sites are self-documenting.
2. Use `--emit c` to inspect the generated `__asm__` statements and verify they are correct before running.
3. Always include `"memory"` in the clobber list when the assembly accesses memory that the compiler might cache in a register.
4. Test inline assembly on all target platforms — constraints and instruction names are architecture-specific.

---

## Calling Hand-Written CUDA / HIP

### When to use

`std.gpu.Gpu` is CPU parallelism, and `@kernel` covers a small data-parallel subset. For GPU
code beyond that subset, compile CUDA or HIP kernels separately and call them via `extern "C"`.

### How it works

```python
# kernel.cu — compiled separately with nvcc:
# extern "C" void gpu_dot_product(float* a, float* b, float* result, int n);

extern "C":
    def gpu_dot_product(
        a:      Pointer[f32],
        b:      Pointer[f32],
        result: Pointer[f32],
        n:      int
    ) -> void

def main():
    mut n = 1024
    unsafe:
        mut a:      Pointer[f32] = alloc[f32](n)
        mut b:      Pointer[f32] = alloc[f32](n)
        mut result: Pointer[f32] = alloc[f32](1)
        # ... fill a and b ...
        gpu_dot_product(a, b, result, n)
        print(f"dot product = {result.read()}")
        dealloc(a)
        dealloc(b)
        dealloc(result)
```

Compile with:
```bash
nvcc -c kernel.cu -o kernel.o
tauraroc main.tr --link kernel.o -lcudart -lstdc++ --run
```

### Best Practices

1. Keep GPU kernel files (`.cu`, `.hip`) in a separate directory and compile them independently.
2. Declare only the `extern "C"` entry points in your Tauraro code — do not expose internal CUDA types.

---

## Inspecting Compiler Output

Use `--emit c` to see the C the compiler generates before passing it to GCC. This is essential for verifying that `asm()` contains the intended instructions.

```bash
tauraroc --emit c program.tr
```

Example output for `asm("pause")`:
```c
__asm__ volatile("pause");
```

---

## Full Example: Combining `std.gpu.Gpu`, `sizeof`, and `asm()`

```python
from std.gpu import Gpu

const KB = 1024
const MB = 1024 * KB

def parallel_square(n: int) -> List[int]:
    mut result: List[int] = []
    mut i = 0
    while i < n:
        result.append(i * i)
        i += 1
    return result

def rdtsc() -> int:
    mut lo: u32 = 0
    mut hi: u32 = 0
    unsafe:
        asm("rdtsc", "\"=a\"(lo), \"=d\"(hi)", "", "")
    return (hi as int << 32) | lo as int

def cpu_timing_demo() -> void:
    unsafe:
        asm("", "", "", "memory")    # compiler barrier before measurement
    mut start = rdtsc()
    # ... work to time ...
    mut end = rdtsc()
    print(f"cycles elapsed: {end - start}")

def main():
    print("--- sizeof ---")
    print(f"  sizeof(int)   = {sizeof(int)}")
    print(f"  sizeof(float) = {sizeof(float)}")
    print(f"  sizeof(bool)  = {sizeof(bool)}")
    print(f"  sizeof(char)  = {sizeof(char)}")

    print("--- parallel squares ---")
    mut squares = parallel_square(8)
    for x in squares:
        print(f"  {x}")

    print(f"--- gpu ({'openmp' if Gpu.has_openmp() else 'sequential'}, {Gpu.num_threads()} threads) ---")

    print("--- cpu timing ---")
    cpu_timing_demo()
```

---

Next: [Compiler Error Reference →](19_compiler_errors.md)
