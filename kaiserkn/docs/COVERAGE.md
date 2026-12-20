# Decompilation coverage — Kaiser Knuckle (maincpu)

**73.8% decompiled · 26.2% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1502 / 2169 | 145,408 / 196,968 | **73.8%** |
| …of which verified bit-exact vs MAME | 1312 | 127,150 | 64.6% |
| **Remaining** | 667 | 51,560 | **26.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 398/549 | 39,510 |  74.7% | `███████████████░░░░░` |
| `0x010000` | 176/271 | 26,746 |  70.7% | `██████████████░░░░░░` |
| `0x020000` | 210/304 | 37,770 |  78.6% | `████████████████░░░░` |
| `0x030000` | 121/248 | 21,320 |  66.7% | `█████████████░░░░░░░` |
| `0x040000` | 238/308 | 26,556 |  76.5% | `███████████████░░░░░` |
| `0x050000` | 132/177 | 15,770 |  75.3% | `███████████████░░░░░` |
| `0x060000` | 138/202 | 19,748 |  67.8% | `██████████████░░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 34/47 | 5,704 |  66.4% | `█████████████░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
