# Decompilation coverage — Kaiser Knuckle (maincpu)

**15.3% decompiled · 84.7% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 512 / 2169 | 30,086 / 196,968 | **15.3%** |
| …of which verified bit-exact vs MAME | 392 | 20,484 | 10.4% |
| **Remaining** | 1657 | 166,882 | **84.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 192/549 | 39,510 |  31.5% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 8/271 | 26,746 |   1.4% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 59/304 | 37,770 |  11.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 36/248 | 21,320 |  12.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 107/308 | 26,556 |  22.6% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 45/177 | 15,770 |  10.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 30/202 | 19,748 |   4.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 7/18 | 816 |  31.9% | `██████░░░░░░░░░░░░░░` |
| `0x080000` | 9/47 | 5,704 |   4.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 19/44 | 3,018 |  31.9% | `██████░░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
