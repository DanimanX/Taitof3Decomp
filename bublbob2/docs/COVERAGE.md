# Decompilation coverage — Bubble Bobble II (maincpu)

**89.2% decompiled · 10.8% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1817 / 2205 | 149,614 / 167,750 | **89.2%** |
| …of which verified bit-exact vs MAME | 54 | 3,806 | 2.3% |
| **Remaining** | 388 | 18,136 | **10.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 161/306 | 15,222 |  70.8% | `██████████████░░░░░░` |
| `0x010000` | 148/177 | 17,678 |  85.5% | `█████████████████░░░` |
| `0x040000` | 105/124 | 10,826 |  89.9% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 10/25 | 2,122 |  43.3% | `█████████░░░░░░░░░░░` |
| `0x0A0000` | 299/327 | 22,440 |  88.4% | `██████████████████░░` |
| `0x0B0000` | 162/192 | 18,490 |  90.6% | `██████████████████░░` |
| `0x0C0000` | 362/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 359/383 | 26,868 |  93.9% | `███████████████████░` |
| `0x0E0000` | 167/243 | 12,408 |  84.3% | `█████████████████░░░` |
| `0x0F0000` | 44/50 | 3,388 |  96.1% | `███████████████████░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
