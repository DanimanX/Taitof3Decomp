# Decompilation coverage — Kaiser Knuckle (maincpu)

**43.2% decompiled · 56.8% remaining**  
`█████████████████░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1119 / 2169 | 85,188 / 196,968 | **43.2%** |
| …of which verified bit-exact vs MAME | 952 | 68,764 | 34.9% |
| **Remaining** | 1050 | 111,780 | **56.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 311/549 | 39,510 |  56.9% | `███████████░░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 157/304 | 37,770 |  39.9% | `████████░░░░░░░░░░░░` |
| `0x030000` | 91/248 | 21,320 |  35.7% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 192/308 | 26,556 |  46.7% | `█████████░░░░░░░░░░░` |
| `0x050000` | 103/177 | 15,770 |  51.1% | `██████████░░░░░░░░░░` |
| `0x060000` | 90/202 | 19,748 |  23.0% | `█████░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 22/47 | 5,704 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 42/44 | 3,018 |  94.0% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
