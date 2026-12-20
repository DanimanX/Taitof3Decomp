# Decompilation coverage — Kaiser Knuckle (maincpu)

**88.0% decompiled · 12.0% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1692 / 2169 | 173,304 / 196,968 | **88.0%** |
| …of which verified bit-exact vs MAME | 1487 | 154,198 | 78.3% |
| **Remaining** | 477 | 23,664 | **12.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 431/549 | 39,510 |  85.7% | `█████████████████░░░` |
| `0x010000` | 201/271 | 26,746 |  88.7% | `██████████████████░░` |
| `0x020000` | 264/304 | 37,770 |  95.6% | `███████████████████░` |
| `0x030000` | 140/248 | 21,320 |  79.3% | `████████████████░░░░` |
| `0x040000` | 265/308 | 26,556 |  90.5% | `██████████████████░░` |
| `0x050000` | 153/177 | 15,770 |  95.7% | `███████████████████░` |
| `0x060000` | 142/202 | 19,748 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 12/18 | 816 |  91.4% | `██████████████████░░` |
| `0x080000` | 41/47 | 5,704 |  94.8% | `███████████████████░` |
| `0x090000` | 43/44 | 3,018 |  99.4% | `████████████████████` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
