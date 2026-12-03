# Decompilation coverage — Bubble Bobble II (maincpu)

**64.0% decompiled · 36.0% remaining**  
`██████████████████████████░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1143 / 2205 | 107,372 / 167,750 | **64.0%** |
| …of which verified bit-exact vs MAME | 944 | 95,746 | 57.1% |
| **Remaining** | 1062 | 60,378 | **36.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 117/306 | 15,222 |  49.4% | `██████████░░░░░░░░░░` |
| `0x010000` | 129/177 | 17,678 |  76.7% | `███████████████░░░░░` |
| `0x040000` | 99/124 | 10,826 |  86.9% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 9/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 240/327 | 22,440 |  78.6% | `████████████████░░░░` |
| `0x0B0000` | 142/192 | 18,490 |  85.1% | `█████████████████░░░` |
| `0x0C0000` | 308/374 | 38,266 |  94.1% | `███████████████████░` |
| `0x0D0000` | 58/383 | 26,868 |  11.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 25/243 | 12,408 |  18.6% | `████░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 16/50 | 3,388 |  36.3% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
