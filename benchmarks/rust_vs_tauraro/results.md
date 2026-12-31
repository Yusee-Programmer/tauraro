# Rust vs Tauraro -- borrow / zero-copy hot paths

Tauraro uses explicit borrow/own/lifetime annotations, built --strict (borrows
compile-time proven; proven borrows elide ARC). Lower is better. See README.md
for the case descriptions and honest interpretation.

Measured 2026-12-27 at `8cc71eab` (median of 5 runs; Peak RSS via `wait4` `ru_maxrss`;
`rustc 1.85.1 -O -C panic=abort` vs `tauraroc --strict --emit c` + `gcc 14.2.0 -O2`).

| Case | Rust time (ms) | Rust peak (KB) | Tauraro time (ms) | Tauraro peak (KB) |
|------|---------------:|---------------:|------------------:|------------------:|
| str_view | 0 | 3704 | 1 | 3460 |
| enum_payload | 2 | 6800 | 2 | 4744 |
| class_field | 41 | 2108 | 20 | 1524 |
| list_sum | 21 | 2156 | 16 | 1660 |
| dict_borrow | 69 | 2272 | 15 | 1644 |
| value_dict | 23 | 2268 | 17 | 1516 |
| iface_call | 12 | 2084 | 9 | 1508 |

> **Correction (2026-12-31):** `dict_borrow.rs` uses std's SipHash and does a second lookup per key, while Tauraro's `Dict` uses FNV-1a and tauraroc lowers the `keys()` + `get(k)` loop to a direct node read. Against [`dict_borrow_fair.rs`](dict_borrow_fair.rs) (FNV-1a + `d.values()`) Rust is faster: 67M vs 170M Callgrind instructions, 6 vs 21 ms. See [../results.md](../results.md#fairness-corrections-2026-12-31).
