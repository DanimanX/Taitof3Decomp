# Decompilation coverage — Kaiser Knuckle (maincpu)

**20.5% decompiled · 79.5% remaining**  
`████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 690 / 2169 | 40,420 / 196,968 | **20.5%** |
| …of which verified bit-exact vs MAME | 538 | 27,598 | 14.0% |
| **Remaining** | 1479 | 156,548 | **79.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 229/549 | 39,510 |  35.9% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 24/271 | 26,746 |   4.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 95/304 | 37,770 |  19.0% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 50/248 | 21,320 |  15.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 132/308 | 26,556 |  27.4% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 64/177 | 15,770 |  20.0% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 46/202 | 19,748 |   8.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 15/47 | 5,704 |   9.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 27/44 | 3,018 |  49.9% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
