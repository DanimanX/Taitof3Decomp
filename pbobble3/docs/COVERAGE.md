# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**48.6% decompiled · 51.4% remaining**  
`███████████████████░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 943 / 1632 | 77,088 / 158,688 | **48.6%** |
| …of which verified bit-exact vs MAME | 717 | 59,876 | 37.7% |
| **Remaining** | 689 | 81,600 | **51.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 161/343 | 29,434 |  34.6% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 72/118 | 7,508 |  55.7% | `███████████░░░░░░░░░` |
| `0x050000` | 9/40 | 4,038 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 68/125 | 15,368 |  30.4% | `██████░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 197/291 | 16,578 |  69.5% | `██████████████░░░░░░` |
| `0x090000` | 193/279 | 17,656 |  67.5% | `█████████████░░░░░░░` |
| `0x0A0000` | 145/249 | 43,814 |  47.4% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 98/147 | 22,218 |  59.7% | `████████████░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
