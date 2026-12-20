# Decompilation coverage — Kaiser Knuckle (maincpu)

**42.6% decompiled · 57.4% remaining**  
`█████████████████░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1109 / 2169 | 83,832 / 196,968 | **42.6%** |
| …of which verified bit-exact vs MAME | 943 | 67,884 | 34.5% |
| **Remaining** | 1060 | 113,136 | **57.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 309/549 | 39,510 |  56.5% | `███████████░░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 154/304 | 37,770 |  39.2% | `████████░░░░░░░░░░░░` |
| `0x030000` | 89/248 | 21,320 |  34.5% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 192/308 | 26,556 |  46.7% | `█████████░░░░░░░░░░░` |
| `0x050000` | 102/177 | 15,770 |  48.1% | `██████████░░░░░░░░░░` |
| `0x060000` | 88/202 | 19,748 |  21.7% | `████░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 22/47 | 5,704 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 42/44 | 3,018 |  94.0% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
