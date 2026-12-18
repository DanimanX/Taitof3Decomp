# Decompilation coverage — Kaiser Knuckle (maincpu)

**1.2% decompiled · 98.8% remaining**  
`░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 50 / 2169 | 2,386 / 196,968 | **1.2%** |
| …of which verified bit-exact vs MAME | 34 | 1,982 | 1.0% |
| **Remaining** | 2119 | 194,582 | **98.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 47/549 | 39,510 |   5.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 0/304 | 37,770 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 0/248 | 21,320 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 0/308 | 26,556 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/177 | 15,770 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/202 | 19,748 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 3/44 | 3,018 |   4.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
