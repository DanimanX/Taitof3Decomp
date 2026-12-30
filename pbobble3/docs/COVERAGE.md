# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**35.5% decompiled · 64.5% remaining**  
`██████████████░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 678 / 1632 | 56,278 / 158,688 | **35.5%** |
| …of which verified bit-exact vs MAME | 483 | 40,468 | 25.5% |
| **Remaining** | 954 | 102,410 | **64.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 115/343 | 29,434 |  21.4% | `████░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 28/118 | 7,508 |  14.4% | `███░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/40 | 4,038 |   1.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 29/125 | 15,368 |   8.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 156/291 | 16,578 |  51.3% | `██████████░░░░░░░░░░` |
| `0x090000` | 161/279 | 17,656 |  54.6% | `███████████░░░░░░░░░` |
| `0x0A0000` | 110/249 | 43,814 |  40.5% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 77/147 | 22,218 |  52.2% | `██████████░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
