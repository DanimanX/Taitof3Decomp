# Decompilation coverage — Kaiser Knuckle (maincpu)

**11.7% decompiled · 88.3% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 318 / 2169 | 23,024 / 196,968 | **11.7%** |
| …of which verified bit-exact vs MAME | 231 | 15,398 | 7.8% |
| **Remaining** | 1851 | 173,944 | **88.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 148/549 | 39,510 |  27.1% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 1/271 | 26,746 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 43/304 | 37,770 |  10.4% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 25/248 | 21,320 |  10.9% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 78/308 | 26,556 |  18.9% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 6/177 | 15,770 |   1.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/202 | 19,748 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 2/18 | 816 |  13.2% | `███░░░░░░░░░░░░░░░░░` |
| `0x080000` | 1/47 | 5,704 |   0.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 12/44 | 3,018 |  21.3% | `████░░░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
