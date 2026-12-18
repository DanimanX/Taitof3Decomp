# Decompilation coverage — Kaiser Knuckle (maincpu)

**14.0% decompiled · 86.0% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 445 / 2169 | 27,610 / 196,968 | **14.0%** |
| …of which verified bit-exact vs MAME | 333 | 18,346 | 9.3% |
| **Remaining** | 1724 | 169,358 | **86.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 173/549 | 39,510 |  29.5% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 5/271 | 26,746 |   1.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 49/304 | 37,770 |  10.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 34/248 | 21,320 |  12.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 101/308 | 26,556 |  21.9% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 36/177 | 15,770 |   8.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 20/202 | 19,748 |   3.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 6/18 | 816 |  27.7% | `██████░░░░░░░░░░░░░░` |
| `0x080000` | 5/47 | 5,704 |   2.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 16/44 | 3,018 |  29.0% | `██████░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
