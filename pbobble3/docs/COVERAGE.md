# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**33.4% decompiled · 66.6% remaining**  
`█████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 616 / 1632 | 52,930 / 158,688 | **33.4%** |
| …of which verified bit-exact vs MAME | 436 | 38,140 | 24.0% |
| **Remaining** | 1016 | 105,758 | **66.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 95/343 | 29,434 |  18.2% | `████░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 20/118 | 7,508 |   9.3% | `██░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/40 | 4,038 |   1.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 23/125 | 15,368 |   5.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 139/291 | 16,578 |  45.3% | `█████████░░░░░░░░░░░` |
| `0x090000` | 155/279 | 17,656 |  52.9% | `███████████░░░░░░░░░` |
| `0x0A0000` | 107/249 | 43,814 |  40.2% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 75/147 | 22,218 |  51.7% | `██████████░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
