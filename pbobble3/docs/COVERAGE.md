# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**34.7% decompiled · 65.3% remaining**  
`██████████████░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 658 / 1632 | 55,028 / 158,688 | **34.7%** |
| …of which verified bit-exact vs MAME | 467 | 39,626 | 25.0% |
| **Remaining** | 974 | 103,660 | **65.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 114/343 | 29,434 |  21.2% | `████░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 24/118 | 7,508 |  11.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/40 | 4,038 |   1.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 24/125 | 15,368 |   6.0% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 149/291 | 16,578 |  48.8% | `██████████░░░░░░░░░░` |
| `0x090000` | 160/279 | 17,656 |  54.3% | `███████████░░░░░░░░░` |
| `0x0A0000` | 109/249 | 43,814 |  40.4% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 76/147 | 22,218 |  51.9% | `██████████░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
