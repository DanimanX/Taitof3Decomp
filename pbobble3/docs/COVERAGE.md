# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**59.7% decompiled · 40.3% remaining**  
`████████████████████████░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1049 / 1632 | 94,700 / 158,688 | **59.7%** |
| …of which verified bit-exact vs MAME | 807 | 76,648 | 48.3% |
| **Remaining** | 583 | 63,988 | **40.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 178/343 | 29,434 |  43.8% | `█████████░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 78/118 | 7,508 |  67.8% | `██████████████░░░░░░` |
| `0x050000` | 11/40 | 4,038 |  25.8% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 78/125 | 15,368 |  40.6% | `████████░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 207/291 | 16,578 |  77.7% | `████████████████░░░░` |
| `0x090000` | 206/279 | 17,656 |  75.6% | `███████████████░░░░░` |
| `0x0A0000` | 181/249 | 43,814 |  62.2% | `████████████░░░░░░░░` |
| `0x0B0000` | 110/147 | 22,218 |  71.7% | `██████████████░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
