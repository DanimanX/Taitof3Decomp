# Decompilation coverage — Kaiser Knuckle (maincpu)

**32.8% decompiled · 67.2% remaining**  
`█████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 990 / 2169 | 64,552 / 196,968 | **32.8%** |
| …of which verified bit-exact vs MAME | 852 | 51,952 | 26.4% |
| **Remaining** | 1179 | 132,416 | **67.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 290/549 | 39,510 |  47.8% | `██████████░░░░░░░░░░` |
| `0x010000` | 90/271 | 26,746 |  24.8% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 132/304 | 37,770 |  27.1% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 84/248 | 21,320 |  31.3% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 174/308 | 26,556 |  38.5% | `████████░░░░░░░░░░░░` |
| `0x050000` | 87/177 | 15,770 |  30.3% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 61/202 | 19,748 |  13.7% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 20/47 | 5,704 |  15.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 41/44 | 3,018 |  93.2% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
