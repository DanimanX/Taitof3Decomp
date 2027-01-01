# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**86.8% decompiled · 13.2% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1491 / 1669 | 137,802 / 158,688 | **86.8%** |
| …of which verified bit-exact vs MAME | 1225 | 118,268 | 74.5% |
| **Remaining** | 178 | 20,886 | **13.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 321/344 | 29,434 |  86.8% | `█████████████████░░░` |
| `0x010000` | 0/2 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 93/118 | 7,508 |  75.2% | `███████████████░░░░░` |
| `0x050000` | 16/40 | 4,038 |  41.6% | `████████░░░░░░░░░░░░` |
| `0x060000` | 123/162 | 15,368 |  74.0% | `███████████████░░░░░` |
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
