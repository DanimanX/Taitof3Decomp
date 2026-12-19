# Decompilation coverage — Kaiser Knuckle (maincpu)

**32.4% decompiled · 67.6% remaining**  
`█████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 977 / 2169 | 63,896 / 196,968 | **32.4%** |
| …of which verified bit-exact vs MAME | 822 | 50,408 | 25.6% |
| **Remaining** | 1192 | 133,072 | **67.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 286/549 | 39,510 |  47.3% | `█████████░░░░░░░░░░░` |
| `0x010000` | 89/271 | 26,746 |  24.6% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 132/304 | 37,770 |  27.1% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 84/248 | 21,320 |  31.3% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 173/308 | 26,556 |  38.0% | `████████░░░░░░░░░░░░` |
| `0x050000` | 85/177 | 15,770 |  30.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 57/202 | 19,748 |  12.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 41/44 | 3,018 |  93.2% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
