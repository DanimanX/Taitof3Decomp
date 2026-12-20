# Decompilation coverage — Kaiser Knuckle (maincpu)

**45.6% decompiled · 54.4% remaining**  
`██████████████████░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1149 / 2169 | 89,836 / 196,968 | **45.6%** |
| …of which verified bit-exact vs MAME | 982 | 73,542 | 37.3% |
| **Remaining** | 1020 | 107,132 | **54.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 317/549 | 39,510 |  59.9% | `████████████░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 163/304 | 37,770 |  41.8% | `████████░░░░░░░░░░░░` |
| `0x030000` | 91/248 | 21,320 |  35.7% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 200/308 | 26,556 |  50.9% | `██████████░░░░░░░░░░` |
| `0x050000` | 104/177 | 15,770 |  52.6% | `███████████░░░░░░░░░` |
| `0x060000` | 96/202 | 19,748 |  27.5% | `█████░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 24/47 | 5,704 |  21.9% | `████░░░░░░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
