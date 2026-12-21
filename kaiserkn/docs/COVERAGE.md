# Decompilation coverage — Kaiser Knuckle (maincpu)

**94.9% decompiled · 5.1% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2070 / 2169 | 186,964 / 196,968 | **94.9%** |
| …of which verified bit-exact vs MAME | 1857 | 167,354 | 85.0% |
| **Remaining** | 99 | 10,004 | **5.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 504/549 | 39,510 |  92.2% | `██████████████████░░` |
| `0x010000` | 258/271 | 26,746 |  95.0% | `███████████████████░` |
| `0x020000` | 297/304 | 37,770 |  99.5% | `████████████████████` |
| `0x030000` | 236/248 | 21,320 |  98.3% | `████████████████████` |
| `0x040000` | 302/308 | 26,556 |  95.2% | `███████████████████░` |
| `0x050000` | 174/177 | 15,770 |  99.7% | `████████████████████` |
| `0x060000` | 194/202 | 19,748 |  81.7% | `████████████████░░░░` |
| `0x070000` | 14/18 | 816 |  94.9% | `███████████████████░` |
| `0x080000` | 47/47 | 5,704 | 100.0% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
