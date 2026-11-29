# Decompilation coverage — Elevator Action Returns (maincpu)

**53.5% decompiled · 46.5% remaining**  
`█████████████████████░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 543 / 1600 | 92,500 / 172,914 | **53.5%** |
| …of which verified bit-exact vs MAME | 532 | 91,852 | 53.1% |
| **Remaining** | 1057 | 80,414 | **46.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 91/301 | 21,582 |  51.6% | `██████████░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 44/166 | 14,656 |  38.4% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 59/170 | 13,750 |  57.4% | `███████████░░░░░░░░░` |
| `0x0C0000` | 107/291 | 36,014 |  60.3% | `████████████░░░░░░░░` |
| `0x0D0000` | 9/16 | 2,290 |  83.7% | `█████████████████░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 8/14 | 8,940 |  88.2% | `██████████████████░░` |
| `0x130000` | 54/147 | 23,800 |  61.4% | `████████████░░░░░░░░` |
| `0x140000` | 51/126 | 14,634 |  57.2% | `███████████░░░░░░░░░` |
| `0x150000` | 82/233 | 18,432 |  41.9% | `████████░░░░░░░░░░░░` |
| `0x160000` | 23/71 | 4,800 |  53.5% | `███████████░░░░░░░░░` |
| `0x170000` | 15/40 | 12,420 |  24.6% | `█████░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
