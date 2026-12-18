# Decompilation coverage — Kaiser Knuckle (maincpu)

**10.9% decompiled · 89.1% remaining**  
`████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 255 / 2169 | 21,390 / 196,968 | **10.9%** |
| …of which verified bit-exact vs MAME | 178 | 14,428 | 7.3% |
| **Remaining** | 1914 | 175,578 | **89.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 115/549 | 39,510 |  24.6% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 39/304 | 37,770 |  10.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 22/248 | 21,320 |  10.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 64/308 | 26,556 |  17.9% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/177 | 15,770 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/202 | 19,748 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 11/44 | 3,018 |  21.1% | `████░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
