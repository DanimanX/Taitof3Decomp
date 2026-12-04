# Decompilation coverage — Bubble Bobble II (maincpu)

**83.8% decompiled · 16.2% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1703 / 2205 | 140,542 / 167,750 | **83.8%** |
| …of which verified bit-exact vs MAME | 1431 | 125,124 | 74.6% |
| **Remaining** | 502 | 27,208 | **16.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 146/306 | 15,222 |  62.8% | `█████████████░░░░░░░` |
| `0x010000` | 138/177 | 17,678 |  82.5% | `█████████████████░░░` |
| `0x040000` | 101/124 | 10,826 |  87.5% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 9/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 275/327 | 22,440 |  80.8% | `████████████████░░░░` |
| `0x0B0000` | 157/192 | 18,490 |  86.3% | `█████████████████░░░` |
| `0x0C0000` | 354/374 | 38,266 |  95.9% | `███████████████████░` |
| `0x0D0000` | 346/383 | 26,868 |  87.4% | `█████████████████░░░` |
| `0x0E0000` | 137/243 | 12,408 |  71.0% | `██████████████░░░░░░` |
| `0x0F0000` | 40/50 | 3,388 |  86.8% | `█████████████████░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
