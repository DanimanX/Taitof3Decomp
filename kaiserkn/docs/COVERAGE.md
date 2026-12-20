# Decompilation coverage — Kaiser Knuckle (maincpu)

**85.6% decompiled · 14.4% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1625 / 2169 | 168,528 / 196,968 | **85.6%** |
| …of which verified bit-exact vs MAME | 1422 | 149,598 | 76.0% |
| **Remaining** | 544 | 28,440 | **14.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 418/549 | 39,510 |  83.4% | `█████████████████░░░` |
| `0x010000` | 200/271 | 26,746 |  88.5% | `██████████████████░░` |
| `0x020000` | 237/304 | 37,770 |  90.6% | `██████████████████░░` |
| `0x030000` | 132/248 | 21,320 |  76.4% | `███████████████░░░░░` |
| `0x040000` | 254/308 | 26,556 |  87.5% | `██████████████████░░` |
| `0x050000` | 146/177 | 15,770 |  92.6% | `███████████████████░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
