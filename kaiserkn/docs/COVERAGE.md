# Decompilation coverage — Kaiser Knuckle (maincpu)

**94.5% decompiled · 5.5% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2048 / 2169 | 186,168 / 196,968 | **94.5%** |
| …of which verified bit-exact vs MAME | 1835 | 166,558 | 84.6% |
| **Remaining** | 121 | 10,800 | **5.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 501/549 | 39,510 |  91.9% | `██████████████████░░` |
| `0x010000` | 257/271 | 26,746 |  94.9% | `███████████████████░` |
| `0x020000` | 293/304 | 37,770 |  99.2% | `████████████████████` |
| `0x030000` | 230/248 | 21,320 |  97.2% | `███████████████████░` |
| `0x040000` | 302/308 | 26,556 |  95.2% | `███████████████████░` |
| `0x050000` | 173/177 | 15,770 |  99.5% | `████████████████████` |
| `0x060000` | 189/202 | 19,748 |  80.6% | `████████████████░░░░` |
| `0x070000` | 14/18 | 816 |  94.9% | `███████████████████░` |
| `0x080000` | 45/47 | 5,704 |  98.7% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
