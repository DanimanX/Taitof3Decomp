# Decompilation coverage — Kaiser Knuckle (maincpu)

**13.4% decompiled · 86.6% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 416 / 2169 | 26,482 / 196,968 | **13.4%** |
| …of which verified bit-exact vs MAME | 307 | 17,516 | 8.9% |
| **Remaining** | 1753 | 170,486 | **86.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 172/549 | 39,510 |  29.5% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 5/271 | 26,746 |   1.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 49/304 | 37,770 |  10.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 30/248 | 21,320 |  11.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 93/308 | 26,556 |  20.9% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 28/177 | 15,770 |   6.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 18/202 | 19,748 |   2.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 4/18 | 816 |  19.9% | `████░░░░░░░░░░░░░░░░` |
| `0x080000` | 4/47 | 5,704 |   1.8% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 13/44 | 3,018 |  23.2% | `█████░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
