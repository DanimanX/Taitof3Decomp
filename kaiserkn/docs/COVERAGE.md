# Decompilation coverage — Kaiser Knuckle (maincpu)

**13.0% decompiled · 87.0% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 392 / 2169 | 25,694 / 196,968 | **13.0%** |
| …of which verified bit-exact vs MAME | 285 | 16,856 | 8.6% |
| **Remaining** | 1777 | 171,274 | **87.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 170/549 | 39,510 |  29.3% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 5/271 | 26,746 |   1.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 48/304 | 37,770 |  10.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 30/248 | 21,320 |  11.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 88/308 | 26,556 |  20.1% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 14/177 | 15,770 |   3.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 16/202 | 19,748 |   2.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 4/18 | 816 |  19.9% | `████░░░░░░░░░░░░░░░░` |
| `0x080000` | 4/47 | 5,704 |   1.8% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 13/44 | 3,018 |  23.2% | `█████░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
