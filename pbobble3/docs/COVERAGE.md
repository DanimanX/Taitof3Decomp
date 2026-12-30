# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**43.1% decompiled · 56.9% remaining**  
`█████████████████░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 856 / 1632 | 68,450 / 158,688 | **43.1%** |
| …of which verified bit-exact vs MAME | 640 | 51,732 | 32.6% |
| **Remaining** | 776 | 90,238 | **56.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 144/343 | 29,434 |  28.5% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 60/118 | 7,508 |  41.3% | `████████░░░░░░░░░░░░` |
| `0x050000` | 7/40 | 4,038 |   9.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 52/125 | 15,368 |  19.3% | `████░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 184/291 | 16,578 |  62.5% | `█████████████░░░░░░░` |
| `0x090000` | 188/279 | 17,656 |  64.9% | `█████████████░░░░░░░` |
| `0x0A0000` | 130/249 | 43,814 |  43.9% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 91/147 | 22,218 |  56.5% | `███████████░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
