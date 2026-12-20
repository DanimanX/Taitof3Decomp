# Decompilation coverage — Kaiser Knuckle (maincpu)

**86.3% decompiled · 13.7% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1641 / 2169 | 169,998 / 196,968 | **86.3%** |
| …of which verified bit-exact vs MAME | 1437 | 151,016 | 76.7% |
| **Remaining** | 528 | 26,970 | **13.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 422/549 | 39,510 |  84.3% | `█████████████████░░░` |
| `0x010000` | 200/271 | 26,746 |  88.5% | `██████████████████░░` |
| `0x020000` | 244/304 | 37,770 |  92.3% | `██████████████████░░` |
| `0x030000` | 135/248 | 21,320 |  77.8% | `████████████████░░░░` |
| `0x040000` | 255/308 | 26,556 |  87.9% | `██████████████████░░` |
| `0x050000` | 147/177 | 15,770 |  93.1% | `███████████████████░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
