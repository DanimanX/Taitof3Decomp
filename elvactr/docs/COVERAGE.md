# Decompilation coverage — Elevator Action Returns (maincpu)

**76.1% decompiled · 23.9% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 937 / 1600 | 131,574 / 172,914 | **76.1%** |
| …of which verified bit-exact vs MAME | 931 | 131,330 | 76.0% |
| **Remaining** | 663 | 41,340 | **23.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 157/301 | 21,582 |  77.9% | `████████████████░░░░` |
| `0x010000` | 6/22 | 1,458 |  38.0% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 94/166 | 14,656 |  67.1% | `█████████████░░░░░░░` |
| `0x0B0000` | 97/170 | 13,750 |  74.3% | `███████████████░░░░░` |
| `0x0C0000` | 156/291 | 36,014 |  73.0% | `███████████████░░░░░` |
| `0x0D0000` | 13/16 | 2,290 |  97.1% | `███████████████████░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 12/14 | 8,940 |  98.5% | `████████████████████` |
| `0x130000` | 99/147 | 23,800 |  85.4% | `█████████████████░░░` |
| `0x140000` | 85/126 | 14,634 |  74.0% | `███████████████░░░░░` |
| `0x150000` | 155/233 | 18,432 |  68.8% | `██████████████░░░░░░` |
| `0x160000` | 34/71 | 4,800 |  88.2% | `██████████████████░░` |
| `0x170000` | 29/40 | 12,420 |  70.5% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
