# Decompilation coverage — Bubble Bobble II (maincpu)

**98.3% decompiled · 1.7% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2162 / 2205 | 164,916 / 167,750 | **98.3%** |
| …of which verified bit-exact vs MAME | 1865 | 147,722 | 88.1% |
| **Remaining** | 43 | 2,834 | **1.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 295/306 | 15,222 |  94.9% | `███████████████████░` |
| `0x010000` | 175/177 | 17,678 |  99.9% | `████████████████████` |
| `0x040000` | 116/124 | 10,826 |  96.2% | `███████████████████░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 24/25 | 2,122 |  99.2% | `████████████████████` |
| `0x0A0000` | 323/327 | 22,440 |  97.0% | `███████████████████░` |
| `0x0B0000` | 188/192 | 18,490 |  98.5% | `████████████████████` |
| `0x0C0000` | 373/374 | 38,266 |  99.8% | `████████████████████` |
| `0x0D0000` | 382/383 | 26,868 |  99.0% | `████████████████████` |
| `0x0E0000` | 236/243 | 12,408 |  97.8% | `████████████████████` |
| `0x0F0000` | 50/50 | 3,388 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
