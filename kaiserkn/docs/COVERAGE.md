# Decompilation coverage — Kaiser Knuckle (maincpu)

**22.9% decompiled · 77.1% remaining**  
`█████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 755 / 2169 | 45,176 / 196,968 | **22.9%** |
| …of which verified bit-exact vs MAME | 594 | 31,186 | 15.8% |
| **Remaining** | 1414 | 151,792 | **77.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 244/549 | 39,510 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x010000` | 48/271 | 26,746 |  10.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 106/304 | 37,770 |  20.9% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 50/248 | 21,320 |  15.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 137/308 | 26,556 |  28.4% | `██████░░░░░░░░░░░░░░` |
| `0x050000` | 68/177 | 15,770 |  21.6% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 50/202 | 19,748 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 15/47 | 5,704 |   9.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 28/44 | 3,018 |  52.1% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
