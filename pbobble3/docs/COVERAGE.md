# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**45.3% decompiled · 54.7% remaining**  
`██████████████████░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 895 / 1632 | 71,934 / 158,688 | **45.3%** |
| …of which verified bit-exact vs MAME | 675 | 55,144 | 34.7% |
| **Remaining** | 737 | 86,754 | **54.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 150/343 | 29,434 |  30.5% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 68/118 | 7,508 |  49.6% | `██████████░░░░░░░░░░` |
| `0x050000` | 7/40 | 4,038 |   9.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 56/125 | 15,368 |  21.7% | `████░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 187/291 | 16,578 |  63.9% | `█████████████░░░░░░░` |
| `0x090000` | 190/279 | 17,656 |  65.6% | `█████████████░░░░░░░` |
| `0x0A0000` | 141/249 | 43,814 |  46.3% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 96/147 | 22,218 |  58.7% | `████████████░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
