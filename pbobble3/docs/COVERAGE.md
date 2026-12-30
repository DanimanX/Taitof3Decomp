# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**45.9% decompiled · 54.1% remaining**  
`██████████████████░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 905 / 1632 | 72,790 / 158,688 | **45.9%** |
| …of which verified bit-exact vs MAME | 683 | 55,972 | 35.3% |
| **Remaining** | 727 | 85,898 | **54.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 150/343 | 29,434 |  30.5% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 69/118 | 7,508 |  50.9% | `██████████░░░░░░░░░░` |
| `0x050000` | 7/40 | 4,038 |   9.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 57/125 | 15,368 |  22.4% | `████░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 192/291 | 16,578 |  65.9% | `█████████████░░░░░░░` |
| `0x090000` | 192/279 | 17,656 |  66.9% | `█████████████░░░░░░░` |
| `0x0A0000` | 142/249 | 43,814 |  46.6% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 96/147 | 22,218 |  58.7% | `████████████░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
