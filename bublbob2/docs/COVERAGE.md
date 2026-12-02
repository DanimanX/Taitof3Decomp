# Decompilation coverage — Bubble Bobble II (maincpu)

**27.2% decompiled · 72.8% remaining**  
`███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 399 / 2205 | 45,658 / 167,750 | **27.2%** |
| …of which verified bit-exact vs MAME | 301 | 38,002 | 22.7% |
| **Remaining** | 1806 | 122,092 | **72.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 35/306 | 15,222 |  13.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x010000` | 66/177 | 17,678 |  32.5% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 35/124 | 10,826 |  42.7% | `█████████░░░░░░░░░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/25 | 2,122 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 23/327 | 22,440 |   7.0% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 43/192 | 18,490 |  25.1% | `█████░░░░░░░░░░░░░░░` |
| `0x0C0000` | 162/374 | 38,266 |  62.4% | `████████████░░░░░░░░` |
| `0x0D0000` | 2/383 | 26,868 |   0.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 21/243 | 12,408 |  17.9% | `████░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 12/50 | 3,388 |  26.7% | `█████░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
