# Decompilation coverage — Kaiser Knuckle (maincpu)

**74.5% decompiled · 25.5% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1507 / 2169 | 146,768 / 196,968 | **74.5%** |
| …of which verified bit-exact vs MAME | 1316 | 128,442 | 65.2% |
| **Remaining** | 662 | 50,200 | **25.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 398/549 | 39,510 |  74.7% | `███████████████░░░░░` |
| `0x010000` | 178/271 | 26,746 |  73.1% | `███████████████░░░░░` |
| `0x020000` | 210/304 | 37,770 |  78.6% | `████████████████░░░░` |
| `0x030000` | 121/248 | 21,320 |  66.7% | `█████████████░░░░░░░` |
| `0x040000` | 239/308 | 26,556 |  76.8% | `███████████████░░░░░` |
| `0x050000` | 133/177 | 15,770 |  77.3% | `███████████████░░░░░` |
| `0x060000` | 138/202 | 19,748 |  67.8% | `██████████████░░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 35/47 | 5,704 |  72.1% | `██████████████░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
