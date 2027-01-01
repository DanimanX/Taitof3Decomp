# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**99.4% decompiled · 0.6% remaining**  
`████████████████████████████████████████`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1592 / 1602 | 154,842 / 155,788 | **99.4%** |
| …of which verified bit-exact vs MAME | 1240 | 128,202 | 82.3% |
| **Remaining** | 10 | 946 | **0.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 326/328 | 29,114 |  99.6% | `████████████████████` |
| `0x040000` | 118/118 | 7,508 | 100.0% | `████████████████████` |
| `0x050000` | 40/40 | 4,038 | 100.0% | `████████████████████` |
| `0x060000` | 155/159 | 14,800 |  96.8% | `███████████████████░` |
| `0x070000` | 6/7 | 1,002 |  83.6% | `█████████████████░░░` |
| `0x080000` | 283/284 | 16,406 |  99.9% | `████████████████████` |
| `0x090000` | 274/275 | 17,500 |  99.9% | `████████████████████` |
| `0x0A0000` | 243/244 | 43,780 |  99.7% | `████████████████████` |
| `0x0B0000` | 147/147 | 21,640 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
