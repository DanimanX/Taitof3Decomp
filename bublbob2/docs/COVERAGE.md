# Decompilation coverage — Bubble Bobble II (maincpu)

**86.1% decompiled · 13.9% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1746 / 2205 | 144,372 / 167,750 | **86.1%** |
| …of which verified bit-exact vs MAME | 1468 | 128,560 | 76.6% |
| **Remaining** | 459 | 23,378 | **13.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 157/306 | 15,222 |  70.3% | `██████████████░░░░░░` |
| `0x010000` | 142/177 | 17,678 |  85.0% | `█████████████████░░░` |
| `0x040000` | 101/124 | 10,826 |  87.5% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 9/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 297/327 | 22,440 |  88.2% | `██████████████████░░` |
| `0x0B0000` | 161/192 | 18,490 |  89.3% | `██████████████████░░` |
| `0x0C0000` | 355/374 | 38,266 |  95.9% | `███████████████████░` |
| `0x0D0000` | 346/383 | 26,868 |  87.4% | `█████████████████░░░` |
| `0x0E0000` | 137/243 | 12,408 |  71.0% | `██████████████░░░░░░` |
| `0x0F0000` | 41/50 | 3,388 |  87.3% | `█████████████████░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
