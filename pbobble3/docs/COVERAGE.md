# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**95.6% decompiled · 4.4% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1512 / 1602 | 148,976 / 155,788 | **95.6%** |
| …of which verified bit-exact vs MAME | 1231 | 127,184 | 81.6% |
| **Remaining** | 90 | 6,812 | **4.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 321/328 | 29,114 |  98.9% | `████████████████████` |
| `0x040000` | 97/118 | 7,508 |  88.7% | `██████████████████░░` |
| `0x050000` | 21/40 | 4,038 |  63.2% | `█████████████░░░░░░░` |
| `0x060000` | 130/159 | 14,800 |  83.2% | `█████████████████░░░` |
| `0x070000` | 4/7 | 1,002 |  41.5% | `████████░░░░░░░░░░░░` |
| `0x080000` | 281/284 | 16,406 |  98.1% | `████████████████████` |
| `0x090000` | 272/275 | 17,500 |  98.6% | `████████████████████` |
| `0x0A0000` | 240/244 | 43,780 |  98.9% | `████████████████████` |
| `0x0B0000` | 146/147 | 21,640 |  99.8% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
