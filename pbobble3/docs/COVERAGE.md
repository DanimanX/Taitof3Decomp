# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**85.4% decompiled · 14.6% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1470 / 1669 | 135,522 / 158,688 | **85.4%** |
| …of which verified bit-exact vs MAME | 1204 | 115,988 | 73.1% |
| **Remaining** | 199 | 23,166 | **14.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 314/344 | 29,434 |  84.8% | `█████████████████░░░` |
| `0x010000` | 0/2 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 91/118 | 7,508 |  73.7% | `███████████████░░░░░` |
| `0x050000` | 15/40 | 4,038 |  32.0% | `██████░░░░░░░░░░░░░░` |
| `0x060000` | 118/162 | 15,368 |  72.5% | `██████████████░░░░░░` |
| `0x070000` | 1/8 | 1,018 |   2.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 277/290 | 16,578 |  94.5% | `███████████████████░` |
| `0x090000` | 272/281 | 17,656 |  96.3% | `███████████████████░` |
| `0x0A0000` | 237/248 | 43,814 |  88.0% | `██████████████████░░` |
| `0x0B0000` | 145/153 | 22,218 |  96.2% | `███████████████████░` |
| `0x120000` | 0/15 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/4 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1669 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
