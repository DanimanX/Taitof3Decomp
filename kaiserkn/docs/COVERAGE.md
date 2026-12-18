# Decompilation coverage — Kaiser Knuckle (maincpu)

**16.1% decompiled · 83.9% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 549 / 2169 | 31,784 / 196,968 | **16.1%** |
| …of which verified bit-exact vs MAME | 427 | 21,942 | 11.1% |
| **Remaining** | 1620 | 165,184 | **83.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 201/549 | 39,510 |  32.4% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 8/271 | 26,746 |   1.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 62/304 | 37,770 |  12.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 38/248 | 21,320 |  13.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 113/308 | 26,556 |  23.5% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 52/177 | 15,770 |  13.5% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 36/202 | 19,748 |   6.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 10/47 | 5,704 |   5.3% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 21/44 | 3,018 |  34.5% | `███████░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
