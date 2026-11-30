# Decompilation coverage — Bubble Bobble II (maincpu)

**7.9% decompiled · 92.1% remaining**  
`███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 126 / 2205 | 13,264 / 167,750 | **7.9%** |
| …of which verified bit-exact vs MAME | 91 | 9,420 | 5.6% |
| **Remaining** | 2079 | 154,486 | **92.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 18/306 | 15,222 |   8.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 24/177 | 17,678 |  12.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 29/124 | 10,826 |  39.6% | `████████░░░░░░░░░░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/25 | 2,122 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 10/327 | 22,440 |   4.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 15/192 | 18,490 |   7.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0C0000` | 4/374 | 38,266 |   1.7% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0D0000` | 0/383 | 26,868 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 14/243 | 12,408 |  12.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 12/50 | 3,388 |  26.7% | `█████░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
