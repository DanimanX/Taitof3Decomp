# Decompilation coverage — Kaiser Knuckle (maincpu)

**90.9% decompiled · 9.1% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1837 / 2169 | 179,034 / 196,968 | **90.9%** |
| …of which verified bit-exact vs MAME | 1627 | 159,582 | 81.0% |
| **Remaining** | 332 | 17,934 | **9.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 458/549 | 39,510 |  87.2% | `█████████████████░░░` |
| `0x010000` | 234/271 | 26,746 |  92.5% | `███████████████████░` |
| `0x020000` | 275/304 | 37,770 |  97.1% | `███████████████████░` |
| `0x030000` | 177/248 | 21,320 |  88.0% | `██████████████████░░` |
| `0x040000` | 281/308 | 26,556 |  93.2% | `███████████████████░` |
| `0x050000` | 159/177 | 15,770 |  96.9% | `███████████████████░` |
| `0x060000` | 154/202 | 19,748 |  76.3% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 43/47 | 5,704 |  97.3% | `███████████████████░` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
