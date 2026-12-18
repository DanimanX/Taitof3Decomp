# Decompilation coverage — Kaiser Knuckle (maincpu)

**8.8% decompiled · 91.2% remaining**  
`████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 219 / 2169 | 17,268 / 196,968 | **8.8%** |
| …of which verified bit-exact vs MAME | 149 | 10,804 | 5.5% |
| **Remaining** | 1950 | 179,700 | **91.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 102/549 | 39,510 |  24.4% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 29/304 | 37,770 |   5.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 15/248 | 21,320 |   5.2% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 59/308 | 26,556 |  13.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/177 | 15,770 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 1/202 | 19,748 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 11/44 | 3,018 |  21.1% | `████░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
