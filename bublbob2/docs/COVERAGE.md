# Decompilation coverage — Bubble Bobble II (maincpu)

**96.1% decompiled · 3.9% remaining**  
`██████████████████████████████████████░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2032 / 2205 | 161,252 / 167,750 | **96.1%** |
| …of which verified bit-exact vs MAME | 1728 | 142,634 | 85.0% |
| **Remaining** | 173 | 6,498 | **3.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 259/306 | 15,222 |  92.7% | `███████████████████░` |
| `0x010000` | 171/177 | 17,678 |  97.5% | `███████████████████░` |
| `0x040000` | 110/124 | 10,826 |  92.4% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 19/25 | 2,122 |  90.1% | `██████████████████░░` |
| `0x0A0000` | 311/327 | 22,440 |  93.8% | `███████████████████░` |
| `0x0B0000` | 180/192 | 18,490 |  98.4% | `████████████████████` |
| `0x0C0000` | 363/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 365/383 | 26,868 |  97.2% | `███████████████████░` |
| `0x0E0000` | 207/243 | 12,408 |  94.3% | `███████████████████░` |
| `0x0F0000` | 47/50 | 3,388 |  99.9% | `████████████████████` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
