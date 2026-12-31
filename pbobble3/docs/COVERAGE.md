# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**72.2% decompiled · 27.8% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1310 / 1669 | 114,552 / 158,688 | **72.2%** |
| …of which verified bit-exact vs MAME | 1047 | 95,210 | 60.0% |
| **Remaining** | 359 | 44,136 | **27.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 253/344 | 29,434 |  55.5% | `███████████░░░░░░░░░` |
| `0x010000` | 0/2 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 89/118 | 7,508 |  72.4% | `██████████████░░░░░░` |
| `0x050000` | 13/40 | 4,038 |  26.6% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 91/162 | 15,368 |  56.4% | `███████████░░░░░░░░░` |
| `0x070000` | 1/8 | 1,018 |   2.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 251/290 | 16,578 |  79.5% | `████████████████░░░░` |
| `0x090000` | 254/281 | 17,656 |  82.9% | `█████████████████░░░` |
| `0x0A0000` | 223/248 | 43,814 |  78.4% | `████████████████░░░░` |
| `0x0B0000` | 135/153 | 22,218 |  93.8% | `███████████████████░` |
| `0x120000` | 0/15 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/4 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1669 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
