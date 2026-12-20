# Decompilation coverage — Kaiser Knuckle (maincpu)

**79.9% decompiled · 20.1% remaining**  
`████████████████████████████████░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1551 / 2169 | 157,294 / 196,968 | **79.9%** |
| …of which verified bit-exact vs MAME | 1357 | 138,690 | 70.4% |
| **Remaining** | 618 | 39,674 | **20.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 401/549 | 39,510 |  76.5% | `███████████████░░░░░` |
| `0x010000` | 186/271 | 26,746 |  80.1% | `████████████████░░░░` |
| `0x020000` | 220/304 | 37,770 |  84.4% | `█████████████████░░░` |
| `0x030000` | 125/248 | 21,320 |  71.6% | `██████████████░░░░░░` |
| `0x040000` | 246/308 | 26,556 |  83.1% | `█████████████████░░░` |
| `0x050000` | 137/177 | 15,770 |  83.9% | `█████████████████░░░` |
| `0x060000` | 141/202 | 19,748 |  71.8% | `██████████████░░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 40/47 | 5,704 |  92.4% | `██████████████████░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
