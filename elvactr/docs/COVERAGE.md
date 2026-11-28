# Decompilation coverage — Elevator Action Returns (maincpu)

**15.9% decompiled · 84.1% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 97 / 1600 | 27,552 / 172,914 | **15.9%** |
| …of which verified bit-exact vs MAME | 91 | 27,134 | 15.7% |
| **Remaining** | 1503 | 145,362 | **84.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 17/301 | 21,582 |   5.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 8/166 | 14,656 |  11.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 14/170 | 13,750 |  28.7% | `██████░░░░░░░░░░░░░░` |
| `0x0C0000` | 30/291 | 36,014 |  33.1% | `███████░░░░░░░░░░░░░` |
| `0x0D0000` | 3/16 | 2,290 |  43.6% | `█████████░░░░░░░░░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 1/14 | 8,940 |   4.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 13/147 | 23,800 |  18.9% | `████░░░░░░░░░░░░░░░░` |
| `0x140000` | 1/126 | 14,634 |   1.9% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 10/233 | 18,432 |  14.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x160000` | 0/71 | 4,800 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x170000` | 0/40 | 12,420 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
