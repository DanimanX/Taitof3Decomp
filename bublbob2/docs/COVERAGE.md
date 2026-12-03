# Decompilation coverage — Bubble Bobble II (maincpu)

**43.9% decompiled · 56.1% remaining**  
`██████████████████░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 687 / 2205 | 73,606 / 167,750 | **43.9%** |
| …of which verified bit-exact vs MAME | 554 | 63,790 | 38.0% |
| **Remaining** | 1518 | 94,144 | **56.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 97/306 | 15,222 |  47.6% | `██████████░░░░░░░░░░` |
| `0x010000` | 119/177 | 17,678 |  75.5% | `███████████████░░░░░` |
| `0x040000` | 85/124 | 10,826 |  85.4% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 8/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 127/327 | 22,440 |  47.0% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 47/192 | 18,490 |  26.0% | `█████░░░░░░░░░░░░░░░` |
| `0x0C0000` | 164/374 | 38,266 |  62.6% | `█████████████░░░░░░░` |
| `0x0D0000` | 2/383 | 26,868 |   0.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 22/243 | 12,408 |  17.9% | `████░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 16/50 | 3,388 |  36.3% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
