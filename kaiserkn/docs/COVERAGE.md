# Decompilation coverage — Kaiser Knuckle (maincpu)

**71.4% decompiled · 28.6% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1469 / 2169 | 140,632 / 196,968 | **71.4%** |
| …of which verified bit-exact vs MAME | 1279 | 122,374 | 62.1% |
| **Remaining** | 700 | 56,336 | **28.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 398/549 | 39,510 |  74.7% | `███████████████░░░░░` |
| `0x010000` | 174/271 | 26,746 |  70.6% | `██████████████░░░░░░` |
| `0x020000` | 205/304 | 37,770 |  75.6% | `███████████████░░░░░` |
| `0x030000` | 120/248 | 21,320 |  66.6% | `█████████████░░░░░░░` |
| `0x040000` | 232/308 | 26,556 |  76.3% | `███████████████░░░░░` |
| `0x050000` | 117/177 | 15,770 |  74.3% | `███████████████░░░░░` |
| `0x060000` | 135/202 | 19,748 |  50.5% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 34/47 | 5,704 |  66.4% | `█████████████░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
