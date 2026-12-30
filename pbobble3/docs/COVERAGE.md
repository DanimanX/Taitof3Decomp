# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**68.7% decompiled · 31.3% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1271 / 1632 | 109,096 / 158,688 | **68.7%** |
| …of which verified bit-exact vs MAME | 1011 | 90,126 | 56.8% |
| **Remaining** | 361 | 49,592 | **31.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 234/343 | 29,434 |  49.2% | `██████████░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 87/118 | 7,508 |  70.6% | `██████████████░░░░░░` |
| `0x050000` | 13/40 | 4,038 |  26.6% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 84/125 | 15,368 |  45.1% | `█████████░░░░░░░░░░░` |
| `0x070000` | 1/8 | 1,018 |   2.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 248/291 | 16,578 |  77.0% | `███████████████░░░░░` |
| `0x090000` | 252/279 | 17,656 |  79.1% | `████████████████░░░░` |
| `0x0A0000` | 218/249 | 43,814 |  77.1% | `███████████████░░░░░` |
| `0x0B0000` | 134/147 | 22,218 |  93.5% | `███████████████████░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
