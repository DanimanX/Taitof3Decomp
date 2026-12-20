# Decompilation coverage — Kaiser Knuckle (maincpu)

**57.9% decompiled · 42.1% remaining**  
`███████████████████████░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1324 / 2169 | 114,094 / 196,968 | **57.9%** |
| …of which verified bit-exact vs MAME | 1144 | 96,350 | 48.9% |
| **Remaining** | 845 | 82,874 | **42.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 379/549 | 39,510 |  66.0% | `█████████████░░░░░░░` |
| `0x010000` | 135/271 | 26,746 |  41.5% | `████████░░░░░░░░░░░░` |
| `0x020000` | 179/304 | 37,770 |  60.3% | `████████████░░░░░░░░` |
| `0x030000` | 102/248 | 21,320 |  48.7% | `██████████░░░░░░░░░░` |
| `0x040000` | 219/308 | 26,556 |  71.0% | `██████████████░░░░░░` |
| `0x050000` | 111/177 | 15,770 |  66.5% | `█████████████░░░░░░░` |
| `0x060000` | 119/202 | 19,748 |  46.1% | `█████████░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 26/47 | 5,704 |  27.8% | `██████░░░░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
