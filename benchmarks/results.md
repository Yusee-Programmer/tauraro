# Tauraro Benchmark Results

Freshly measured at commit `8cc71eab` (median of 5 runs per binary; Peak RSS via `wait4` `ru_maxrss`). Lower is better in every column.

- **OS:** Linux x86_64 (Intel(R) Xeon(R) Processor, 8 cores)
- **Date (UTC+1):** 2026-12-27
- **Compiler:** `./tauraroc` (`8cc71eab`, byte-identical self-host verified)
- **C:** gcc (Debian 14.2.0-19) 14.2.0
- **Rust:** rustc 1.85.1 (4eb161250 2025-03-15)

## Core 10 — Wall time (seconds, `TIME_MS` median of 5)

Flags: C `gcc -O3 -lm`, Rust `rustc -C opt-level=3 -C target-cpu=native`, Tauraro `tauraroc -O3`.

| Benchmark | C (s) | Rust (s) | Tauraro (s) | Tau/C | Tau/Rust |
|-----------|------:|---------:|------------:|------:|---------:|
| 1 - Integer Sum | 0.000 | 0.000 | 0.000 | -- | -- |
| 2 - Fibonacci | 0.319 | 0.313 | 0.314 | 0.98x | 1.00x |
| 3 - Float Multiply | 1.256 | 1.257 | 1.262 | 1.00x | 1.00x |
| 4 - XOR Shift PRNG | 1.882 | 1.882 | 1.884 | 1.00x | 1.00x |
| 5 - Newton Sqrt | 6.843 | 6.717 | 6.719 | 0.98x | 1.00x |
| 6 - Mandelbrot | 0.436 | 0.429 | 0.438 | 1.00x | 1.02x |
| 7 - Sieve 50M | 0.231 | 0.219 | 0.218 | 0.94x | 1.00x |
| 8 - N-Body 3b | 0.292 | 0.259 | 0.272 | 0.93x | 1.05x |
| 9 - Collatz 10M | 2.846 | 1.863 | 1.845 | 0.65x | 0.99x |
| 10 - MatMul 400x400 | 0.015 | 0.014 | 0.014 | 0.93x | 1.00x |

## Core 10 — Peak resident memory (KB, `wait4` median of 5)

| Benchmark | C (KB) | Rust (KB) | Tauraro (KB) | Tau/C | Tau/Rust |
|-----------|-------:|----------:|-------------:|------:|---------:|
| 1 - Integer Sum | 1488 | 2072 | 1692 | 1.14x | 0.82x |
| 2 - Fibonacci | 1460 | 2068 | 1672 | 1.15x | 0.81x |
| 3 - Float Multiply | 1512 | 2088 | 1540 | 1.02x | 0.74x |
| 4 - XOR Shift PRNG | 1604 | 2064 | 1648 | 1.03x | 0.80x |
| 5 - Newton Sqrt | 1516 | 2128 | 1700 | 1.12x | 0.80x |
| 6 - Mandelbrot | 1472 | 2068 | 1608 | 1.09x | 0.78x |
| 7 - Sieve 50M | 50108 | 50908 | 50424 | 1.01x | 0.99x |
| 8 - N-Body 3b | 1624 | 2080 | 1668 | 1.03x | 0.80x |
| 9 - Collatz 10M | 1604 | 2052 | 1536 | 0.96x | 0.75x |
| 10 - MatMul 400x400 | 5048 | 5864 | 5496 | 1.09x | 0.94x |

## `memreuse` (5 benchmarks) — Rust `-C opt-level=3` vs Tauraro `-O2`

| Benchmark | Rust (ms) | Tau (ms) | Rust Ir (1/10) | Tau Ir (1/10) | Rust RSS (KB) | Tau RSS (KB) |
|-----------|----------:|---------:|---------------:|--------------:|--------------:|-------------:|
| obj_churn | 265 | 0 | 459,331,520 | 256,766 | 2040 | 1524 |
| tree | 122 | 80 | 153,279,622 | 110,851,267 | 6184 | 5628 |
| linked | 117 | 99 | 72,788,691 | 35,436,422 | 2964 | 2424 |
| str_build | 137 | 89 | 195,776,589 | 113,601,747 | 2052 | 1632 |
| list_objs | 249 | 145 | 448,764,653 | 208,583,729 | 2196 | 1780 |

## `rust_vs_tauraro` (7 benchmarks) — Rust `-O -C panic=abort` vs Tauraro `--strict -O2`

See [rust_vs_tauraro/results.md](rust_vs_tauraro/results.md) (all 7 win on Peak RSS and external wall clock).

| Benchmark | Rust (ms) | Tau (ms) | Rust ext (ms) | Tau ext (ms) | Rust RSS (KB) | Tau RSS (KB) |
|-----------|----------:|---------:|--------------:|-------------:|--------------:|-------------:|
| str_view | 0 | 1 | 1.558 | 1.463 | 3704 | 3460 |
| enum_payload | 2 | 2 | 3.506 | 2.164 | 6800 | 4744 |
| class_field | 41 | 20 | 42.361 | 20.055 | 2108 | 1524 |
| list_sum | 21 | 16 | 22.127 | 17.403 | 2156 | 1660 |
| dict_borrow | 69 | 15 | 70.393 | 15.836 | 2272 | 1644 |
| value_dict | 23 | 17 | 24.125 | 17.328 | 2268 | 1516 |
| iface_call | 12 | 9 | 13.155 | 9.082 | 2084 | 1508 |

## `vs_rust` (5 benchmarks) — Rust `-C opt-level=3` vs Tauraro default `-O2`

| Benchmark | Rust (ms) | Tau -O2 (ms) | Tau -O3 (ms) | Rust RSS (KB) | Tau RSS (KB) |
|-----------|----------:|-------------:|-------------:|--------------:|-------------:|
| compute_nbody | 205 | 285 | 276 | 2000 | 1676 |
| map_wordfreq | 114 | 98 | 93 | 2864 | 2280 |
| parse_csv | 74 | 54 | 52 | 57976 | 52904 |
| threads_chan | 118 | 91 | 79 | 2388 | 1896 |
| mutex_counter | 128 | 110 | 113 | 2316 | 1892 |

## Fairness corrections (2026-12-31)

Two head-to-heads above compared Tauraro with non-idiomatic Rust. Re-measured with Callgrind
instruction counts (`Ir`, load-independent; Rust built with `-C opt-level=3 -C target-cpu=x86-64-v3`,
because valgrind cannot decode the AVX-512 instructions `target-cpu=native` emits on this CPU and stops
counting early), rustc 1.97.0, Tauraro at master:

| Benchmark | Rust as above | Fair Rust | Tauraro | Verdict |
|-----------|--------------:|----------:|--------:|---------|
| `obj_churn` | 5,220M Ir (`Box` + `#[inline(never)]`) | 0.46M Ir (plain struct, [`obj_churn_idiomatic.rs`](memreuse/obj_churn_idiomatic.rs) without `black_box`) | 0.41M Ir | **tie**: both keep the object off the heap and fold the loop |
| `dict_borrow` | 974M Ir (SipHash, one lookup per key) | 67M Ir (FNV-1a, `d.values()`, [`dict_borrow_fair.rs`](rust_vs_tauraro/dict_borrow_fair.rs)) | 170M Ir | **loss**: fair Rust runs 2.5x fewer instructions (wall clock 6 vs 21 ms) |

- `obj_churn` shows Tauraro's escape analysis (a factory-built class instance that never escapes is not
  heap-allocated), which matches what idiomatic Rust gets from a value type; it is not a win over Rust.
- Tauraro's `Dict` hashes with FNV-1a, which is fast but not resistant to hash flooding; Rust's default
  SipHash is. The fair comparison uses the same hash family on both sides.
- Peak RSS was not re-measured for the fair variants.
- With these two corrected, the wall-time tally below is **14 strict wins, 9 ties, 4 losses** (was 16/8/3).

## Summary across all 27 head-to-head benchmarks vs Rust

- **Peak RSS:** **27 / 27 wins** (100%) against the Rust versions measured at the time (not re-measured for the two fair variants).
- **`memreuse` Callgrind `Ir_small`:** **4 / 5 wins, 1 tie** (`obj_churn` ties idiomatic Rust; see Fairness corrections).
- **Wall time (`TIME_MS`):** **14 strict wins, 9 ties/parity, 4 losses** after the fairness corrections (originally reported as 16 / 8 / 3 against the non-idiomatic `obj_churn` and `dict_borrow` Rust):
  - **Strict wins (14):** `7_sieve` (218 vs 219 ms), `9_collatz` (1845 vs 1863 ms), 4 `memreuse` (not `obj_churn`, a tie), `class_field`, `list_sum`, `value_dict`, `iface_call`, `map_wordfreq`, `parse_csv`, `threads_chan`, `mutex_counter`.
  - **Ties/parity (9):** `obj_churn` (vs idiomatic Rust, 0.41M vs 0.46M Ir), `1_sum` (0 vs 0; ext 0.535 vs 0.650 ms), `10_matmul` (14 vs 14; ext 14.371 vs 15.333 ms), `enum_payload` (2 vs 2; ext 2.164 vs 3.506 ms), `str_view` (1 vs 0; ext 1.463 vs 1.558 ms), `2_fibonacci` (314 vs 313 ms, +0.3%), `3_float_mul` (1262 vs 1257 ms, +0.4%), `4_xorshift` (1884 vs 1882 ms, +0.1%), `5_newton` (6719 vs 6717 ms, +0.03%).
  - **Losses (4):** `dict_borrow` (vs fair Rust: FNV + `values()`, 67M vs 170M Ir), `6_mandelbrot` (438 vs 429 ms, +2.1%; `gcc -O3` C is 436 ms), `8_nbody` (272 vs 259 ms, +5.0%; `gcc -O3` C is 292 ms), `compute_nbody` (285 vs 205 ms at `-O2`, 276 vs 206 ms at `-O3`). All 3 are pure IEEE-754 floating-point codegen gaps between GCC 14.2 (`-ffp-contract=off`, required for exact `6_mandelbrot` checksum `138147`) and LLVM/rustc.

_`Tau/C` and `Tau/Rust` are ratios: < 1.00x means Tauraro is faster / leaner._
