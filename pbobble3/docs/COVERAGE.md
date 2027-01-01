# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**83.7% decompiled · 16.3% remaining**  
`█████████████████████████████████░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1416 / 1669 | 132,900 / 158,688 | **83.7%** |
| …of which verified bit-exact vs MAME | 1151 | 113,368 | 71.4% |
| **Remaining** | 253 | 25,788 | **16.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 292/344 | 29,434 |  82.9% | `█████████████████░░░` |
| `0x010000` | 0/2 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 90/118 | 7,508 |  72.5% | `██████████████░░░░░░` |
| `0x050000` | 15/40 | 4,038 |  32.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 104/162 | 15,368 |  66.7% | `█████████████░░░░░░░` |
| `0x070000` | 1/8 | 1,018 |   2.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 273/290 | 16,578 |  92.9% | `███████████████████░` |
| `0x090000` | 269/281 | 17,656 |  94.1% | `███████████████████░` |
| `0x0A0000` | 234/248 | 43,814 |  87.5% | `██████████████████░░` |
| `0x0B0000` | 138/153 | 22,218 |  95.1% | `███████████████████░` |
| `0x120000` | 0/15 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/4 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1669 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
