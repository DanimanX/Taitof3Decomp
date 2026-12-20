# Decompilation coverage — Kaiser Knuckle (maincpu)

**83.9% decompiled · 16.1% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1598 / 2169 | 165,190 / 196,968 | **83.9%** |
| …of which verified bit-exact vs MAME | 1398 | 146,350 | 74.3% |
| **Remaining** | 571 | 31,778 | **16.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 412/549 | 39,510 |  81.1% | `████████████████░░░░` |
| `0x010000` | 195/271 | 26,746 |  85.9% | `█████████████████░░░` |
| `0x020000` | 229/304 | 37,770 |  88.1% | `██████████████████░░` |
| `0x030000` | 130/248 | 21,320 |  75.4% | `███████████████░░░░░` |
| `0x040000` | 251/308 | 26,556 |  87.0% | `█████████████████░░░` |
| `0x050000` | 144/177 | 15,770 |  90.5% | `██████████████████░░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 40/47 | 5,704 |  92.4% | `██████████████████░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
