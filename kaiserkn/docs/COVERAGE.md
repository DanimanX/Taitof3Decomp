# Decompilation coverage — Kaiser Knuckle (maincpu)

**32.9% decompiled · 67.1% remaining**  
`█████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 997 / 2169 | 64,860 / 196,968 | **32.9%** |
| …of which verified bit-exact vs MAME | 866 | 52,692 | 26.8% |
| **Remaining** | 1172 | 132,108 | **67.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 290/549 | 39,510 |  47.8% | `██████████░░░░░░░░░░` |
| `0x010000` | 90/271 | 26,746 |  24.8% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 133/304 | 37,770 |  27.1% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 84/248 | 21,320 |  31.3% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 177/308 | 26,556 |  38.7% | `████████░░░░░░░░░░░░` |
| `0x050000` | 89/177 | 15,770 |  31.7% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 62/202 | 19,748 |  13.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 20/47 | 5,704 |  15.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 41/44 | 3,018 |  93.2% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
