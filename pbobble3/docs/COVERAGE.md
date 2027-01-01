# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**98.4% decompiled · 1.6% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1567 / 1602 | 153,280 / 155,788 | **98.4%** |
| …of which verified bit-exact vs MAME | 1235 | 127,726 | 82.0% |
| **Remaining** | 35 | 2,508 | **1.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 324/328 | 29,114 |  99.5% | `████████████████████` |
| `0x040000` | 109/118 | 7,508 |  97.2% | `███████████████████░` |
| `0x050000` | 35/40 | 4,038 |  95.0% | `███████████████████░` |
| `0x060000` | 149/159 | 14,800 |  93.7% | `███████████████████░` |
| `0x070000` | 5/7 | 1,002 |  46.1% | `█████████░░░░░░░░░░░` |
| `0x080000` | 281/284 | 16,406 |  98.1% | `████████████████████` |
| `0x090000` | 274/275 | 17,500 |  99.9% | `████████████████████` |
| `0x0A0000` | 243/244 | 43,780 |  99.7% | `████████████████████` |
| `0x0B0000` | 147/147 | 21,640 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
