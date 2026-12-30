# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**37.6% decompiled · 62.4% remaining**  
`███████████████░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 733 / 1632 | 59,658 / 158,688 | **37.6%** |
| …of which verified bit-exact vs MAME | 533 | 43,506 | 27.4% |
| **Remaining** | 899 | 99,030 | **62.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 125/343 | 29,434 |  23.5% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 34/118 | 7,508 |  19.4% | `████░░░░░░░░░░░░░░░░` |
| `0x050000` | 6/40 | 4,038 |   7.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 40/125 | 15,368 |  13.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 159/291 | 16,578 |  52.5% | `██████████░░░░░░░░░░` |
| `0x090000` | 171/279 | 17,656 |  57.7% | `████████████░░░░░░░░` |
| `0x0A0000` | 116/249 | 43,814 |  41.5% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 82/147 | 22,218 |  53.6% | `███████████░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
