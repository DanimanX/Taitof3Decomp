# Decompilation coverage — Kaiser Knuckle (maincpu)

**70.0% decompiled · 30.0% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1422 / 2169 | 137,816 / 196,968 | **70.0%** |
| …of which verified bit-exact vs MAME | 1234 | 119,660 | 60.8% |
| **Remaining** | 747 | 59,152 | **30.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 396/549 | 39,510 |  74.3% | `███████████████░░░░░` |
| `0x010000` | 167/271 | 26,746 |  69.5% | `██████████████░░░░░░` |
| `0x020000` | 199/304 | 37,770 |  73.8% | `███████████████░░░░░` |
| `0x030000` | 115/248 | 21,320 |  63.9% | `█████████████░░░░░░░` |
| `0x040000` | 224/308 | 26,556 |  75.5% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 122/202 | 19,748 |  49.6% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 32/47 | 5,704 |  62.1% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
