# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**97.1% decompiled · 2.9% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1528 / 1602 | 151,284 / 155,788 | **97.1%** |
| …of which verified bit-exact vs MAME | 1232 | 127,356 | 81.7% |
| **Remaining** | 74 | 4,504 | **2.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 321/328 | 29,114 |  98.9% | `████████████████████` |
| `0x040000` | 101/118 | 7,508 |  92.9% | `███████████████████░` |
| `0x050000` | 26/40 | 4,038 |  84.6% | `█████████████████░░░` |
| `0x060000` | 133/159 | 14,800 |  87.4% | `█████████████████░░░` |
| `0x070000` | 4/7 | 1,002 |  41.5% | `████████░░░░░░░░░░░░` |
| `0x080000` | 281/284 | 16,406 |  98.1% | `████████████████████` |
| `0x090000` | 273/275 | 17,500 |  99.5% | `████████████████████` |
| `0x0A0000` | 243/244 | 43,780 |  99.7% | `████████████████████` |
| `0x0B0000` | 146/147 | 21,640 |  99.8% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
