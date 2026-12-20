# Decompilation coverage — Kaiser Knuckle (maincpu)

**59.3% decompiled · 40.7% remaining**  
`████████████████████████░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1330 / 2169 | 116,860 / 196,968 | **59.3%** |
| …of which verified bit-exact vs MAME | 1150 | 99,116 | 50.3% |
| **Remaining** | 839 | 80,108 | **40.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 379/549 | 39,510 |  66.0% | `█████████████░░░░░░░` |
| `0x010000` | 136/271 | 26,746 |  43.1% | `█████████░░░░░░░░░░░` |
| `0x020000` | 179/304 | 37,770 |  60.3% | `████████████░░░░░░░░` |
| `0x030000` | 103/248 | 21,320 |  50.6% | `██████████░░░░░░░░░░` |
| `0x040000` | 219/308 | 26,556 |  71.0% | `██████████████░░░░░░` |
| `0x050000` | 112/177 | 15,770 |  69.9% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 28/47 | 5,704 |  45.5% | `█████████░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
