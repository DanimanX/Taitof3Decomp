# Decompilation coverage — Kaiser Knuckle (maincpu)

**66.3% decompiled · 33.7% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1375 / 2169 | 130,534 / 196,968 | **66.3%** |
| …of which verified bit-exact vs MAME | 1191 | 112,476 | 57.1% |
| **Remaining** | 794 | 66,434 | **33.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 385/549 | 39,510 |  70.0% | `██████████████░░░░░░` |
| `0x010000` | 153/271 | 26,746 |  60.5% | `████████████░░░░░░░░` |
| `0x020000` | 189/304 | 37,770 |  69.9% | `██████████████░░░░░░` |
| `0x030000` | 109/248 | 21,320 |  59.3% | `████████████░░░░░░░░` |
| `0x040000` | 222/308 | 26,556 |  74.5% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 30/47 | 5,704 |  59.4% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
