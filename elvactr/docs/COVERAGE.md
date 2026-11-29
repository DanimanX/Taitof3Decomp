# Decompilation coverage — Elevator Action Returns (maincpu)

**79.4% decompiled · 20.6% remaining**  
`████████████████████████████████░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1034 / 1600 | 137,322 / 172,914 | **79.4%** |
| …of which verified bit-exact vs MAME | 1028 | 137,078 | 79.3% |
| **Remaining** | 566 | 35,592 | **20.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 185/301 | 21,582 |  83.9% | `█████████████████░░░` |
| `0x010000` | 16/22 | 1,458 |  55.3% | `███████████░░░░░░░░░` |
| `0x0A0000` | 106/166 | 14,656 |  69.6% | `██████████████░░░░░░` |
| `0x0B0000` | 106/170 | 13,750 |  77.4% | `███████████████░░░░░` |
| `0x0C0000` | 168/291 | 36,014 |  75.9% | `███████████████░░░░░` |
| `0x0D0000` | 14/16 | 2,290 |  98.1% | `████████████████████` |
| `0x0E0000` | 3/3 | 138 | 100.0% | `████████████████████` |
| `0x120000` | 13/14 | 8,940 |  98.8% | `████████████████████` |
| `0x130000` | 105/147 | 23,800 |  88.1% | `██████████████████░░` |
| `0x140000` | 90/126 | 14,634 |  77.9% | `████████████████░░░░` |
| `0x150000` | 162/233 | 18,432 |  73.3% | `███████████████░░░░░` |
| `0x160000` | 35/71 | 4,800 |  88.8% | `██████████████████░░` |
| `0x170000` | 31/40 | 12,420 |  71.4% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
