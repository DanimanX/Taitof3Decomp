# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**95.1% decompiled · 4.9% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1507 / 1602 | 148,206 / 155,788 | **95.1%** |
| …of which verified bit-exact vs MAME | 1231 | 127,184 | 81.6% |
| **Remaining** | 95 | 7,582 | **4.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 321/328 | 29,114 |  98.9% | `████████████████████` |
| `0x040000` | 97/118 | 7,508 |  88.7% | `██████████████████░░` |
| `0x050000` | 19/40 | 4,038 |  56.6% | `███████████░░░░░░░░░` |
| `0x060000` | 129/159 | 14,800 |  82.4% | `████████████████░░░░` |
| `0x070000` | 3/7 | 1,002 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x080000` | 281/284 | 16,406 |  98.1% | `████████████████████` |
| `0x090000` | 272/275 | 17,500 |  98.6% | `████████████████████` |
| `0x0A0000` | 240/244 | 43,780 |  98.9% | `████████████████████` |
| `0x0B0000` | 145/147 | 21,640 |  99.1% | `████████████████████` |

Code bytes = instruction bytes of the 1602 Ghidra functions in maincpu (155,788 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
