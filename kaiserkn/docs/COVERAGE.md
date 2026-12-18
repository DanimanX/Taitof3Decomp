# Decompilation coverage — Kaiser Knuckle (maincpu)

**17.3% decompiled · 82.7% remaining**  
`███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 597 / 2169 | 34,054 / 196,968 | **17.3%** |
| …of which verified bit-exact vs MAME | 471 | 24,038 | 12.2% |
| **Remaining** | 1572 | 162,914 | **82.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 212/549 | 39,510 |  33.8% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 14/271 | 26,746 |   2.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 68/304 | 37,770 |  12.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x030000` | 42/248 | 21,320 |  13.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x040000` | 121/308 | 26,556 |  25.2% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 57/177 | 15,770 |  14.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 42/202 | 19,748 |   7.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 8/18 | 816 |  36.5% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 12/47 | 5,704 |   6.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 21/44 | 3,018 |  34.5% | `███████░░░░░░░░░░░░░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
