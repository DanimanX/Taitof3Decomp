# Decompilation coverage — Kaiser Knuckle (maincpu)

**89.2% decompiled · 10.8% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1794 / 2169 | 175,630 / 196,968 | **89.2%** |
| …of which verified bit-exact vs MAME | 1586 | 156,252 | 79.3% |
| **Remaining** | 375 | 21,338 | **10.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 458/549 | 39,510 |  87.2% | `█████████████████░░░` |
| `0x010000` | 231/271 | 26,746 |  90.9% | `██████████████████░░` |
| `0x020000` | 273/304 | 37,770 |  96.8% | `███████████████████░` |
| `0x030000` | 153/248 | 21,320 |  80.4% | `████████████████░░░░` |
| `0x040000` | 277/308 | 26,556 |  91.5% | `██████████████████░░` |
| `0x050000` | 158/177 | 15,770 |  96.3% | `███████████████████░` |
| `0x060000` | 147/202 | 19,748 |  73.4% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
