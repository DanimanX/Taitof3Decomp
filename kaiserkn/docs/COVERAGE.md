# Decompilation coverage — Kaiser Knuckle (maincpu)

**29.1% decompiled · 70.9% remaining**  
`████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 903 / 2169 | 57,242 / 196,968 | **29.1%** |
| …of which verified bit-exact vs MAME | 730 | 42,594 | 21.6% |
| **Remaining** | 1266 | 139,726 | **70.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 266/549 | 39,510 |  44.2% | `█████████░░░░░░░░░░░` |
| `0x010000` | 78/271 | 26,746 |  20.1% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 126/304 | 37,770 |  25.3% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 71/248 | 21,320 |  23.9% | `█████░░░░░░░░░░░░░░░` |
| `0x040000` | 163/308 | 26,556 |  35.2% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 80/177 | 15,770 |  28.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 53/202 | 19,748 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 38/44 | 3,018 |  82.0% | `████████████████░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
