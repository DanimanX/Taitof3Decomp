# Decompilation coverage — Bubble Bobble II (maincpu)

**97.3% decompiled · 2.7% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2143 / 2205 | 163,174 / 167,750 | **97.3%** |
| …of which verified bit-exact vs MAME | 1846 | 145,980 | 87.0% |
| **Remaining** | 62 | 4,576 | **2.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 293/306 | 15,222 |  94.9% | `███████████████████░` |
| `0x010000` | 172/177 | 17,678 |  98.3% | `████████████████████` |
| `0x040000` | 114/124 | 10,826 |  93.9% | `███████████████████░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 23/25 | 2,122 |  99.2% | `████████████████████` |
| `0x0A0000` | 321/327 | 22,440 |  95.8% | `███████████████████░` |
| `0x0B0000` | 186/192 | 18,490 |  98.5% | `████████████████████` |
| `0x0C0000` | 370/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 379/383 | 26,868 |  97.9% | `████████████████████` |
| `0x0E0000` | 235/243 | 12,408 |  97.8% | `████████████████████` |
| `0x0F0000` | 50/50 | 3,388 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
