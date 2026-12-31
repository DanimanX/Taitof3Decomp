# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**71.4% decompiled · 28.6% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1307 / 1669 | 113,316 / 158,688 | **71.4%** |
| …of which verified bit-exact vs MAME | 1044 | 93,974 | 59.2% |
| **Remaining** | 362 | 45,372 | **28.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 252/344 | 29,434 |  53.3% | `███████████░░░░░░░░░` |
| `0x010000` | 0/2 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 89/118 | 7,508 |  72.4% | `██████████████░░░░░░` |
| `0x050000` | 13/40 | 4,038 |  26.6% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 90/162 | 15,368 |  54.5% | `███████████░░░░░░░░░` |
| `0x070000` | 1/8 | 1,018 |   2.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 250/290 | 16,578 |  77.8% | `████████████████░░░░` |
| `0x090000` | 254/281 | 17,656 |  82.9% | `█████████████████░░░` |
| `0x0A0000` | 223/248 | 43,814 |  78.4% | `████████████████░░░░` |
| `0x0B0000` | 135/153 | 22,218 |  93.8% | `███████████████████░` |
| `0x120000` | 0/15 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/4 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1669 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
