# Decompilation coverage — Kaiser Knuckle (maincpu)

**47.1% decompiled · 52.9% remaining**  
`███████████████████░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1158 / 2169 | 92,784 / 196,968 | **47.1%** |
| …of which verified bit-exact vs MAME | 991 | 76,490 | 38.8% |
| **Remaining** | 1011 | 104,184 | **52.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 318/549 | 39,510 |  60.5% | `████████████░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 166/304 | 37,770 |  44.4% | `█████████░░░░░░░░░░░` |
| `0x030000` | 95/248 | 21,320 |  42.3% | `████████░░░░░░░░░░░░` |
| `0x040000` | 200/308 | 26,556 |  50.9% | `██████████░░░░░░░░░░` |
| `0x050000` | 104/177 | 15,770 |  52.6% | `███████████░░░░░░░░░` |
| `0x060000` | 96/202 | 19,748 |  27.5% | `█████░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 25/47 | 5,704 |  27.7% | `██████░░░░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
