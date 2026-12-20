# Decompilation coverage — Kaiser Knuckle (maincpu)

**71.5% decompiled · 28.5% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1481 / 2169 | 140,752 / 196,968 | **71.5%** |
| …of which verified bit-exact vs MAME | 1291 | 122,494 | 62.2% |
| **Remaining** | 688 | 56,216 | **28.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 398/549 | 39,510 |  74.7% | `███████████████░░░░░` |
| `0x010000` | 176/271 | 26,746 |  70.7% | `██████████████░░░░░░` |
| `0x020000` | 209/304 | 37,770 |  75.7% | `███████████████░░░░░` |
| `0x030000` | 120/248 | 21,320 |  66.6% | `█████████████░░░░░░░` |
| `0x040000` | 233/308 | 26,556 |  76.4% | `███████████████░░░░░` |
| `0x050000` | 122/177 | 15,770 |  74.6% | `███████████████░░░░░` |
| `0x060000` | 135/202 | 19,748 |  50.5% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 34/47 | 5,704 |  66.4% | `█████████████░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
