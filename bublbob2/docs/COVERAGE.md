# Decompilation coverage — Bubble Bobble II (maincpu)

**63.4% decompiled · 36.6% remaining**  
`█████████████████████████░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1074 / 2205 | 106,394 / 167,750 | **63.4%** |
| …of which verified bit-exact vs MAME | 879 | 94,866 | 56.6% |
| **Remaining** | 1131 | 61,356 | **36.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 100/306 | 15,222 |  48.3% | `██████████░░░░░░░░░░` |
| `0x010000` | 120/177 | 17,678 |  76.1% | `███████████████░░░░░` |
| `0x040000` | 85/124 | 10,826 |  85.4% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 8/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 214/327 | 22,440 |  76.4% | `███████████████░░░░░` |
| `0x0B0000` | 142/192 | 18,490 |  85.1% | `█████████████████░░░` |
| `0x0C0000` | 308/374 | 38,266 |  94.1% | `███████████████████░` |
| `0x0D0000` | 58/383 | 26,868 |  11.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 23/243 | 12,408 |  18.1% | `████░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 16/50 | 3,388 |  36.3% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
