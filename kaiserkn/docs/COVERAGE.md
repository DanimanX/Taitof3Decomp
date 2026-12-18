# Decompilation coverage — Kaiser Knuckle (maincpu)

**12.4% decompiled · 87.6% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 355 / 2169 | 24,376 / 196,968 | **12.4%** |
| …of which verified bit-exact vs MAME | 254 | 15,990 | 8.1% |
| **Remaining** | 1814 | 172,592 | **87.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 159/549 | 39,510 |  28.2% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 1/271 | 26,746 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 46/304 | 37,770 |  10.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 26/248 | 21,320 |  11.1% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 84/308 | 26,556 |  19.5% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 14/177 | 15,770 |   3.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 9/202 | 19,748 |   1.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 2/18 | 816 |  13.2% | `███░░░░░░░░░░░░░░░░░` |
| `0x080000` | 1/47 | 5,704 |   0.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 13/44 | 3,018 |  23.2% | `█████░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
