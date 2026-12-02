# Decompilation coverage — Bubble Bobble II (maincpu)

**33.7% decompiled · 66.3% remaining**  
`█████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 509 / 2205 | 56,540 / 167,750 | **33.7%** |
| …of which verified bit-exact vs MAME | 401 | 48,240 | 28.8% |
| **Remaining** | 1696 | 111,210 | **66.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 97/306 | 15,222 |  47.6% | `██████████░░░░░░░░░░` |
| `0x010000` | 88/177 | 17,678 |  49.0% | `██████████░░░░░░░░░░` |
| `0x040000` | 55/124 | 10,826 |  65.0% | `█████████████░░░░░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/25 | 2,122 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 24/327 | 22,440 |   7.2% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 44/192 | 18,490 |  25.1% | `█████░░░░░░░░░░░░░░░` |
| `0x0C0000` | 162/374 | 38,266 |  62.4% | `████████████░░░░░░░░` |
| `0x0D0000` | 2/383 | 26,868 |   0.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 22/243 | 12,408 |  17.9% | `████░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 15/50 | 3,388 |  32.9% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
