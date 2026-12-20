# Decompilation coverage — Kaiser Knuckle (maincpu)

**65.6% decompiled · 34.4% remaining**  
`██████████████████████████░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1368 / 2169 | 129,194 / 196,968 | **65.6%** |
| …of which verified bit-exact vs MAME | 1185 | 111,148 | 56.4% |
| **Remaining** | 801 | 67,774 | **34.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 383/549 | 39,510 |  69.4% | `██████████████░░░░░░` |
| `0x010000` | 151/271 | 26,746 |  58.8% | `████████████░░░░░░░░` |
| `0x020000` | 188/304 | 37,770 |  69.3% | `██████████████░░░░░░` |
| `0x030000` | 108/248 | 21,320 |  58.3% | `████████████░░░░░░░░` |
| `0x040000` | 221/308 | 26,556 |  73.6% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 30/47 | 5,704 |  59.4% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
