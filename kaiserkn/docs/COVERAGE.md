# Decompilation coverage — Kaiser Knuckle (maincpu)

**21.6% decompiled · 78.4% remaining**  
`█████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 721 / 2169 | 42,488 / 196,968 | **21.6%** |
| …of which verified bit-exact vs MAME | 566 | 29,316 | 14.9% |
| **Remaining** | 1448 | 154,480 | **78.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 233/549 | 39,510 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 33/271 | 26,746 |   6.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 102/304 | 37,770 |  20.2% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 50/248 | 21,320 |  15.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 135/308 | 26,556 |  28.1% | `██████░░░░░░░░░░░░░░` |
| `0x050000` | 67/177 | 15,770 |  21.2% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 50/202 | 19,748 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 15/47 | 5,704 |   9.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 27/44 | 3,018 |  49.9% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
