# Decompilation coverage — Kaiser Knuckle (maincpu)

**16.8% decompiled · 83.2% remaining**  
`███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 574 / 2169 | 33,008 / 196,968 | **16.8%** |
| …of which verified bit-exact vs MAME | 450 | 23,002 | 11.7% |
| **Remaining** | 1595 | 163,960 | **83.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 207/549 | 39,510 |  33.2% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 8/271 | 26,746 |   1.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 63/304 | 37,770 |  12.3% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 40/248 | 21,320 |  13.4% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 121/308 | 26,556 |  25.2% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 56/177 | 15,770 |  14.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 38/202 | 19,748 |   6.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 12/47 | 5,704 |   6.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 21/44 | 3,018 |  34.5% | `███████░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
