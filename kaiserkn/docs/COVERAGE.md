# Decompilation coverage — Kaiser Knuckle (maincpu)

**24.2% decompiled · 75.8% remaining**  
`██████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 791 / 2169 | 47,662 / 196,968 | **24.2%** |
| …of which verified bit-exact vs MAME | 625 | 33,364 | 16.9% |
| **Remaining** | 1378 | 149,306 | **75.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 246/549 | 39,510 |  39.8% | `████████░░░░░░░░░░░░` |
| `0x010000` | 60/271 | 26,746 |  13.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 114/304 | 37,770 |  22.4% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 53/248 | 21,320 |  16.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 147/308 | 26,556 |  30.8% | `██████░░░░░░░░░░░░░░` |
| `0x050000` | 69/177 | 15,770 |  22.0% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 50/202 | 19,748 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 15/47 | 5,704 |   9.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 28/44 | 3,018 |  52.1% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
