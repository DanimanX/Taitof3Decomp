# Decompilation coverage — Kaiser Knuckle (maincpu)

**16.5% decompiled · 83.5% remaining**  
`███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 562 / 2169 | 32,436 / 196,968 | **16.5%** |
| …of which verified bit-exact vs MAME | 438 | 22,430 | 11.4% |
| **Remaining** | 1607 | 164,532 | **83.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 204/549 | 39,510 |  32.8% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 8/271 | 26,746 |   1.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 63/304 | 37,770 |  12.3% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 39/248 | 21,320 |  13.2% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 117/308 | 26,556 |  24.5% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 54/177 | 15,770 |  14.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 37/202 | 19,748 |   6.3% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 11/47 | 5,704 |   6.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 21/44 | 3,018 |  34.5% | `███████░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
