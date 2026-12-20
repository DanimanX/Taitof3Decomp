# Decompilation coverage — Kaiser Knuckle (maincpu)

**92.2% decompiled · 7.8% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1930 / 2169 | 181,534 / 196,968 | **92.2%** |
| …of which verified bit-exact vs MAME | 1719 | 162,068 | 82.3% |
| **Remaining** | 239 | 15,434 | **7.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 472/549 | 39,510 |  87.9% | `██████████████████░░` |
| `0x010000` | 244/271 | 26,746 |  93.5% | `███████████████████░` |
| `0x020000` | 277/304 | 37,770 |  97.2% | `███████████████████░` |
| `0x030000` | 215/248 | 21,320 |  93.0% | `███████████████████░` |
| `0x040000` | 289/308 | 26,556 |  94.0% | `███████████████████░` |
| `0x050000` | 163/177 | 15,770 |  97.8% | `████████████████████` |
| `0x060000` | 168/202 | 19,748 |  78.3% | `████████████████░░░░` |
| `0x070000` | 13/18 | 816 |  93.1% | `███████████████████░` |
| `0x080000` | 45/47 | 5,704 |  98.7% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
