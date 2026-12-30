# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**24.4% decompiled · 75.6% remaining**  
`██████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 335 / 1632 | 38,734 / 158,688 | **24.4%** |
| …of which verified bit-exact vs MAME | 236 | 25,128 | 15.8% |
| **Remaining** | 1297 | 119,954 | **75.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 56/343 | 29,434 |  13.7% | `███░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 0/118 | 7,508 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/40 | 4,038 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/125 | 15,368 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 95/291 | 16,578 |  35.5% | `███████░░░░░░░░░░░░░` |
| `0x090000` | 69/279 | 17,656 |  26.9% | `█████░░░░░░░░░░░░░░░` |
| `0x0A0000` | 83/249 | 43,814 |  43.4% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 32/147 | 22,218 |  22.7% | `█████░░░░░░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
