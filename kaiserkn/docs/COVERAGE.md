# Decompilation coverage — Kaiser Knuckle (maincpu)

**92.0% decompiled · 8.0% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1909 / 2169 | 181,244 / 196,968 | **92.0%** |
| …of which verified bit-exact vs MAME | 1698 | 161,778 | 82.1% |
| **Remaining** | 260 | 15,724 | **8.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 470/549 | 39,510 |  87.9% | `██████████████████░░` |
| `0x010000` | 242/271 | 26,746 |  93.4% | `███████████████████░` |
| `0x020000` | 276/304 | 37,770 |  97.2% | `███████████████████░` |
| `0x030000` | 208/248 | 21,320 |  92.5% | `███████████████████░` |
| `0x040000` | 288/308 | 26,556 |  94.0% | `███████████████████░` |
| `0x050000` | 162/177 | 15,770 |  97.7% | `████████████████████` |
| `0x060000` | 162/202 | 19,748 |  77.9% | `████████████████░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 45/47 | 5,704 |  98.7% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
