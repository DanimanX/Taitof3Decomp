# Decompilation coverage — Kaiser Knuckle (maincpu)

**30.5% decompiled · 69.5% remaining**  
`████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 934 / 2169 | 60,136 / 196,968 | **30.5%** |
| …of which verified bit-exact vs MAME | 756 | 45,426 | 23.1% |
| **Remaining** | 1235 | 136,832 | **69.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 274/549 | 39,510 |  45.2% | `█████████░░░░░░░░░░░` |
| `0x010000` | 84/271 | 26,746 |  22.6% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 130/304 | 37,770 |  26.4% | `█████░░░░░░░░░░░░░░░` |
| `0x030000` | 79/248 | 21,320 |  28.0% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 167/308 | 26,556 |  36.8% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 80/177 | 15,770 |  28.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 53/202 | 19,748 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 9/18 | 816 |  57.1% | `███████████░░░░░░░░░` |
| `0x080000` | 19/47 | 5,704 |  15.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 39/44 | 3,018 |  85.6% | `█████████████████░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
