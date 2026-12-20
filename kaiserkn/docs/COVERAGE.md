# Decompilation coverage — Kaiser Knuckle (maincpu)

**68.8% decompiled · 31.2% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1404 / 2169 | 135,502 / 196,968 | **68.8%** |
| …of which verified bit-exact vs MAME | 1218 | 117,368 | 59.6% |
| **Remaining** | 765 | 61,466 | **31.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 392/549 | 39,510 |  72.8% | `███████████████░░░░░` |
| `0x010000` | 164/271 | 26,746 |  67.9% | `██████████████░░░░░░` |
| `0x020000` | 197/304 | 37,770 |  73.4% | `███████████████░░░░░` |
| `0x030000` | 112/248 | 21,320 |  61.8% | `████████████░░░░░░░░` |
| `0x040000` | 222/308 | 26,556 |  74.5% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 30/47 | 5,704 |  59.4% | `████████████░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
