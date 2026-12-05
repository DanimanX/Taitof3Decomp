# Decompilation coverage — Bubble Bobble II (maincpu)

**94.8% decompiled · 5.2% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1999 / 2205 | 159,078 / 167,750 | **94.8%** |
| …of which verified bit-exact vs MAME | 1696 | 140,514 | 83.8% |
| **Remaining** | 206 | 8,672 | **5.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 247/306 | 15,222 |  89.3% | `██████████████████░░` |
| `0x010000` | 168/177 | 17,678 |  96.6% | `███████████████████░` |
| `0x040000` | 109/124 | 10,826 |  91.2% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 15/25 | 2,122 |  71.3% | `██████████████░░░░░░` |
| `0x0A0000` | 308/327 | 22,440 |  93.3% | `███████████████████░` |
| `0x0B0000` | 176/192 | 18,490 |  96.4% | `███████████████████░` |
| `0x0C0000` | 363/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 361/383 | 26,868 |  95.6% | `███████████████████░` |
| `0x0E0000` | 206/243 | 12,408 |  94.1% | `███████████████████░` |
| `0x0F0000` | 46/50 | 3,388 |  99.4% | `████████████████████` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
