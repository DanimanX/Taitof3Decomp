# Decompilation coverage — Kaiser Knuckle (maincpu)

**25.9% decompiled · 74.1% remaining**  
`██████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 834 / 2169 | 51,020 / 196,968 | **25.9%** |
| …of which verified bit-exact vs MAME | 666 | 36,562 | 18.6% |
| **Remaining** | 1335 | 145,948 | **74.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 256/549 | 39,510 |  42.0% | `████████░░░░░░░░░░░░` |
| `0x010000` | 66/271 | 26,746 |  15.7% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 118/304 | 37,770 |  23.2% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 58/248 | 21,320 |  18.7% | `████░░░░░░░░░░░░░░░░` |
| `0x040000` | 155/308 | 26,556 |  32.7% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 74/177 | 15,770 |  24.5% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 50/202 | 19,748 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 29/44 | 3,018 |  54.7% | `███████████░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
