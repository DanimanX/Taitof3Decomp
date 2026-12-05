# Decompilation coverage — Bubble Bobble II (maincpu)

**96.4% decompiled · 3.6% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2065 / 2205 | 161,628 / 167,750 | **96.4%** |
| …of which verified bit-exact vs MAME | 1761 | 143,010 | 85.3% |
| **Remaining** | 140 | 6,122 | **3.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 271/306 | 15,222 |  93.1% | `███████████████████░` |
| `0x010000` | 171/177 | 17,678 |  97.5% | `███████████████████░` |
| `0x040000` | 110/124 | 10,826 |  92.4% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 20/25 | 2,122 |  90.1% | `██████████████████░░` |
| `0x0A0000` | 312/327 | 22,440 |  93.9% | `███████████████████░` |
| `0x0B0000` | 181/192 | 18,490 |  98.5% | `████████████████████` |
| `0x0C0000` | 363/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 365/383 | 26,868 |  97.2% | `███████████████████░` |
| `0x0E0000` | 225/243 | 12,408 |  96.5% | `███████████████████░` |
| `0x0F0000` | 47/50 | 3,388 |  99.9% | `████████████████████` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
