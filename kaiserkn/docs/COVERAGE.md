# Decompilation coverage — Kaiser Knuckle (maincpu)

**17.0% decompiled · 83.0% remaining**  
`███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 585 / 2169 | 33,552 / 196,968 | **17.0%** |
| …of which verified bit-exact vs MAME | 461 | 23,546 | 12.0% |
| **Remaining** | 1584 | 163,416 | **83.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 211/549 | 39,510 |  33.7% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 13/271 | 26,746 |   2.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 64/304 | 37,770 |  12.4% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 41/248 | 21,320 |  13.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 121/308 | 26,556 |  25.2% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 56/177 | 15,770 |  14.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 38/202 | 19,748 |   6.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 12/47 | 5,704 |   6.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 21/44 | 3,018 |  34.5% | `███████░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
