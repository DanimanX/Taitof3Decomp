# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**36.8% decompiled · 63.2% remaining**  
`███████████████░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 714 / 1632 | 58,366 / 158,688 | **36.8%** |
| …of which verified bit-exact vs MAME | 516 | 42,410 | 26.7% |
| **Remaining** | 918 | 100,322 | **63.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 123/343 | 29,434 |  23.0% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 30/118 | 7,508 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x050000` | 6/40 | 4,038 |   7.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 37/125 | 15,368 |  11.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 158/291 | 16,578 |  52.0% | `██████████░░░░░░░░░░` |
| `0x090000` | 169/279 | 17,656 |  57.0% | `███████████░░░░░░░░░` |
| `0x0A0000` | 112/249 | 43,814 |  40.8% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 79/147 | 22,218 |  52.7% | `███████████░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
