# Decompilation coverage — Bubble Bobble II (maincpu)

**94.7% decompiled · 5.3% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1984 / 2205 | 158,856 / 167,750 | **94.7%** |
| …of which verified bit-exact vs MAME | 1602 | 134,124 | 80.0% |
| **Remaining** | 221 | 8,894 | **5.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 246/306 | 15,222 |  89.3% | `██████████████████░░` |
| `0x010000` | 164/177 | 17,678 |  96.3% | `███████████████████░` |
| `0x040000` | 109/124 | 10,826 |  91.2% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 15/25 | 2,122 |  71.3% | `██████████████░░░░░░` |
| `0x0A0000` | 305/327 | 22,440 |  93.1% | `███████████████████░` |
| `0x0B0000` | 176/192 | 18,490 |  96.4% | `███████████████████░` |
| `0x0C0000` | 363/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 361/383 | 26,868 |  95.6% | `███████████████████░` |
| `0x0E0000` | 201/243 | 12,408 |  94.1% | `███████████████████░` |
| `0x0F0000` | 44/50 | 3,388 |  96.1% | `███████████████████░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
