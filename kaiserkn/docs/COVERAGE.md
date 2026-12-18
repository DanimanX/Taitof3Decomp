# Decompilation coverage — Kaiser Knuckle (maincpu)

**11.8% decompiled · 88.2% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 326 / 2169 | 23,218 / 196,968 | **11.8%** |
| …of which verified bit-exact vs MAME | 238 | 15,580 | 7.9% |
| **Remaining** | 1843 | 173,750 | **88.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 149/549 | 39,510 |  27.1% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 1/271 | 26,746 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 43/304 | 37,770 |  10.4% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 25/248 | 21,320 |  10.9% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 84/308 | 26,556 |  19.5% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 7/177 | 15,770 |   1.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/202 | 19,748 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 2/18 | 816 |  13.2% | `███░░░░░░░░░░░░░░░░░` |
| `0x080000` | 1/47 | 5,704 |   0.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 12/44 | 3,018 |  21.3% | `████░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
