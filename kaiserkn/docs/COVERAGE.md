# Decompilation coverage — Kaiser Knuckle (maincpu)

**93.0% decompiled · 7.0% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1980 / 2169 | 183,216 / 196,968 | **93.0%** |
| …of which verified bit-exact vs MAME | 1767 | 163,606 | 83.1% |
| **Remaining** | 189 | 13,752 | **7.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 491/549 | 39,510 |  89.4% | `██████████████████░░` |
| `0x010000` | 246/271 | 26,746 |  93.5% | `███████████████████░` |
| `0x020000` | 281/304 | 37,770 |  98.0% | `████████████████████` |
| `0x030000` | 221/248 | 21,320 |  94.9% | `███████████████████░` |
| `0x040000` | 293/308 | 26,556 |  94.4% | `███████████████████░` |
| `0x050000` | 164/177 | 15,770 |  98.2% | `████████████████████` |
| `0x060000` | 181/202 | 19,748 |  79.2% | `████████████████░░░░` |
| `0x070000` | 14/18 | 816 |  94.9% | `███████████████████░` |
| `0x080000` | 45/47 | 5,704 |  98.7% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
