# Decompilation coverage — Kaiser Knuckle (maincpu)

**14.8% decompiled · 85.2% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 487 / 2169 | 29,140 / 196,968 | **14.8%** |
| …of which verified bit-exact vs MAME | 370 | 19,642 | 10.0% |
| **Remaining** | 1682 | 167,828 | **85.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 185/549 | 39,510 |  30.8% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 8/271 | 26,746 |   1.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 52/304 | 37,770 |  11.1% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 34/248 | 21,320 |  12.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 104/308 | 26,556 |  22.3% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 42/177 | 15,770 |   9.9% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 27/202 | 19,748 |   4.3% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 7/18 | 816 |  31.9% | `██████░░░░░░░░░░░░░░` |
| `0x080000` | 9/47 | 5,704 |   4.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 19/44 | 3,018 |  31.9% | `██████░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
