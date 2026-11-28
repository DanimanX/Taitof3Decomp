# Decompilation coverage — Elevator Action Returns (maincpu)

**19.1% decompiled · 80.9% remaining**  
`████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 149 / 1600 | 33,080 / 172,914 | **19.1%** |
| …of which verified bit-exact vs MAME | 140 | 32,474 | 18.8% |
| **Remaining** | 1451 | 139,834 | **80.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 24/301 | 21,582 |   9.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 11/166 | 14,656 |  14.1% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 22/170 | 13,750 |  36.0% | `███████░░░░░░░░░░░░░` |
| `0x0C0000` | 35/291 | 36,014 |  34.8% | `███████░░░░░░░░░░░░░` |
| `0x0D0000` | 3/16 | 2,290 |  43.6% | `█████████░░░░░░░░░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 2/14 | 8,940 |   5.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 19/147 | 23,800 |  22.0% | `████░░░░░░░░░░░░░░░░` |
| `0x140000` | 3/126 | 14,634 |   3.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 30/233 | 18,432 |  22.7% | `█████░░░░░░░░░░░░░░░` |
| `0x160000` | 0/71 | 4,800 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x170000` | 0/40 | 12,420 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
