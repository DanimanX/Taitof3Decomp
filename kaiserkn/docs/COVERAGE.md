# Decompilation coverage — Kaiser Knuckle (maincpu)

**88.5% decompiled · 11.5% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1721 / 2169 | 174,368 / 196,968 | **88.5%** |
| …of which verified bit-exact vs MAME | 1514 | 155,002 | 78.7% |
| **Remaining** | 448 | 22,600 | **11.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 437/549 | 39,510 |  86.2% | `█████████████████░░░` |
| `0x010000` | 208/271 | 26,746 |  89.4% | `██████████████████░░` |
| `0x020000` | 270/304 | 37,770 |  96.7% | `███████████████████░` |
| `0x030000` | 144/248 | 21,320 |  79.8% | `████████████████░░░░` |
| `0x040000` | 270/308 | 26,556 |  91.0% | `██████████████████░░` |
| `0x050000` | 154/177 | 15,770 |  95.9% | `███████████████████░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
