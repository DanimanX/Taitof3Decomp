# Decompilation coverage — Kaiser Knuckle (maincpu)

**40.9% decompiled · 59.1% remaining**  
`████████████████░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1060 / 2169 | 80,598 / 196,968 | **40.9%** |
| …of which verified bit-exact vs MAME | 905 | 66,296 | 33.7% |
| **Remaining** | 1109 | 116,370 | **59.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 306/549 | 39,510 |  55.2% | `███████████░░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 150/304 | 37,770 |  38.8% | `████████░░░░░░░░░░░░` |
| `0x030000` | 86/248 | 21,320 |  33.9% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 185/308 | 26,556 |  45.7% | `█████████░░░░░░░░░░░` |
| `0x050000` | 98/177 | 15,770 |  42.4% | `████████░░░░░░░░░░░░` |
| `0x060000` | 63/202 | 19,748 |  15.7% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 20/47 | 5,704 |  15.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 41/44 | 3,018 |  93.2% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
