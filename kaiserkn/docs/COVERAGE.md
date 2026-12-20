# Decompilation coverage — Kaiser Knuckle (maincpu)

**89.0% decompiled · 11.0% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1764 / 2169 | 175,242 / 196,968 | **89.0%** |
| …of which verified bit-exact vs MAME | 1556 | 155,864 | 79.1% |
| **Remaining** | 405 | 21,726 | **11.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 456/549 | 39,510 |  87.2% | `█████████████████░░░` |
| `0x010000` | 221/271 | 26,746 |  90.5% | `██████████████████░░` |
| `0x020000` | 271/304 | 37,770 |  96.8% | `███████████████████░` |
| `0x030000` | 147/248 | 21,320 |  80.1% | `████████████████░░░░` |
| `0x040000` | 272/308 | 26,556 |  91.2% | `██████████████████░░` |
| `0x050000` | 155/177 | 15,770 |  96.0% | `███████████████████░` |
| `0x060000` | 145/202 | 19,748 |  73.2% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
