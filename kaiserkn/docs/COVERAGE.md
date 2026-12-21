# Decompilation coverage — Kaiser Knuckle (maincpu)

**93.6% decompiled · 6.4% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2025 / 2169 | 184,446 / 196,968 | **93.6%** |
| …of which verified bit-exact vs MAME | 1812 | 164,836 | 83.7% |
| **Remaining** | 144 | 12,522 | **6.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 496/549 | 39,510 |  89.7% | `██████████████████░░` |
| `0x010000` | 254/271 | 26,746 |  94.2% | `███████████████████░` |
| `0x020000` | 290/304 | 37,770 |  98.8% | `████████████████████` |
| `0x030000` | 226/248 | 21,320 |  95.9% | `███████████████████░` |
| `0x040000` | 299/308 | 26,556 |  95.0% | `███████████████████░` |
| `0x050000` | 171/177 | 15,770 |  99.4% | `████████████████████` |
| `0x060000` | 186/202 | 19,748 |  79.8% | `████████████████░░░░` |
| `0x070000` | 14/18 | 816 |  94.9% | `███████████████████░` |
| `0x080000` | 45/47 | 5,704 |  98.7% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
