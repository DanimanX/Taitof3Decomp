# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**27.4% decompiled · 72.6% remaining**  
`███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 434 / 1632 | 43,402 / 158,688 | **27.4%** |
| …of which verified bit-exact vs MAME | 310 | 33,534 | 21.1% |
| **Remaining** | 1198 | 115,286 | **72.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 73/343 | 29,434 |  15.3% | `███░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 5/118 | 7,508 |   1.8% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 1/40 | 4,038 |   0.6% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 5/125 | 15,368 |   1.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 101/291 | 16,578 |  35.6% | `███████░░░░░░░░░░░░░` |
| `0x090000` | 92/279 | 17,656 |  30.6% | `██████░░░░░░░░░░░░░░` |
| `0x0A0000` | 95/249 | 43,814 |  38.3% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 62/147 | 22,218 |  46.9% | `█████████░░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
