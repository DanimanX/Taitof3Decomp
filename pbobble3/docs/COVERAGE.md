# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**65.4% decompiled · 34.6% remaining**  
`██████████████████████████░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1164 / 1632 | 103,856 / 158,688 | **65.4%** |
| …of which verified bit-exact vs MAME | 909 | 85,474 | 53.9% |
| **Remaining** | 468 | 54,832 | **34.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 202/343 | 29,434 |  44.9% | `█████████░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 78/118 | 7,508 |  66.6% | `█████████████░░░░░░░` |
| `0x050000` | 12/40 | 4,038 |  26.1% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 80/125 | 15,368 |  42.1% | `████████░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 231/291 | 16,578 |  74.9% | `███████████████░░░░░` |
| `0x090000` | 233/279 | 17,656 |  75.8% | `███████████████░░░░░` |
| `0x0A0000` | 205/249 | 43,814 |  74.4% | `███████████████░░░░░` |
| `0x0B0000` | 123/147 | 22,218 |  88.8% | `██████████████████░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
