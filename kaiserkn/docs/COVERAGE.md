# Decompilation coverage — Kaiser Knuckle (maincpu)

**48.9% decompiled · 51.1% remaining**  
`████████████████████░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1175 / 2169 | 96,288 / 196,968 | **48.9%** |
| …of which verified bit-exact vs MAME | 1008 | 79,994 | 40.6% |
| **Remaining** | 994 | 100,680 | **51.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 325/549 | 39,510 |  60.6% | `████████████░░░░░░░░` |
| `0x010000` | 102/271 | 26,746 |  41.0% | `████████░░░░░░░░░░░░` |
| `0x020000` | 168/304 | 37,770 |  45.4% | `█████████░░░░░░░░░░░` |
| `0x030000` | 95/248 | 21,320 |  42.3% | `████████░░░░░░░░░░░░` |
| `0x040000` | 203/308 | 26,556 |  52.4% | `██████████░░░░░░░░░░` |
| `0x050000` | 105/177 | 15,770 |  55.5% | `███████████░░░░░░░░░` |
| `0x060000` | 98/202 | 19,748 |  36.6% | `███████░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 25/47 | 5,704 |  27.7% | `██████░░░░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
