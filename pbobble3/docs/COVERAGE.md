# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**47.7% decompiled · 52.3% remaining**  
`███████████████████░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 931 / 1632 | 75,632 / 158,688 | **47.7%** |
| …of which verified bit-exact vs MAME | 705 | 58,420 | 36.8% |
| **Remaining** | 701 | 83,056 | **52.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 157/343 | 29,434 |  32.9% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 70/118 | 7,508 |  52.4% | `██████████░░░░░░░░░░` |
| `0x050000` | 8/40 | 4,038 |  12.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 67/125 | 15,368 |  29.6% | `██████░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 195/291 | 16,578 |  68.0% | `██████████████░░░░░░` |
| `0x090000` | 193/279 | 17,656 |  67.5% | `█████████████░░░░░░░` |
| `0x0A0000` | 143/249 | 43,814 |  46.8% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 98/147 | 22,218 |  59.7% | `████████████░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
