# Decompilation coverage — Kaiser Knuckle (maincpu)

**27.6% decompiled · 72.4% remaining**  
`███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 874 / 2169 | 54,428 / 196,968 | **27.6%** |
| …of which verified bit-exact vs MAME | 704 | 39,950 | 20.3% |
| **Remaining** | 1295 | 142,540 | **72.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 264/549 | 39,510 |  43.7% | `█████████░░░░░░░░░░░` |
| `0x010000` | 71/271 | 26,746 |  17.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 122/304 | 37,770 |  24.2% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 62/248 | 21,320 |  20.4% | `████░░░░░░░░░░░░░░░░` |
| `0x040000` | 160/308 | 26,556 |  34.1% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 78/177 | 15,770 |  26.7% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 53/202 | 19,748 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 36/44 | 3,018 |  75.5% | `███████████████░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
