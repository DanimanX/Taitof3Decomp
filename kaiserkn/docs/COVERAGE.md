# Decompilation coverage — Kaiser Knuckle (maincpu)

**77.9% decompiled · 22.1% remaining**  
`███████████████████████████████░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1533 / 2169 | 153,486 / 196,968 | **77.9%** |
| …of which verified bit-exact vs MAME | 1341 | 135,084 | 68.6% |
| **Remaining** | 636 | 43,482 | **22.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 400/549 | 39,510 |  75.9% | `███████████████░░░░░` |
| `0x010000` | 183/271 | 26,746 |  77.5% | `███████████████░░░░░` |
| `0x020000` | 213/304 | 37,770 |  80.7% | `████████████████░░░░` |
| `0x030000` | 124/248 | 21,320 |  70.5% | `██████████████░░░░░░` |
| `0x040000` | 243/308 | 26,556 |  80.9% | `████████████████░░░░` |
| `0x050000` | 135/177 | 15,770 |  81.0% | `████████████████░░░░` |
| `0x060000` | 141/202 | 19,748 |  71.8% | `██████████████░░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 39/47 | 5,704 |  88.4% | `██████████████████░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
