# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**89.6% decompiled · 10.4% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1490 / 1602 | 139,606 / 155,788 | **89.6%** |
| …of which verified bit-exact vs MAME | 1224 | 119,970 | 77.0% |
| **Remaining** | 112 | 16,182 | **10.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 320/328 | 29,114 |  91.4% | `██████████████████░░` |
| `0x040000` | 93/118 | 7,508 |  75.2% | `███████████████░░░░░` |
| `0x050000` | 16/40 | 4,038 |  41.6% | `████████░░░░░░░░░░░░` |
| `0x060000` | 123/159 | 14,800 |  76.8% | `███████████████░░░░░` |
| `0x070000` | 2/7 | 1,002 |   6.0% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 281/284 | 16,406 |  98.1% | `████████████████████` |
| `0x090000` | 272/275 | 17,500 |  98.6% | `████████████████████` |
| `0x0A0000` | 238/244 | 43,780 |  90.1% | `██████████████████░░` |
| `0x0B0000` | 145/147 | 21,640 |  99.1% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
