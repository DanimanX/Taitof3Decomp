# Decompilation coverage — Kaiser Knuckle (maincpu)

**27.0% decompiled · 73.0% remaining**  
`███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 858 / 2169 | 53,098 / 196,968 | **27.0%** |
| …of which verified bit-exact vs MAME | 690 | 38,640 | 19.6% |
| **Remaining** | 1311 | 143,870 | **73.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 259/549 | 39,510 |  42.7% | `█████████░░░░░░░░░░░` |
| `0x010000` | 70/271 | 26,746 |  17.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 120/304 | 37,770 |  23.7% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 60/248 | 21,320 |  19.5% | `████░░░░░░░░░░░░░░░░` |
| `0x040000` | 159/308 | 26,556 |  34.0% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 78/177 | 15,770 |  26.7% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 51/202 | 19,748 |  10.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 33/44 | 3,018 |  66.3% | `█████████████░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
