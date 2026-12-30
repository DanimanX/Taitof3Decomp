# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**41.9% decompiled · 58.1% remaining**  
`█████████████████░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 832 / 1632 | 66,430 / 158,688 | **41.9%** |
| …of which verified bit-exact vs MAME | 616 | 49,644 | 31.3% |
| **Remaining** | 800 | 92,258 | **58.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 137/343 | 29,434 |  26.4% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 54/118 | 7,508 |  35.2% | `███████░░░░░░░░░░░░░` |
| `0x050000` | 7/40 | 4,038 |   9.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 48/125 | 15,368 |  17.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 183/291 | 16,578 |  62.0% | `████████████░░░░░░░░` |
| `0x090000` | 185/279 | 17,656 |  63.4% | `█████████████░░░░░░░` |
| `0x0A0000` | 129/249 | 43,814 |  43.7% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 89/147 | 22,218 |  55.8% | `███████████░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
