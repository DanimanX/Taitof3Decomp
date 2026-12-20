# Decompilation coverage — Kaiser Knuckle (maincpu)

**66.9% decompiled · 33.1% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1382 / 2169 | 131,690 / 196,968 | **66.9%** |
| …of which verified bit-exact vs MAME | 1197 | 113,576 | 57.7% |
| **Remaining** | 787 | 65,278 | **33.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 388/549 | 39,510 |  71.1% | `██████████████░░░░░░` |
| `0x010000` | 154/271 | 26,746 |  61.1% | `████████████░░░░░░░░` |
| `0x020000` | 191/304 | 37,770 |  70.9% | `██████████████░░░░░░` |
| `0x030000` | 110/248 | 21,320 |  60.2% | `████████████░░░░░░░░` |
| `0x040000` | 222/308 | 26,556 |  74.5% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 30/47 | 5,704 |  59.4% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
