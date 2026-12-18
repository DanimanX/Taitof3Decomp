# Decompilation coverage — Kaiser Knuckle (maincpu)

**23.6% decompiled · 76.4% remaining**  
`█████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 773 / 2169 | 46,424 / 196,968 | **23.6%** |
| …of which verified bit-exact vs MAME | 611 | 32,360 | 16.4% |
| **Remaining** | 1396 | 150,544 | **76.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 245/549 | 39,510 |  39.6% | `████████░░░░░░░░░░░░` |
| `0x010000` | 54/271 | 26,746 |  12.3% | `██░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 111/304 | 37,770 |  21.8% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 51/248 | 21,320 |  16.2% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 141/308 | 26,556 |  29.4% | `██████░░░░░░░░░░░░░░` |
| `0x050000` | 69/177 | 15,770 |  22.0% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 50/202 | 19,748 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 15/47 | 5,704 |   9.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 28/44 | 3,018 |  52.1% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
