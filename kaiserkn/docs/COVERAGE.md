# Decompilation coverage — Kaiser Knuckle (maincpu)

**49.7% decompiled · 50.3% remaining**  
`████████████████████░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1278 / 2169 | 97,824 / 196,968 | **49.7%** |
| …of which verified bit-exact vs MAME | 1101 | 80,490 | 40.9% |
| **Remaining** | 891 | 99,144 | **50.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 353/549 | 39,510 |  63.0% | `█████████████░░░░░░░` |
| `0x010000` | 133/271 | 26,746 |  41.5% | `████████░░░░░░░░░░░░` |
| `0x020000` | 175/304 | 37,770 |  45.6% | `█████████░░░░░░░░░░░` |
| `0x030000` | 101/248 | 21,320 |  42.5% | `████████░░░░░░░░░░░░` |
| `0x040000` | 213/308 | 26,556 |  52.7% | `███████████░░░░░░░░░` |
| `0x050000` | 108/177 | 15,770 |  56.7% | `███████████░░░░░░░░░` |
| `0x060000` | 115/202 | 19,748 |  37.1% | `███████░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 26/47 | 5,704 |  27.8% | `██████░░░░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
