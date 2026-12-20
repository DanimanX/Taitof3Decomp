# Decompilation coverage — Kaiser Knuckle (maincpu)

**93.3% decompiled · 6.7% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1997 / 2169 | 183,808 / 196,968 | **93.3%** |
| …of which verified bit-exact vs MAME | 1784 | 164,198 | 83.4% |
| **Remaining** | 172 | 13,160 | **6.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 493/549 | 39,510 |  89.5% | `██████████████████░░` |
| `0x010000` | 246/271 | 26,746 |  93.5% | `███████████████████░` |
| `0x020000` | 287/304 | 37,770 |  98.6% | `████████████████████` |
| `0x030000` | 223/248 | 21,320 |  95.3% | `███████████████████░` |
| `0x040000` | 296/308 | 26,556 |  94.9% | `███████████████████░` |
| `0x050000` | 168/177 | 15,770 |  98.9% | `████████████████████` |
| `0x060000` | 181/202 | 19,748 |  79.2% | `████████████████░░░░` |
| `0x070000` | 14/18 | 816 |  94.9% | `███████████████████░` |
| `0x080000` | 45/47 | 5,704 |  98.7% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
