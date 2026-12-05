# Decompilation coverage — Bubble Bobble II (maincpu)

**90.2% decompiled · 9.8% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1880 / 2205 | 151,230 / 167,750 | **90.2%** |
| …of which verified bit-exact vs MAME | 1478 | 125,370 | 74.7% |
| **Remaining** | 325 | 16,520 | **9.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 182/306 | 15,222 |  73.3% | `███████████████░░░░░` |
| `0x010000` | 161/177 | 17,678 |  86.1% | `█████████████████░░░` |
| `0x040000` | 105/124 | 10,826 |  89.9% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 11/25 | 2,122 |  43.4% | `█████████░░░░░░░░░░░` |
| `0x0A0000` | 301/327 | 22,440 |  89.1% | `██████████████████░░` |
| `0x0B0000` | 164/192 | 18,490 |  91.7% | `██████████████████░░` |
| `0x0C0000` | 363/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 359/383 | 26,868 |  93.9% | `███████████████████░` |
| `0x0E0000` | 190/243 | 12,408 |  90.3% | `██████████████████░░` |
| `0x0F0000` | 44/50 | 3,388 |  96.1% | `███████████████████░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
