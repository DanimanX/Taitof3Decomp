# Decompilation coverage — Elevator Action Returns (maincpu)

**91.4% decompiled · 8.6% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1457 / 1600 | 158,026 / 172,914 | **91.4%** |
| …of which verified bit-exact vs MAME | 1451 | 157,780 | 91.2% |
| **Remaining** | 143 | 14,888 | **8.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 268/301 | 21,582 |  93.6% | `███████████████████░` |
| `0x010000` | 17/22 | 1,458 |  55.4% | `███████████░░░░░░░░░` |
| `0x0A0000` | 155/166 | 14,656 |  82.9% | `█████████████████░░░` |
| `0x0B0000` | 156/170 | 13,750 |  94.3% | `███████████████████░` |
| `0x0C0000` | 257/291 | 36,014 |  90.0% | `██████████████████░░` |
| `0x0D0000` | 16/16 | 2,290 | 100.0% | `████████████████████` |
| `0x0E0000` | 3/3 | 138 | 100.0% | `████████████████████` |
| `0x120000` | 14/14 | 8,940 | 100.0% | `████████████████████` |
| `0x130000` | 138/147 | 23,800 |  96.8% | `███████████████████░` |
| `0x140000` | 113/126 | 14,634 |  88.2% | `██████████████████░░` |
| `0x150000` | 216/233 | 18,432 |  88.3% | `██████████████████░░` |
| `0x160000` | 70/71 | 4,800 |  99.8% | `████████████████████` |
| `0x170000` | 34/40 | 12,420 |  89.4% | `██████████████████░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
