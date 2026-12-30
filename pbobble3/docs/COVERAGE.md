# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**63.6% decompiled · 36.4% remaining**  
`█████████████████████████░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1062 / 1632 | 100,884 / 158,688 | **63.6%** |
| …of which verified bit-exact vs MAME | 818 | 82,812 | 52.2% |
| **Remaining** | 570 | 57,804 | **36.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 181/343 | 29,434 |  44.0% | `█████████░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 77/118 | 7,508 |  66.5% | `█████████████░░░░░░░` |
| `0x050000` | 11/40 | 4,038 |  25.8% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 80/125 | 15,368 |  42.1% | `████████░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 210/291 | 16,578 |  73.7% | `███████████████░░░░░` |
| `0x090000` | 203/279 | 17,656 |  73.7% | `███████████████░░░░░` |
| `0x0A0000` | 185/249 | 43,814 |  71.1% | `██████████████░░░░░░` |
| `0x0B0000` | 115/147 | 22,218 |  85.7% | `█████████████████░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
