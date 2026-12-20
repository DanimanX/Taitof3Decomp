# Decompilation coverage — Kaiser Knuckle (maincpu)

**62.7% decompiled · 37.3% remaining**  
`█████████████████████████░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1348 / 2169 | 123,454 / 196,968 | **62.7%** |
| …of which verified bit-exact vs MAME | 1165 | 105,408 | 53.5% |
| **Remaining** | 821 | 73,514 | **37.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 381/549 | 39,510 |  68.3% | `██████████████░░░░░░` |
| `0x010000` | 141/271 | 26,746 |  49.0% | `██████████░░░░░░░░░░` |
| `0x020000` | 184/304 | 37,770 |  65.7% | `█████████████░░░░░░░` |
| `0x030000` | 106/248 | 21,320 |  55.8% | `███████████░░░░░░░░░` |
| `0x040000` | 221/308 | 26,556 |  73.6% | `███████████████░░░░░` |
| `0x050000` | 113/177 | 15,770 |  71.4% | `██████████████░░░░░░` |
| `0x060000` | 120/202 | 19,748 |  48.2% | `██████████░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 28/47 | 5,704 |  45.5% | `█████████░░░░░░░░░░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
