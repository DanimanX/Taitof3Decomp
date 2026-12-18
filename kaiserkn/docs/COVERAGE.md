# Decompilation coverage — Kaiser Knuckle (maincpu)

**24.5% decompiled · 75.5% remaining**  
`██████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 798 / 2169 | 48,212 / 196,968 | **24.5%** |
| …of which verified bit-exact vs MAME | 633 | 33,956 | 17.2% |
| **Remaining** | 1371 | 148,756 | **75.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 247/549 | 39,510 |  40.0% | `████████░░░░░░░░░░░░` |
| `0x010000` | 64/271 | 26,746 |  15.1% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 114/304 | 37,770 |  22.4% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 54/248 | 21,320 |  17.2% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 147/308 | 26,556 |  30.8% | `██████░░░░░░░░░░░░░░` |
| `0x050000` | 69/177 | 15,770 |  22.0% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 50/202 | 19,748 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 16/47 | 5,704 |  11.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 28/44 | 3,018 |  52.1% | `██████████░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
