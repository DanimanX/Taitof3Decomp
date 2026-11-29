# Decompilation coverage — Elevator Action Returns (maincpu)

**66.8% decompiled · 33.2% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 730 / 1600 | 115,422 / 172,914 | **66.8%** |
| …of which verified bit-exact vs MAME | 719 | 114,886 | 66.4% |
| **Remaining** | 870 | 57,492 | **33.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 119/301 | 21,582 |  62.7% | `█████████████░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 66/166 | 14,656 |  55.2% | `███████████░░░░░░░░░` |
| `0x0B0000` | 76/170 | 13,750 |  67.3% | `█████████████░░░░░░░` |
| `0x0C0000` | 129/291 | 36,014 |  68.3% | `██████████████░░░░░░` |
| `0x0D0000` | 12/16 | 2,290 |  95.8% | `███████████████████░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 11/14 | 8,940 |  98.1% | `████████████████████` |
| `0x130000` | 90/147 | 23,800 |  83.4% | `█████████████████░░░` |
| `0x140000` | 66/126 | 14,634 |  65.5% | `█████████████░░░░░░░` |
| `0x150000` | 114/233 | 18,432 |  56.9% | `███████████░░░░░░░░░` |
| `0x160000` | 27/71 | 4,800 |  82.6% | `█████████████████░░░` |
| `0x170000` | 20/40 | 12,420 |  41.0% | `████████░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
