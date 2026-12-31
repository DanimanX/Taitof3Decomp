# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**75.9% decompiled · 24.1% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1331 / 1669 | 120,460 / 158,688 | **75.9%** |
| …of which verified bit-exact vs MAME | 1068 | 101,098 | 63.7% |
| **Remaining** | 338 | 38,228 | **24.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 262/344 | 29,434 |  66.6% | `█████████████░░░░░░░` |
| `0x010000` | 0/2 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 90/118 | 7,508 |  72.5% | `██████████████░░░░░░` |
| `0x050000` | 13/40 | 4,038 |  26.6% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 93/162 | 15,368 |  61.2% | `████████████░░░░░░░░` |
| `0x070000` | 1/8 | 1,018 |   2.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 255/290 | 16,578 |  79.5% | `████████████████░░░░` |
| `0x090000` | 254/281 | 17,656 |  82.9% | `█████████████████░░░` |
| `0x0A0000` | 227/248 | 43,814 |  82.8% | `█████████████████░░░` |
| `0x0B0000` | 136/153 | 22,218 |  93.8% | `███████████████████░` |
| `0x120000` | 0/15 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/4 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1669 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
