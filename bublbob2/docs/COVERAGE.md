# Decompilation coverage — Bubble Bobble II (maincpu)

**90.4% decompiled · 9.6% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1885 / 2205 | 151,724 / 167,750 | **90.4%** |
| …of which verified bit-exact vs MAME | 1486 | 126,182 | 75.2% |
| **Remaining** | 320 | 16,026 | **9.6%** |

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
| `0x0B0000` | 166/192 | 18,490 |  93.0% | `███████████████████░` |
| `0x0C0000` | 363/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 359/383 | 26,868 |  93.9% | `███████████████████░` |
| `0x0E0000` | 193/243 | 12,408 |  92.3% | `██████████████████░░` |
| `0x0F0000` | 44/50 | 3,388 |  96.1% | `███████████████████░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
