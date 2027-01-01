# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**99.0% decompiled · 1.0% remaining**  
`████████████████████████████████████████`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1587 / 1602 | 154,168 / 155,788 | **99.0%** |
| …of which verified bit-exact vs MAME | 1237 | 127,864 | 82.1% |
| **Remaining** | 15 | 1,620 | **1.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 326/328 | 29,114 |  99.6% | `████████████████████` |
| `0x040000` | 118/118 | 7,508 | 100.0% | `████████████████████` |
| `0x050000` | 38/40 | 4,038 |  95.9% | `███████████████████░` |
| `0x060000` | 154/159 | 14,800 |  95.3% | `███████████████████░` |
| `0x070000` | 6/7 | 1,002 |  83.6% | `█████████████████░░░` |
| `0x080000` | 281/284 | 16,406 |  98.1% | `████████████████████` |
| `0x090000` | 274/275 | 17,500 |  99.9% | `████████████████████` |
| `0x0A0000` | 243/244 | 43,780 |  99.7% | `████████████████████` |
| `0x0B0000` | 147/147 | 21,640 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
