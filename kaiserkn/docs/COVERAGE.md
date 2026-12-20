# Decompilation coverage — Kaiser Knuckle (maincpu)

**68.0% decompiled · 32.0% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1395 / 2169 | 134,014 / 196,968 | **68.0%** |
| …of which verified bit-exact vs MAME | 1209 | 115,880 | 58.8% |
| **Remaining** | 774 | 62,954 | **32.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 389/549 | 39,510 |  71.5% | `██████████████░░░░░░` |
| `0x010000` | 160/271 | 26,746 |  65.4% | `█████████████░░░░░░░` |
| `0x020000` | 196/304 | 37,770 |  73.0% | `███████████████░░░░░` |
| `0x030000` | 111/248 | 21,320 |  61.1% | `████████████░░░░░░░░` |
| `0x040000` | 222/308 | 26,556 |  74.5% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 30/47 | 5,704 |  59.4% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
