# Decompilation coverage — Kaiser Knuckle (maincpu)

**22.0% decompiled · 78.0% remaining**  
`█████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 729 / 2169 | 43,292 / 196,968 | **22.0%** |
| …of which verified bit-exact vs MAME | 573 | 29,778 | 15.1% |
| **Remaining** | 1440 | 153,676 | **78.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 237/549 | 39,510 |  37.9% | `████████░░░░░░░░░░░░` |
| `0x010000` | 36/271 | 26,746 |   7.4% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 103/304 | 37,770 |  20.4% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 50/248 | 21,320 |  15.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 135/308 | 26,556 |  28.1% | `██████░░░░░░░░░░░░░░` |
| `0x050000` | 67/177 | 15,770 |  21.2% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 50/202 | 19,748 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 15/47 | 5,704 |   9.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 27/44 | 3,018 |  49.9% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
