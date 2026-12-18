# Decompilation coverage — Kaiser Knuckle (maincpu)

**5.5% decompiled · 94.5% remaining**  
`██░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 129 / 2169 | 10,754 / 196,968 | **5.5%** |
| …of which verified bit-exact vs MAME | 80 | 5,252 | 2.7% |
| **Remaining** | 2040 | 186,214 | **94.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 95/549 | 39,510 |  23.9% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 8/304 | 37,770 |   0.6% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 7/248 | 21,320 |   2.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 13/308 | 26,556 |   1.6% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/177 | 15,770 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/202 | 19,748 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 6/44 | 3,018 |   8.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
