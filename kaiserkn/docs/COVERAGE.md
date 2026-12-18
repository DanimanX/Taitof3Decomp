# Decompilation coverage — Kaiser Knuckle (maincpu)

**19.7% decompiled · 80.3% remaining**  
`████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 661 / 2169 | 38,888 / 196,968 | **19.7%** |
| …of which verified bit-exact vs MAME | 513 | 26,206 | 13.3% |
| **Remaining** | 1508 | 158,080 | **80.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 217/549 | 39,510 |  34.4% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 22/271 | 26,746 |   4.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 93/304 | 37,770 |  18.7% | `████░░░░░░░░░░░░░░░░` |
| `0x030000` | 47/248 | 21,320 |  15.1% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 131/308 | 26,556 |  27.2% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 61/177 | 15,770 |  18.9% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 44/202 | 19,748 |   8.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 13/47 | 5,704 |   7.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 25/44 | 3,018 |  46.5% | `█████████░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
