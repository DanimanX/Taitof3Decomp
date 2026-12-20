# Decompilation coverage — Kaiser Knuckle (maincpu)

**85.3% decompiled · 14.7% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1621 / 2169 | 168,006 / 196,968 | **85.3%** |
| …of which verified bit-exact vs MAME | 1418 | 149,076 | 75.7% |
| **Remaining** | 548 | 28,962 | **14.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 417/549 | 39,510 |  83.0% | `█████████████████░░░` |
| `0x010000` | 199/271 | 26,746 |  88.0% | `██████████████████░░` |
| `0x020000` | 236/304 | 37,770 |  90.3% | `██████████████████░░` |
| `0x030000` | 132/248 | 21,320 |  76.4% | `███████████████░░░░░` |
| `0x040000` | 254/308 | 26,556 |  87.5% | `██████████████████░░` |
| `0x050000` | 145/177 | 15,770 |  91.7% | `██████████████████░░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
