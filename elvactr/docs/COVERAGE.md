# Decompilation coverage — Elevator Action Returns (maincpu)

**95.6% decompiled · 4.4% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1551 / 1600 | 165,354 / 172,914 | **95.6%** |
| …of which verified bit-exact vs MAME | 1545 | 165,108 | 95.5% |
| **Remaining** | 49 | 7,560 | **4.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 290/301 | 21,582 |  97.2% | `███████████████████░` |
| `0x010000` | 21/22 | 1,458 |  99.3% | `████████████████████` |
| `0x0A0000` | 158/166 | 14,656 |  84.4% | `█████████████████░░░` |
| `0x0B0000` | 169/170 | 13,750 |  99.9% | `████████████████████` |
| `0x0C0000` | 285/291 | 36,014 |  97.7% | `████████████████████` |
| `0x0D0000` | 16/16 | 2,290 | 100.0% | `████████████████████` |
| `0x0E0000` | 3/3 | 138 | 100.0% | `████████████████████` |
| `0x120000` | 14/14 | 8,940 | 100.0% | `████████████████████` |
| `0x130000` | 146/147 | 23,800 |  99.3% | `████████████████████` |
| `0x140000` | 119/126 | 14,634 |  90.6% | `██████████████████░░` |
| `0x150000` | 226/233 | 18,432 |  94.9% | `███████████████████░` |
| `0x160000` | 70/71 | 4,800 |  99.8% | `████████████████████` |
| `0x170000` | 34/40 | 12,420 |  89.4% | `██████████████████░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
