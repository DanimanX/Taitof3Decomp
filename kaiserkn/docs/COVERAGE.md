# Decompilation coverage — Kaiser Knuckle (maincpu)

**11.0% decompiled · 89.0% remaining**  
`████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 271 / 2169 | 21,580 / 196,968 | **11.0%** |
| …of which verified bit-exact vs MAME | 194 | 14,618 | 7.4% |
| **Remaining** | 1898 | 175,388 | **89.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 126/549 | 39,510 |  24.9% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 40/304 | 37,770 |  10.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 23/248 | 21,320 |  10.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 66/308 | 26,556 |  17.9% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/177 | 15,770 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/202 | 19,748 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 12/44 | 3,018 |  21.3% | `████░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
