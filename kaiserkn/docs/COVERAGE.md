# Decompilation coverage — Kaiser Knuckle (maincpu)

**32.3% decompiled · 67.7% remaining**  
`█████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 975 / 2169 | 63,656 / 196,968 | **32.3%** |
| …of which verified bit-exact vs MAME | 820 | 50,320 | 25.5% |
| **Remaining** | 1194 | 133,312 | **67.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 285/549 | 39,510 |  46.8% | `█████████░░░░░░░░░░░` |
| `0x010000` | 89/271 | 26,746 |  24.6% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 132/304 | 37,770 |  27.1% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 83/248 | 21,320 |  31.2% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 173/308 | 26,556 |  38.0% | `████████░░░░░░░░░░░░` |
| `0x050000` | 85/177 | 15,770 |  30.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 57/202 | 19,748 |  12.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 41/44 | 3,018 |  93.2% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
