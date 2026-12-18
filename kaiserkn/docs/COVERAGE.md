# Decompilation coverage — Kaiser Knuckle (maincpu)

**5.8% decompiled · 94.2% remaining**  
`██░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 147 / 2169 | 11,494 / 196,968 | **5.8%** |
| …of which verified bit-exact vs MAME | 94 | 5,838 | 3.0% |
| **Remaining** | 2022 | 185,474 | **94.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 96/549 | 39,510 |  24.0% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 10/304 | 37,770 |   0.8% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 9/248 | 21,320 |   2.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 25/308 | 26,556 |   3.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 1/177 | 15,770 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/202 | 19,748 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 6/44 | 3,018 |   8.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
