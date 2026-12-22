# Decompilation coverage — Kaiser Knuckle (maincpu)

**99.8% decompiled · 0.2% remaining**  
`████████████████████████████████████████`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2150 / 2156 | 194,536 / 194,972 | **99.8%** |
| …of which verified bit-exact vs MAME | 2148 | 194,526 | 99.8% |
| **Remaining** | 6 | 436 | **0.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 541/546 | 38,654 |  98.9% | `████████████████████` |
| `0x010000` | 271/271 | 26,746 | 100.0% | `████████████████████` |
| `0x020000` | 304/304 | 37,770 | 100.0% | `████████████████████` |
| `0x030000` | 245/245 | 21,266 | 100.0% | `████████████████████` |
| `0x040000` | 306/307 | 25,526 |  99.9% | `████████████████████` |
| `0x050000` | 176/176 | 15,766 | 100.0% | `████████████████████` |
| `0x060000` | 202/202 | 19,748 | 100.0% | `████████████████████` |
| `0x070000` | 14/14 | 774 | 100.0% | `████████████████████` |
| `0x080000` | 47/47 | 5,704 | 100.0% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2156 Ghidra functions in maincpu (194,972 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
