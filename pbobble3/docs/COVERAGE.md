# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**98.1% decompiled · 1.9% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1557 / 1602 | 152,814 / 155,788 | **98.1%** |
| …of which verified bit-exact vs MAME | 1235 | 127,726 | 82.0% |
| **Remaining** | 45 | 2,974 | **1.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 324/328 | 29,114 |  99.5% | `████████████████████` |
| `0x040000` | 107/118 | 7,508 |  96.1% | `███████████████████░` |
| `0x050000` | 34/40 | 4,038 |  94.0% | `███████████████████░` |
| `0x060000` | 144/159 | 14,800 |  92.1% | `██████████████████░░` |
| `0x070000` | 4/7 | 1,002 |  41.5% | `████████░░░░░░░░░░░░` |
| `0x080000` | 281/284 | 16,406 |  98.1% | `████████████████████` |
| `0x090000` | 274/275 | 17,500 |  99.9% | `████████████████████` |
| `0x0A0000` | 243/244 | 43,780 |  99.7% | `████████████████████` |
| `0x0B0000` | 146/147 | 21,640 |  99.8% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
