# Decompilation coverage — Bubble Bobble II (maincpu)

**95.4% decompiled · 4.6% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2015 / 2205 | 160,068 / 167,750 | **95.4%** |
| …of which verified bit-exact vs MAME | 1711 | 141,450 | 84.3% |
| **Remaining** | 190 | 7,682 | **4.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 251/306 | 15,222 |  90.8% | `██████████████████░░` |
| `0x010000` | 171/177 | 17,678 |  97.5% | `███████████████████░` |
| `0x040000` | 109/124 | 10,826 |  91.2% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 17/25 | 2,122 |  77.1% | `███████████████░░░░░` |
| `0x0A0000` | 310/327 | 22,440 |  93.7% | `███████████████████░` |
| `0x0B0000` | 178/192 | 18,490 |  97.2% | `███████████████████░` |
| `0x0C0000` | 363/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 364/383 | 26,868 |  96.5% | `███████████████████░` |
| `0x0E0000` | 206/243 | 12,408 |  94.1% | `███████████████████░` |
| `0x0F0000` | 46/50 | 3,388 |  99.4% | `████████████████████` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
