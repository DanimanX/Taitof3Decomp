# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**35.9% decompiled · 64.1% remaining**  
`██████████████░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 691 / 1632 | 56,962 / 158,688 | **35.9%** |
| …of which verified bit-exact vs MAME | 495 | 41,138 | 25.9% |
| **Remaining** | 941 | 101,726 | **64.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 119/343 | 29,434 |  22.2% | `████░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 29/118 | 7,508 |  15.2% | `███░░░░░░░░░░░░░░░░░` |
| `0x050000` | 3/40 | 4,038 |   2.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 31/125 | 15,368 |   9.4% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 157/291 | 16,578 |  51.7% | `██████████░░░░░░░░░░` |
| `0x090000` | 163/279 | 17,656 |  54.9% | `███████████░░░░░░░░░` |
| `0x0A0000` | 112/249 | 43,814 |  40.8% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 77/147 | 22,218 |  52.2% | `██████████░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
