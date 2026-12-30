# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**53.9% decompiled · 46.1% remaining**  
`██████████████████████░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1006 / 1632 | 85,504 / 158,688 | **53.9%** |
| …of which verified bit-exact vs MAME | 768 | 67,326 | 42.4% |
| **Remaining** | 626 | 73,184 | **46.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 168/343 | 29,434 |  37.6% | `████████░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 77/118 | 7,508 |  65.1% | `█████████████░░░░░░░` |
| `0x050000` | 10/40 | 4,038 |  19.4% | `████░░░░░░░░░░░░░░░░` |
| `0x060000` | 75/125 | 15,368 |  36.3% | `███████░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 206/291 | 16,578 |  76.5% | `███████████████░░░░░` |
| `0x090000` | 203/279 | 17,656 |  71.8% | `██████████████░░░░░░` |
| `0x0A0000` | 163/249 | 43,814 |  53.9% | `███████████░░░░░░░░░` |
| `0x0B0000` | 104/147 | 22,218 |  64.1% | `█████████████░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
