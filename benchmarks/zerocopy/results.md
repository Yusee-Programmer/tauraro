# Zero-copy vs ARC -- benchmark results

ARC variant = by-value / copying. Zero-copy variant = ref borrows / StrView /
borrowed payloads, compiled with --strict. Lower is better in every column.

Measured 2026-12-27 at `8cc71eab` (median of 5 runs; Peak RSS via `wait4` `ru_maxrss`;
`gcc 14.2.0 -O2`; live counts from `-DTAURARO_MEMCOUNT`).

| Case | Variant | Time (ms) | Peak (KB) | Live allocs | Live strs |
|------|---------|----------:|----------:|------------:|----------:|
| str_view | arc | 44 | 104788 | 100004 | 100001 |
| str_view | zc | 1 | 3476 | 2 | 1 |
| str_pass | arc | 78 | 1524 | 2 | 1 |
| str_pass | zc | 78 | 1632 | 2 | 1 |
| list_iter | arc | 1 | 1808 | 1003 | 1000 |
| list_iter | zc | 2 | 1792 | 1003 | 1000 |
| class_pass | arc | 28 | 1596 | 3 | 1 |
| class_pass | zc | 41 | 1672 | 3 | 1 |
| enum_payload | arc | 15 | 22028 | 200001 | 200000 |
| enum_payload | zc | 1 | 4852 | 1 | 0 |
| dict_pass | arc | 6 | 1804 | 1497 | 500 |
| dict_pass | zc | 6 | 1804 | 1497 | 500 |
| interface | arc | 63 | 1524 | 3 | 1 |
| interface | zc | 68 | 1516 | 3 | 1 |

## Ratio (ARC / Zero-copy) -- higher means zero-copy wins more

| Case | Speedup | Mem ratio | Strs ratio |
|------|--------:|----------:|-----------:|
| str_view | 44.00x | 30.15x | 100001.00x |
| str_pass | 1.00x | 0.93x | 1.00x |
| list_iter | 0.50x | 1.01x | 1.00x |
| class_pass | 0.68x | 0.95x | 1.00x |
| enum_payload | 15.00x | 4.54x | -x |
| dict_pass | 1.00x | 1.00x | 1.00x |
| interface | 0.93x | 1.01x | 1.00x |
