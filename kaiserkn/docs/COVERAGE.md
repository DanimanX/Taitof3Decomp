# Decompilation coverage — Kaiser Knuckle (maincpu)

**67.5% decompiled · 32.5% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1388 / 2169 | 132,858 / 196,968 | **67.5%** |
| …of which verified bit-exact vs MAME | 1203 | 114,744 | 58.3% |
| **Remaining** | 781 | 64,110 | **32.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 388/549 | 39,510 |  71.1% | `██████████████░░░░░░` |
| `0x010000` | 158/271 | 26,746 |  64.0% | `█████████████░░░░░░░` |
| `0x020000` | 192/304 | 37,770 |  71.4% | `██████████████░░░░░░` |
| `0x030000` | 111/248 | 21,320 |  61.1% | `████████████░░░░░░░░` |
| `0x040000` | 222/308 | 26,556 |  74.5% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 30/47 | 5,704 |  59.4% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
