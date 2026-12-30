# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**73.8% decompiled · 26.2% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1080 / 1632 | 117,170 / 158,688 | **73.8%** |
| …of which verified bit-exact vs MAME | 837 | 99,104 | 62.5% |
| **Remaining** | 552 | 41,518 | **26.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 180/343 | 29,434 |  44.8% | `█████████░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 78/118 | 7,508 |  67.8% | `██████████████░░░░░░` |
| `0x050000` | 11/40 | 4,038 |  25.8% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 81/125 | 15,368 |  76.6% | `███████████████░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 208/291 | 16,578 |  77.7% | `████████████████░░░░` |
| `0x090000` | 208/279 | 17,656 |  81.2% | `████████████████░░░░` |
| `0x0A0000` | 197/249 | 43,814 |  89.8% | `██████████████████░░` |
| `0x0B0000` | 117/147 | 22,218 |  87.8% | `██████████████████░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
