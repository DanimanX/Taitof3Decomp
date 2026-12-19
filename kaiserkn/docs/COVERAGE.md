# Decompilation coverage — Kaiser Knuckle (maincpu)

**36.3% decompiled · 63.7% remaining**  
`███████████████░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1019 / 2169 | 71,558 / 196,968 | **36.3%** |
| …of which verified bit-exact vs MAME | 882 | 58,874 | 29.9% |
| **Remaining** | 1150 | 125,410 | **63.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 297/549 | 39,510 |  51.2% | `██████████░░░░░░░░░░` |
| `0x010000` | 99/271 | 26,746 |  38.3% | `████████░░░░░░░░░░░░` |
| `0x020000` | 135/304 | 37,770 |  28.8% | `██████░░░░░░░░░░░░░░` |
| `0x030000` | 86/248 | 21,320 |  33.9% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 178/308 | 26,556 |  38.7% | `████████░░░░░░░░░░░░` |
| `0x050000` | 90/177 | 15,770 |  35.3% | `███████░░░░░░░░░░░░░` |
| `0x060000` | 62/202 | 19,748 |  13.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 20/47 | 5,704 |  15.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 41/44 | 3,018 |  93.2% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
