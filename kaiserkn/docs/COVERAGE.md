# Decompilation coverage — Kaiser Knuckle (maincpu)

**79.2% decompiled · 20.8% remaining**  
`████████████████████████████████░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1544 / 2169 | 155,954 / 196,968 | **79.2%** |
| …of which verified bit-exact vs MAME | 1351 | 137,416 | 69.8% |
| **Remaining** | 625 | 41,014 | **20.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 400/549 | 39,510 |  75.9% | `███████████████░░░░░` |
| `0x010000` | 185/271 | 26,746 |  79.3% | `████████████████░░░░` |
| `0x020000` | 217/304 | 37,770 |  83.1% | `█████████████████░░░` |
| `0x030000` | 125/248 | 21,320 |  71.6% | `██████████████░░░░░░` |
| `0x040000` | 245/308 | 26,556 |  82.3% | `████████████████░░░░` |
| `0x050000` | 136/177 | 15,770 |  82.6% | `█████████████████░░░` |
| `0x060000` | 141/202 | 19,748 |  71.8% | `██████████████░░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 40/47 | 5,704 |  92.4% | `██████████████████░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
