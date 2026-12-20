# Decompilation coverage — Kaiser Knuckle (maincpu)

**89.5% decompiled · 10.5% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1805 / 2169 | 176,366 / 196,968 | **89.5%** |
| …of which verified bit-exact vs MAME | 1596 | 156,922 | 79.7% |
| **Remaining** | 364 | 20,602 | **10.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 458/549 | 39,510 |  87.2% | `█████████████████░░░` |
| `0x010000` | 233/271 | 26,746 |  92.0% | `██████████████████░░` |
| `0x020000` | 273/304 | 37,770 |  96.8% | `███████████████████░` |
| `0x030000` | 162/248 | 21,320 |  82.4% | `████████████████░░░░` |
| `0x040000` | 277/308 | 26,556 |  91.5% | `██████████████████░░` |
| `0x050000` | 158/177 | 15,770 |  96.3% | `███████████████████░` |
| `0x060000` | 147/202 | 19,748 |  73.4% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
