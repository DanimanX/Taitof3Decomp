# Decompilation coverage — Kaiser Knuckle (maincpu)

**31.2% decompiled · 68.8% remaining**  
`████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 947 / 2169 | 61,478 / 196,968 | **31.2%** |
| …of which verified bit-exact vs MAME | 769 | 46,768 | 23.7% |
| **Remaining** | 1222 | 135,490 | **68.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 277/549 | 39,510 |  45.6% | `█████████░░░░░░░░░░░` |
| `0x010000` | 86/271 | 26,746 |  23.4% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 131/304 | 37,770 |  26.7% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 81/248 | 21,320 |  29.1% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 169/308 | 26,556 |  37.7% | `████████░░░░░░░░░░░░` |
| `0x050000` | 80/177 | 15,770 |  28.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 54/202 | 19,748 |  11.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 41/44 | 3,018 |  93.2% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
