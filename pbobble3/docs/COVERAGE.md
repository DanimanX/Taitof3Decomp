# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**30.7% decompiled · 69.3% remaining**  
`████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 538 / 1632 | 48,710 / 158,688 | **30.7%** |
| …of which verified bit-exact vs MAME | 383 | 35,926 | 22.6% |
| **Remaining** | 1094 | 109,978 | **69.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 86/343 | 29,434 |  17.1% | `███░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 12/118 | 7,508 |   4.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/40 | 4,038 |   1.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 16/125 | 15,368 |   3.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 124/291 | 16,578 |  40.5% | `████████░░░░░░░░░░░░` |
| `0x090000` | 129/279 | 17,656 |  45.0% | `█████████░░░░░░░░░░░` |
| `0x0A0000` | 107/249 | 43,814 |  40.2% | `████████░░░░░░░░░░░░` |
| `0x0B0000` | 62/147 | 22,218 |  46.9% | `█████████░░░░░░░░░░░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
