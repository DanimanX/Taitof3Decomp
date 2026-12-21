# Decompilation coverage — Kaiser Knuckle (maincpu)

**97.0% decompiled · 3.0% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2119 / 2163 | 189,202 / 195,032 | **97.0%** |
| …of which verified bit-exact vs MAME | 1879 | 167,814 | 86.0% |
| **Remaining** | 44 | 5,830 | **3.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 525/546 | 38,654 |  96.6% | `███████████████████░` |
| `0x010000` | 263/271 | 26,746 |  97.2% | `███████████████████░` |
| `0x020000` | 303/304 | 37,770 | 100.0% | `████████████████████` |
| `0x030000` | 242/246 | 21,270 |  99.2% | `████████████████████` |
| `0x040000` | 305/307 | 25,526 |  99.9% | `████████████████████` |
| `0x050000` | 176/177 | 15,770 | 100.0% | `████████████████████` |
| `0x060000` | 200/202 | 19,748 |  82.2% | `████████████████░░░░` |
| `0x070000` | 14/18 | 816 |  94.9% | `███████████████████░` |
| `0x080000` | 47/47 | 5,704 | 100.0% | `████████████████████` |
| `0x090000` | 44/44 | 3,018 | 100.0% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2163 Ghidra functions in maincpu (195,032 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
