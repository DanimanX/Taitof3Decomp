# Decompilation coverage — Kaiser Knuckle (maincpu)

**83.1% decompiled · 16.9% remaining**  
`█████████████████████████████████░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1588 / 2169 | 163,626 / 196,968 | **83.1%** |
| …of which verified bit-exact vs MAME | 1388 | 144,786 | 73.5% |
| **Remaining** | 581 | 33,342 | **16.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 410/549 | 39,510 |  80.3% | `████████████████░░░░` |
| `0x010000` | 194/271 | 26,746 |  85.3% | `█████████████████░░░` |
| `0x020000` | 224/304 | 37,770 |  86.1% | `█████████████████░░░` |
| `0x030000` | 130/248 | 21,320 |  75.4% | `███████████████░░░░░` |
| `0x040000` | 250/308 | 26,556 |  86.4% | `█████████████████░░░` |
| `0x050000` | 143/177 | 15,770 |  89.5% | `██████████████████░░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 40/47 | 5,704 |  92.4% | `██████████████████░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
