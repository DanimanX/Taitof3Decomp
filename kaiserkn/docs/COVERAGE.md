# Decompilation coverage — Kaiser Knuckle (maincpu)

**45.1% decompiled · 54.9% remaining**  
`██████████████████░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1143 / 2169 | 88,800 / 196,968 | **45.1%** |
| …of which verified bit-exact vs MAME | 976 | 72,506 | 36.8% |
| **Remaining** | 1026 | 108,168 | **54.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 315/549 | 39,510 |  59.0% | `████████████░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 163/304 | 37,770 |  41.8% | `████████░░░░░░░░░░░░` |
| `0x030000` | 91/248 | 21,320 |  35.7% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 199/308 | 26,556 |  50.2% | `██████████░░░░░░░░░░` |
| `0x050000` | 104/177 | 15,770 |  52.6% | `███████████░░░░░░░░░` |
| `0x060000` | 95/202 | 19,748 |  26.6% | `█████░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 22/47 | 5,704 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
