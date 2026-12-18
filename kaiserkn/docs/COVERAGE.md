# Decompilation coverage — Kaiser Knuckle (maincpu)

**28.1% decompiled · 71.9% remaining**  
`███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 884 / 2169 | 55,420 / 196,968 | **28.1%** |
| …of which verified bit-exact vs MAME | 714 | 40,942 | 20.8% |
| **Remaining** | 1285 | 141,548 | **71.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 265/549 | 39,510 |  43.9% | `█████████░░░░░░░░░░░` |
| `0x010000` | 74/271 | 26,746 |  18.4% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 123/304 | 37,770 |  24.4% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 64/248 | 21,320 |  21.3% | `████░░░░░░░░░░░░░░░░` |
| `0x040000` | 161/308 | 26,556 |  34.4% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 78/177 | 15,770 |  26.7% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 53/202 | 19,748 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 38/44 | 3,018 |  82.0% | `████████████████░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
