# Decompilation coverage — Kaiser Knuckle (maincpu)

**7.7% decompiled · 92.3% remaining**  
`███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 199 / 2169 | 15,200 / 196,968 | **7.7%** |
| …of which verified bit-exact vs MAME | 135 | 9,028 | 4.6% |
| **Remaining** | 1970 | 181,768 | **92.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 100/549 | 39,510 |  24.3% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/271 | 26,746 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 24/304 | 37,770 |   3.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 12/248 | 21,320 |   3.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 50/308 | 26,556 |  10.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/177 | 15,770 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 1/202 | 19,748 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/18 | 816 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/47 | 5,704 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 10/44 | 3,018 |  17.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
