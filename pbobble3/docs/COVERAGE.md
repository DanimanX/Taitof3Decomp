# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**39.2% decompiled · 60.8% remaining**  
`████████████████░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 771 / 1632 | 62,168 / 158,688 | **39.2%** |
| …of which verified bit-exact vs MAME | 565 | 45,720 | 28.8% |
| **Remaining** | 861 | 96,520 | **60.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 134/343 | 29,434 |  25.6% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 38/118 | 7,508 |  22.5% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 7/40 | 4,038 |   9.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 42/125 | 15,368 |  14.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 167/291 | 16,578 |  55.6% | `███████████░░░░░░░░░` |
| `0x090000` | 176/279 | 17,656 |  59.5% | `████████████░░░░░░░░` |
| `0x0A0000` | 120/249 | 43,814 |  42.1% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 87/147 | 22,218 |  55.1% | `███████████░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
