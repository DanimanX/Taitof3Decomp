# Decompilation coverage — Kaiser Knuckle (maincpu)

**26.5% decompiled · 73.5% remaining**  
`███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 847 / 2169 | 52,132 / 196,968 | **26.5%** |
| …of which verified bit-exact vs MAME | 679 | 37,674 | 19.1% |
| **Remaining** | 1322 | 144,836 | **73.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 258/549 | 39,510 |  42.5% | `████████░░░░░░░░░░░░` |
| `0x010000` | 66/271 | 26,746 |  15.7% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 119/304 | 37,770 |  23.5% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 59/248 | 21,320 |  19.1% | `████░░░░░░░░░░░░░░░░` |
| `0x040000` | 158/308 | 26,556 |  33.7% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 78/177 | 15,770 |  26.7% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 51/202 | 19,748 |  10.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 30/44 | 3,018 |  57.5% | `████████████░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
