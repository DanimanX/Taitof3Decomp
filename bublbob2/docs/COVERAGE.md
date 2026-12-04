# Decompilation coverage — Bubble Bobble II (maincpu)

**84.0% decompiled · 16.0% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1709 / 2205 | 140,928 / 167,750 | **84.0%** |
| …of which verified bit-exact vs MAME | 1435 | 125,462 | 74.8% |
| **Remaining** | 496 | 26,822 | **16.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 150/306 | 15,222 |  65.1% | `█████████████░░░░░░░` |
| `0x010000` | 139/177 | 17,678 |  82.7% | `█████████████████░░░` |
| `0x040000` | 101/124 | 10,826 |  87.5% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 9/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 275/327 | 22,440 |  80.8% | `████████████████░░░░` |
| `0x0B0000` | 157/192 | 18,490 |  86.3% | `█████████████████░░░` |
| `0x0C0000` | 354/374 | 38,266 |  95.9% | `███████████████████░` |
| `0x0D0000` | 346/383 | 26,868 |  87.4% | `█████████████████░░░` |
| `0x0E0000` | 137/243 | 12,408 |  71.0% | `██████████████░░░░░░` |
| `0x0F0000` | 41/50 | 3,388 |  87.3% | `█████████████████░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
