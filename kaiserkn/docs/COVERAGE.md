# Decompilation coverage — Kaiser Knuckle (maincpu)

**81.5% decompiled · 18.5% remaining**  
`█████████████████████████████████░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1569 / 2169 | 160,526 / 196,968 | **81.5%** |
| …of which verified bit-exact vs MAME | 1369 | 141,588 | 71.9% |
| **Remaining** | 600 | 36,442 | **18.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 406/549 | 39,510 |  78.8% | `████████████████░░░░` |
| `0x010000` | 187/271 | 26,746 |  80.9% | `████████████████░░░░` |
| `0x020000` | 220/304 | 37,770 |  84.4% | `█████████████████░░░` |
| `0x030000` | 127/248 | 21,320 |  73.0% | `███████████████░░░░░` |
| `0x040000` | 249/308 | 26,556 |  85.8% | `█████████████████░░░` |
| `0x050000` | 143/177 | 15,770 |  89.5% | `██████████████████░░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 40/47 | 5,704 |  92.4% | `██████████████████░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
