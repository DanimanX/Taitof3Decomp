# Decompilation coverage — Elevator Action Returns (maincpu)

**19.9% decompiled · 80.1% remaining**  
`████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 169 / 1600 | 34,432 / 172,914 | **19.9%** |
| …of which verified bit-exact vs MAME | 159 | 33,748 | 19.5% |
| **Remaining** | 1431 | 138,482 | **80.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 27/301 | 21,582 |  11.1% | `██░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 11/166 | 14,656 |  14.1% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 23/170 | 13,750 |  36.8% | `███████░░░░░░░░░░░░░` |
| `0x0C0000` | 38/291 | 36,014 |  35.3% | `███████░░░░░░░░░░░░░` |
| `0x0D0000` | 3/16 | 2,290 |  43.6% | `█████████░░░░░░░░░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 2/14 | 8,940 |   5.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 20/147 | 23,800 |  22.6% | `█████░░░░░░░░░░░░░░░` |
| `0x140000` | 3/126 | 14,634 |   3.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 41/233 | 18,432 |  25.4% | `█████░░░░░░░░░░░░░░░` |
| `0x160000` | 1/71 | 4,800 |   2.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x170000` | 0/40 | 12,420 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
