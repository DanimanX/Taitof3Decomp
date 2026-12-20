# Decompilation coverage — Kaiser Knuckle (maincpu)

**42.4% decompiled · 57.6% remaining**  
`█████████████████░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1102 / 2169 | 83,530 / 196,968 | **42.4%** |
| …of which verified bit-exact vs MAME | 936 | 67,582 | 34.3% |
| **Remaining** | 1067 | 113,438 | **57.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 308/549 | 39,510 |  56.5% | `███████████░░░░░░░░░` |
| `0x010000` | 100/271 | 26,746 |  39.4% | `████████░░░░░░░░░░░░` |
| `0x020000` | 151/304 | 37,770 |  38.9% | `████████░░░░░░░░░░░░` |
| `0x030000` | 87/248 | 21,320 |  34.0% | `███████░░░░░░░░░░░░░` |
| `0x040000` | 191/308 | 26,556 |  46.6% | `█████████░░░░░░░░░░░` |
| `0x050000` | 102/177 | 15,770 |  48.1% | `██████████░░░░░░░░░░` |
| `0x060000` | 88/202 | 19,748 |  21.7% | `████░░░░░░░░░░░░░░░░` |
| `0x070000` | 11/18 | 816 |  90.2% | `██████████████████░░` |
| `0x080000` | 22/47 | 5,704 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x090000` | 42/44 | 3,018 |  94.0% | `███████████████████░` |
| `0x100000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2169 Ghidra functions in maincpu (196,968 of 198,638 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`kaiserkn/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `kaiserkn/src/`. Regenerate with `make coverage-kaiserkn`.
