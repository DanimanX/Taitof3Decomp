# Decompilation coverage — Bubble Bobble II (maincpu)

**61.2% decompiled · 38.8% remaining**  
`████████████████████████░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1018 / 2205 | 102,740 / 167,750 | **61.2%** |
| …of which verified bit-exact vs MAME | 825 | 91,126 | 54.3% |
| **Remaining** | 1187 | 65,010 | **38.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 99/306 | 15,222 |  48.3% | `██████████░░░░░░░░░░` |
| `0x010000` | 120/177 | 17,678 |  76.1% | `███████████████░░░░░` |
| `0x040000` | 85/124 | 10,826 |  85.4% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 8/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 214/327 | 22,440 |  76.4% | `███████████████░░░░░` |
| `0x0B0000` | 141/192 | 18,490 |  84.0% | `█████████████████░░░` |
| `0x0C0000` | 297/374 | 38,266 |  91.2% | `██████████████████░░` |
| `0x0D0000` | 16/383 | 26,868 |   2.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 22/243 | 12,408 |  17.9% | `████░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 16/50 | 3,388 |  36.3% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
