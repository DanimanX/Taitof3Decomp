# Decompilation coverage — Kaiser Knuckle (maincpu)

**14.4% decompiled · 85.6% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 468 / 2169 | 28,386 / 196,968 | **14.4%** |
| …of which verified bit-exact vs MAME | 353 | 19,026 | 9.7% |
| **Remaining** | 1701 | 168,582 | **85.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 176/549 | 39,510 |  29.8% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 8/271 | 26,746 |   1.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 52/304 | 37,770 |  11.1% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 34/248 | 21,320 |  12.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 101/308 | 26,556 |  21.9% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 37/177 | 15,770 |   8.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 25/202 | 19,748 |   3.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 7/18 | 816 |  31.9% | `██████░░░░░░░░░░░░░░` |
| `0x080000` | 9/47 | 5,704 |   4.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 19/44 | 3,018 |  31.9% | `██████░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
