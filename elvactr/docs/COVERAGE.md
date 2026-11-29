# Decompilation coverage — Elevator Action Returns (maincpu)

**77.4% decompiled · 22.6% remaining**  
`███████████████████████████████░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 990 / 1600 | 133,844 / 172,914 | **77.4%** |
| …of which verified bit-exact vs MAME | 984 | 133,600 | 77.3% |
| **Remaining** | 610 | 39,070 | **22.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 168/301 | 21,582 |  79.9% | `████████████████░░░░` |
| `0x010000` | 15/22 | 1,458 |  52.8% | `███████████░░░░░░░░░` |
| `0x0A0000` | 102/166 | 14,656 |  68.6% | `██████████████░░░░░░` |
| `0x0B0000` | 102/170 | 13,750 |  75.8% | `███████████████░░░░░` |
| `0x0C0000` | 165/291 | 36,014 |  74.6% | `███████████████░░░░░` |
| `0x0D0000` | 14/16 | 2,290 |  98.1% | `████████████████████` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 12/14 | 8,940 |  98.5% | `████████████████████` |
| `0x130000` | 103/147 | 23,800 |  86.0% | `█████████████████░░░` |
| `0x140000` | 86/126 | 14,634 |  74.1% | `███████████████░░░░░` |
| `0x150000` | 160/233 | 18,432 |  71.2% | `██████████████░░░░░░` |
| `0x160000` | 34/71 | 4,800 |  88.2% | `██████████████████░░` |
| `0x170000` | 29/40 | 12,420 |  70.5% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
