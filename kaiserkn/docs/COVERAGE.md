# Decompilation coverage — Kaiser Knuckle (maincpu)

**84.6% decompiled · 15.4% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1609 / 2169 | 166,668 / 196,968 | **84.6%** |
| …of which verified bit-exact vs MAME | 1407 | 147,806 | 75.0% |
| **Remaining** | 560 | 30,300 | **15.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 415/549 | 39,510 |  82.4% | `████████████████░░░░` |
| `0x010000` | 197/271 | 26,746 |  87.1% | `█████████████████░░░` |
| `0x020000` | 231/304 | 37,770 |  88.9% | `██████████████████░░` |
| `0x030000` | 130/248 | 21,320 |  75.4% | `███████████████░░░░░` |
| `0x040000` | 253/308 | 26,556 |  87.1% | `█████████████████░░░` |
| `0x050000` | 145/177 | 15,770 |  91.7% | `██████████████████░░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
