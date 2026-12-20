# Decompilation coverage — Kaiser Knuckle (maincpu)

**44.2% decompiled · 55.8% remaining**  
`██████████████████░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1134 / 2169 | 87,146 / 196,968 | **44.2%** |
| …of which verified bit-exact vs MAME | 966 | 70,712 | 35.9% |
| **Remaining** | 1035 | 109,822 | **55.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 311/549 | 39,510 |  56.9% | `███████████░░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 162/304 | 37,770 |  41.5% | `████████░░░░░░░░░░░░` |
| `0x030000` | 91/248 | 21,320 |  35.7% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 197/308 | 26,556 |  49.1% | `██████████░░░░░░░░░░` |
| `0x050000` | 103/177 | 15,770 |  51.1% | `██████████░░░░░░░░░░` |
| `0x060000` | 94/202 | 19,748 |  25.9% | `█████░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 22/47 | 5,704 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
