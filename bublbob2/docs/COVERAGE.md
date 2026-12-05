# Decompilation coverage — Bubble Bobble II (maincpu)

**88.2% decompiled · 11.8% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1779 / 2205 | 147,920 / 167,750 | **88.2%** |
| …of which verified bit-exact vs MAME | 20 | 2,214 | 1.3% |
| **Remaining** | 426 | 19,830 | **11.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 157/306 | 15,222 |  70.3% | `██████████████░░░░░░` |
| `0x010000` | 143/177 | 17,678 |  85.1% | `█████████████████░░░` |
| `0x040000` | 101/124 | 10,826 |  87.5% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 10/25 | 2,122 |  43.3% | `█████████░░░░░░░░░░░` |
| `0x0A0000` | 299/327 | 22,440 |  88.4% | `██████████████████░░` |
| `0x0B0000` | 162/192 | 18,490 |  90.6% | `██████████████████░░` |
| `0x0C0000` | 362/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 352/383 | 26,868 |  92.2% | `██████████████████░░` |
| `0x0E0000` | 150/243 | 12,408 |  77.8% | `████████████████░░░░` |
| `0x0F0000` | 43/50 | 3,388 |  95.4% | `███████████████████░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
