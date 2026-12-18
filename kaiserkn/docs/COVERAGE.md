# Decompilation coverage — Kaiser Knuckle (maincpu)

**20.0% decompiled · 80.0% remaining**  
`████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 671 / 2169 | 39,350 / 196,968 | **20.0%** |
| …of which verified bit-exact vs MAME | 519 | 26,528 | 13.5% |
| **Remaining** | 1498 | 157,618 | **80.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 224/549 | 39,510 |  35.1% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 22/271 | 26,746 |   4.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 93/304 | 37,770 |  18.7% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 47/248 | 21,320 |  15.1% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 131/308 | 26,556 |  27.2% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 61/177 | 15,770 |  18.9% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 44/202 | 19,748 |   8.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 14/47 | 5,704 |   8.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 27/44 | 3,018 |  49.9% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
