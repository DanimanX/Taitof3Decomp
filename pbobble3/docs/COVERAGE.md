# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**32.9% decompiled · 67.1% remaining**  
`█████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 602 / 1632 | 52,284 / 158,688 | **32.9%** |
| …of which verified bit-exact vs MAME | 422 | 37,504 | 23.6% |
| **Remaining** | 1030 | 106,404 | **67.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 94/343 | 29,434 |  18.0% | `████░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 18/118 | 7,508 |   8.1% | `██░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/40 | 4,038 |   1.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 22/125 | 15,368 |   5.4% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 132/291 | 16,578 |  43.4% | `█████████░░░░░░░░░░░` |
| `0x090000` | 153/279 | 17,656 |  52.4% | `██████████░░░░░░░░░░` |
| `0x0A0000` | 107/249 | 43,814 |  40.2% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 74/147 | 22,218 |  51.5% | `██████████░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
