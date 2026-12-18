# Decompilation coverage — Kaiser Knuckle (maincpu)

**15.7% decompiled · 84.3% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 533 / 2169 | 30,936 / 196,968 | **15.7%** |
| …of which verified bit-exact vs MAME | 413 | 21,334 | 10.8% |
| **Remaining** | 1636 | 166,032 | **84.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 196/549 | 39,510 |  31.9% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 8/271 | 26,746 |   1.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 61/304 | 37,770 |  12.1% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 37/248 | 21,320 |  12.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 112/308 | 26,556 |  23.4% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 47/177 | 15,770 |  11.1% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 34/202 | 19,748 |   5.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 9/47 | 5,704 |   4.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 21/44 | 3,018 |  34.5% | `███████░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
