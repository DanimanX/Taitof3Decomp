# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**24.8% decompiled · 75.2% remaining**  
`██████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 361 / 1632 | 39,332 / 158,688 | **24.8%** |
| …of which verified bit-exact vs MAME | 270 | 30,966 | 19.5% |
| **Remaining** | 1271 | 119,356 | **75.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 60/343 | 29,434 |  14.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 0/118 | 7,508 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/40 | 4,038 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/125 | 15,368 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 91/291 | 16,578 |  34.0% | `███████░░░░░░░░░░░░░` |
| `0x090000` | 67/279 | 17,656 |  25.9% | `█████░░░░░░░░░░░░░░░` |
| `0x0A0000` | 85/249 | 43,814 |  34.1% | `███████░░░░░░░░░░░░░` |
| `0x0B0000` | 58/147 | 22,218 |  45.4% | `█████████░░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
