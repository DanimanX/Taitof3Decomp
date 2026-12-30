# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**67.2% decompiled · 32.8% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1184 / 1632 | 106,604 / 158,688 | **67.2%** |
| …of which verified bit-exact vs MAME | 929 | 88,222 | 55.6% |
| **Remaining** | 448 | 52,084 | **32.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 205/343 | 29,434 |  46.0% | `█████████░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 79/118 | 7,508 |  67.6% | `██████████████░░░░░░` |
| `0x050000` | 12/40 | 4,038 |  26.1% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 82/125 | 15,368 |  43.2% | `█████████░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 231/291 | 16,578 |  74.9% | `███████████████░░░░░` |
| `0x090000` | 237/279 | 17,656 |  77.2% | `███████████████░░░░░` |
| `0x0A0000` | 211/249 | 43,814 |  76.7% | `███████████████░░░░░` |
| `0x0B0000` | 127/147 | 22,218 |  92.9% | `███████████████████░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
