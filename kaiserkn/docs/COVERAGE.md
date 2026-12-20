# Decompilation coverage — Kaiser Knuckle (maincpu)

**69.5% decompiled · 30.5% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1414 / 2169 | 136,924 / 196,968 | **69.5%** |
| …of which verified bit-exact vs MAME | 1228 | 118,790 | 60.3% |
| **Remaining** | 755 | 60,044 | **30.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 394/549 | 39,510 |  73.5% | `███████████████░░░░░` |
| `0x010000` | 166/271 | 26,746 |  69.0% | `██████████████░░░░░░` |
| `0x020000` | 198/304 | 37,770 |  73.8% | `███████████████░░░░░` |
| `0x030000` | 114/248 | 21,320 |  63.2% | `█████████████░░░░░░░` |
| `0x040000` | 223/308 | 26,556 |  75.0% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 122/202 | 19,748 |  49.6% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 30/47 | 5,704 |  59.4% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
