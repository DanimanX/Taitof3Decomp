# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**86.5% decompiled · 13.5% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1484 / 1669 | 137,234 / 158,688 | **86.5%** |
| …of which verified bit-exact vs MAME | 1218 | 117,700 | 74.2% |
| **Remaining** | 185 | 21,454 | **13.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 316/344 | 29,434 |  85.4% | `█████████████████░░░` |
| `0x010000` | 0/2 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 93/118 | 7,508 |  75.2% | `███████████████░░░░░` |
| `0x050000` | 16/40 | 4,038 |  41.6% | `████████░░░░░░░░░░░░` |
| `0x060000` | 121/162 | 15,368 |  72.9% | `███████████████░░░░░` |
| `0x070000` | 2/8 | 1,018 |   5.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 281/290 | 16,578 |  95.9% | `███████████████████░` |
| `0x090000` | 272/281 | 17,656 |  96.3% | `███████████████████░` |
| `0x0A0000` | 238/248 | 43,814 |  89.6% | `██████████████████░░` |
| `0x0B0000` | 145/153 | 22,218 |  96.2% | `███████████████████░` |
| `0x120000` | 0/15 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/4 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1669 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
