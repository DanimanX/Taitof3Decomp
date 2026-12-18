# Decompilation coverage — Kaiser Knuckle (maincpu)

**4.5% decompiled · 95.5% remaining**  
`██░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 78 / 2169 | 8,786 / 196,968 | **4.5%** |
| …of which verified bit-exact vs MAME | 52 | 4,320 | 2.2% |
| **Remaining** | 2091 | 188,182 | **95.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 73/549 | 39,510 |  21.8% | `████░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 0/304 | 37,770 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 0/248 | 21,320 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 0/308 | 26,556 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/177 | 15,770 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/202 | 19,748 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 5/44 | 3,018 |   6.2% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
