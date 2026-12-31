# 23 — Casting with `as` (the complete reference)

`expr as T` converts a value to type `T`. Tauraro compiles to C, so `as` is either a **numeric
conversion** (`(long long)x`, `(double)x`, …) or a **zero-cost pointer reinterpretation**
(`(T*)x`) — never a checked conversion. This page lists **every** case where you need `as`,
**why**, and **what happens without it**. It matters most in the areas that touch raw
memory: FFI, systems programming, and bare-metal.

> Rule of thumb: Tauraro converts `int` to `float` for you but never `float` to `int`, and it
> rejects a `str` or a container where a `Pointer` is expected. Conversions between pointer types,
> and between pointers and integers, are **not** all checked by Tauraro itself: some are left to the
> C compiler, which the build runs with warnings off. Write the `as` anyway.

---

## Quick reference

| Cast | Required? | Without the cast |
|---|---|---|
| `str as Pointer[char]` (pass a string to C `char*`) | **Required** | `[E-5]`: expects `Pointer`, given a str |
| `Pointer[A] as Pointer[B]` (reinterpret) | Recommended | Accepted at a call or typed assignment; **not diagnosed** |
| `fn as Pointer[void]` (pass a function as a callback) | **Required** | `[C-1]` |
| `p as Pointer[void]` / `vp as Pointer[T]` (FFI userdata / handles) | Optional | Converts implicitly, as `void*` does in C; the cast documents intent |
| `p as usize` (address as integer: log, align) | **Required** for `%`/`&` on an address | `[C-1]` |
| `addr as Pointer[T]` (integer → pointer, e.g. MMIO) | **Required** to use the value as a pointer | `addr.read()` is `[E-6]`; a bare integer-to-pointer assignment is left to the C compiler (GCC 13 accepts it, Clang rejects it) |
| `List/Vec as Pointer[T]` (decay to the data array) | **Required** | `[E-5]`: expects `Pointer`, given a List |
| `x as u8`/`as i32` (narrowing an integer) | Recommended | Compiles and truncates silently; the cast makes it explicit |
| `y as int` (float → int) | **Required** | `[E-5]`: a float is never truncated implicitly |
| `x as float` (int → float) | Optional | Converted implicitly |

Everything below expands these rows with snippets.

---

## 1. Numbers

Integer → float and integer widening are **implicit**. Float → integer is not: write `as int`
(or `int(x)`).

```python
mut i = 10
mut f = 3.9
print(i + (f as int))        # 13 — `as int` truncates toward zero (3.9 -> 3)
print((i as float) / 4.0)    # 2.5 — widen before dividing, else integer division

mut big = 300
mut b = big as u8            # 44  — explicit two's-complement narrowing (300 & 0xFF)
```

- `float as int` **truncates** (never rounds). Passing a `float` where an `int` is expected, or
  `mut x: int = 3.9`, is `[E-5]`.
- Narrowing to `u8`/`i16`/`u32`/… is modular truncation. A constant that doesn't fit
  (`mut c: u8 = 300`) also compiles, without a warning, and holds 44.

## 2. `str` ↔ `Pointer[char]` (FFI strings) — **required**

A Tauraro `str` is a reference-counted `TrStr` *struct*, not a bare `char*`. To hand a string to a
C function taking `char*`/`Pointer[char]`, extract the buffer with `as Pointer[char]`:

```python
extern "C":
    def c_log(msg: Pointer[char]) -> c_int

mut s = "hello"
c_log(s as Pointer[char])       # OK — passes the underlying char*
# c_log(s)                      # ERROR [E-5]: expects 'Pointer' but is given a str
```

The reverse, `ptr as str`, gives a **borrowed** view of a C string: Tauraro never frees it. For a
`malloc`'d buffer returned by C, copy it and then free the original:

```python
unsafe:
    mut buf: Pointer[char] = read_c_buffer()   # C gave us a malloc'd char*
    mut owned = "" + (buf as str)              # copy into an owned str
    free(buf as Pointer[void])                 # extern "C" free; `as str` alone would leak it
```

> **Lifetime caveat:** `s as Pointer[char]` **borrows** the string's buffer. Keep `s` alive for as
> long as C holds the pointer — if `s` is dropped, the `char*` dangles.

## 3. Pointer ↔ pointer (reinterpret)

Different `Pointer[T]` types are distinct C pointer types. Tauraro does **not** reject passing or
assigning one as another, so a mistake here goes unreported. Write the `as` to make the
reinterpretation visible:

```python
unsafe:
    mut p = alloc[int](4)
    mut bytes = p as Pointer[u8]     # view the ints as raw bytes
    # sink_expecting_u8(p)           # also compiles: the mismatch is not diagnosed
    dealloc(p)
```

This is the workhorse of `Pointer[void]` type-erasure at FFI boundaries:

```python
extern "C":
    def register(cb: Pointer[void], userdata: Pointer[void])

register(on_event as Pointer[void], (&state) as Pointer[void])   # erase to void*
# … and cast back inside the callback:  mut s = ud as Pointer[State]
```

## 4. Pointer ↔ integer (`usize`) — addresses, null checks, alignment

`as usize` turns a pointer into its raw address so you can compare, log, or align it. `usize as
Pointer[T]` goes back — this is how you reach a fixed hardware address (see bare-metal below).

```python
unsafe:
    mut p = alloc[int](8)
    if p as usize == 0 as usize:      # null check (the idiom; `0 as usize` keeps both sides usize)
        return
    mut aligned = (p as usize) & (0 as usize - 16 as usize)   # align down to 16
    print(f"addr = {p as usize}")
    dealloc(p)
```

- A plain `p == 0` also compiles; `p as usize == 0 as usize` states the integer comparison
  explicitly.
- **Arithmetic** on an address (`%`, `&`, `<<`) requires `as usize` first (`[C-1]` otherwise).

## 5. Function → `Pointer[void]` (callbacks) — **required**

A top-level function is a C function; pass it to a C callback slot with `as Pointer[void]` (see
`17_extern_and_ffi.md` → *Passing callbacks to C*):

```python
run_events(on_event as Pointer[void], (&acc) as Pointer[void], 1, 2, 3)
#          ^ function as void*        ^ state as void*
```

## 6. Containers → `Pointer[T]` (decay) — **required**

A `List[T]`/`Vec[T]` decays to its underlying data array with `as Pointer[T]`, for handing a
buffer to C:

```python
mut xs: Vec[u8] = make_buffer()
c_write(fd, xs as Pointer[u8], xs.len)     # passes xs->data
```

## 7. `c_*` FFI scalars

The `c_*` ABI-exact types (`c_int`, `c_long`, …) print like any other integer; no cast is needed:

```python
mut sec = tv.tv_sec        # c_long
print(sec)                 # OK
```

Their normal use (FFI signatures, struct-layout matching) needs no cast either.

---

## Systems programming

```python
# Reinterpret a struct as bytes for hashing / serialization:
unsafe:
    mut hdr = Header()
    mut raw = (&hdr) as Pointer[u8]
    mut i = 0
    while i < sizeof(Header):
        checksum = checksum ^ (raw.offset(i).read() as int)
        i = i + 1
```

- `(&hdr) as Pointer[u8]` — address-of + reinterpret to a byte pointer (`Pointer[Header]` and `Pointer[u8]` are different types; see section 3).
- `.read() as int` — a `u8` read widened to `int` for arithmetic (recommended for clarity).

## FFI

Everything in sections 2–7 is FFI. The three you will hit constantly:
1. `str as Pointer[char]` to pass strings,
2. `something as Pointer[void]` to mark type erasure at the boundary (and `void_ptr as Pointer[T]` to recover the type),
3. `fn as Pointer[void]` for callbacks.

Match integer widths with the `c_*` family (`c_int`, `c_size_t`, …) so you rarely need integer
casts across the boundary — see `17_extern_and_ffi.md`.

## Bare-metal / MMIO

Memory-mapped registers live at fixed addresses. Turn the address into a pointer with `as
Pointer[T]`, then read/write in `unsafe:`:

```python
# GPIO output register at a fixed address
def gpio_set(pin: int):
    unsafe:
        mut reg = 0x40020014 as Pointer[u32]   # integer -> MMIO pointer (REQUIRED)
        reg.write(reg.read() | (1 as u32 << pin))
```

- `0x40020014 as Pointer[u32]` — the integer→pointer cast is what makes MMIO possible; there is no
  other way to name a fixed address. Under `--no-heap`/`--freestanding` this is the standard idiom.
- Combine with `@value_type` + `Bits[T; N]` (see `17_extern_and_ffi.md`) to model register layouts,
  and `volatile`-style access via `.read()`/`.write()`.

---

## Who reports a missing cast

- **Tauraro's type checker** (`[E-5]`, `[E-6]`): `str` or a container where a `Pointer` is expected,
  float where an int is expected, method calls on an integer address.
- **Late, from the C compiler** (`[C-1]`): a function name used as a pointer, `%`/`&` on a pointer.
- **Nobody**: one `Pointer[A]` used as `Pointer[B]`. The generated C is built with `-w`.

Because these are **zero-cost reinterpretations**, the compiler inserts no runtime checks — an
incorrect cast (wrong target type, an integer that isn't a valid address, a borrowed `char*` whose
string was dropped) is undefined behavior, exactly like C. The cast itself compiles anywhere, but
every *use* of the resulting pointer (`read`/`write`/`offset`) requires an `unsafe:` block
(`[P-1]`/`[P-2]`; see `14_unsafe_and_pointers.md`). Keep casts at
the FFI/hardware boundary and convert back to safe types (`str`, `@value_type`, `Box[T]`) as soon
as you're back in normal Tauraro code.

## See also

- [14 — Unsafe and Pointers](14_unsafe_and_pointers.md) — `unsafe:`, `Pointer[T]`, `alloc`/`dealloc`.
- [17 — Extern and FFI](17_extern_and_ffi.md) — `c_*` types, struct layout, callbacks.
- [22 — Compiling & Cross-Compilation](22_compiling_and_cross_compilation.md) — `--no-heap`, bare-metal.


> Float to integer casts (`f as int`, `int(f)`, `f as u8`) are defined: NaN becomes 0 and out-of-range values saturate to the target type's min/max. String indexing `s[i]` is bounds-checked and traps like `List` indexing.
