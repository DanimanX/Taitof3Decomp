# Decompilation coverage — Kaiser Knuckle (maincpu)

**78.5% decompiled · 21.5% remaining**  
`███████████████████████████████░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1538 / 2169 | 154,700 / 196,968 | **78.5%** |
| …of which verified bit-exact vs MAME | 1346 | 136,298 | 69.2% |
| **Remaining** | 631 | 42,268 | **21.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 400/549 | 39,510 |  75.9% | `███████████████░░░░░` |
| `0x010000` | 185/271 | 26,746 |  79.3% | `████████████████░░░░` |
| `0x020000` | 214/304 | 37,770 |  81.3% | `████████████████░░░░` |
| `0x030000` | 124/248 | 21,320 |  70.5% | `██████████████░░░░░░` |
| `0x040000` | 244/308 | 26,556 |  81.8% | `████████████████░░░░` |
| `0x050000` | 136/177 | 15,770 |  82.6% | `█████████████████░░░` |
| `0x060000` | 141/202 | 19,748 |  71.8% | `██████████████░░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 39/47 | 5,704 |  88.4% | `██████████████████░░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
