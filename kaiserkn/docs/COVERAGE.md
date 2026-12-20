# Decompilation coverage — Kaiser Knuckle (maincpu)

**87.2% decompiled · 12.8% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1664 / 2169 | 171,764 / 196,968 | **87.2%** |
| …of which verified bit-exact vs MAME | 1459 | 152,724 | 77.5% |
| **Remaining** | 505 | 25,204 | **12.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 424/549 | 39,510 |  84.7% | `█████████████████░░░` |
| `0x010000` | 200/271 | 26,746 |  88.5% | `██████████████████░░` |
| `0x020000` | 253/304 | 37,770 |  94.1% | `███████████████████░` |
| `0x030000` | 138/248 | 21,320 |  78.8% | `████████████████░░░░` |
| `0x040000` | 260/308 | 26,556 |  89.5% | `██████████████████░░` |
| `0x050000` | 151/177 | 15,770 |  95.1% | `███████████████████░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
