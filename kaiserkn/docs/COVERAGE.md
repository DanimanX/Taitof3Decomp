# Decompilation coverage — Kaiser Knuckle (maincpu)

**99.5% decompiled · 0.5% remaining**  
`████████████████████████████████████████`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2143 / 2156 | 194,000 / 195,024 | **99.5%** |
| …of which verified bit-exact vs MAME | 2142 | 194,000 | 99.5% |
| **Remaining** | 13 | 1,024 | **0.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 537/546 | 38,670 |  97.7% | `████████████████████` |
| `0x010000` | 268/271 | 26,752 |  99.6% | `████████████████████` |
| `0x020000` | 304/304 | 37,770 | 100.0% | `████████████████████` |
| `0x030000` | 245/245 | 21,296 | 100.0% | `████████████████████` |
| `0x040000` | 306/307 | 25,526 |  99.9% | `████████████████████` |
| `0x050000` | 176/176 | 15,766 | 100.0% | `████████████████████` |
| `0x060000` | 202/202 | 19,748 | 100.0% | `████████████████████` |
| `0x070000` | 14/14 | 774 | 100.0% | `████████████████████` |
| `0x080000` | 47/47 | 5,704 | 100.0% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2156 Ghidra functions in maincpu (195,024 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
