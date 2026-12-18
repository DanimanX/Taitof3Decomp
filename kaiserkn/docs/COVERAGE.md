# Decompilation coverage — Kaiser Knuckle (maincpu)

**29.7% decompiled · 70.3% remaining**  
`████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 919 / 2169 | 58,490 / 196,968 | **29.7%** |
| …of which verified bit-exact vs MAME | 741 | 43,780 | 22.2% |
| **Remaining** | 1250 | 138,478 | **70.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 274/549 | 39,510 |  45.2% | `█████████░░░░░░░░░░░` |
| `0x010000` | 79/271 | 26,746 |  20.5% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 129/304 | 37,770 |  26.1% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 73/248 | 21,320 |  24.9% | `█████░░░░░░░░░░░░░░░` |
| `0x040000` | 165/308 | 26,556 |  36.0% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 80/177 | 15,770 |  28.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 53/202 | 19,748 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 38/44 | 3,018 |  82.0% | `████████████████░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
