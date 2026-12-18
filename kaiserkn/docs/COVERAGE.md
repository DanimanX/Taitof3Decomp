# Decompilation coverage — Kaiser Knuckle (maincpu)

**13.7% decompiled · 86.3% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 430 / 2169 | 27,042 / 196,968 | **13.7%** |
| …of which verified bit-exact vs MAME | 319 | 17,894 | 9.1% |
| **Remaining** | 1739 | 169,926 | **86.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 173/549 | 39,510 |  29.5% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 5/271 | 26,746 |   1.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 49/304 | 37,770 |  10.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 32/248 | 21,320 |  11.9% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 97/308 | 26,556 |  21.4% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 32/177 | 15,770 |   7.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 18/202 | 19,748 |   2.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 4/18 | 816 |  19.9% | `████░░░░░░░░░░░░░░░░` |
| `0x080000` | 5/47 | 5,704 |   2.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 15/44 | 3,018 |  25.2% | `█████░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
