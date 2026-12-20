# Decompilation coverage — Kaiser Knuckle (maincpu)

**75.0% decompiled · 25.0% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1511 / 2169 | 147,818 / 196,968 | **75.0%** |
| …of which verified bit-exact vs MAME | 1320 | 129,492 | 65.7% |
| **Remaining** | 658 | 49,150 | **25.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 399/549 | 39,510 |  75.4% | `███████████████░░░░░` |
| `0x010000` | 179/271 | 26,746 |  74.1% | `███████████████░░░░░` |
| `0x020000` | 210/304 | 37,770 |  78.6% | `████████████████░░░░` |
| `0x030000` | 121/248 | 21,320 |  66.7% | `█████████████░░░░░░░` |
| `0x040000` | 240/308 | 26,556 |  77.8% | `████████████████░░░░` |
| `0x050000` | 133/177 | 15,770 |  77.3% | `███████████████░░░░░` |
| `0x060000` | 139/202 | 19,748 |  69.1% | `██████████████░░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 35/47 | 5,704 |  72.1% | `██████████████░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
