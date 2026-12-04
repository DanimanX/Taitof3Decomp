# Decompilation coverage — Bubble Bobble II (maincpu)

**83.0% decompiled · 17.0% remaining**  
`█████████████████████████████████░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1688 / 2205 | 139,194 / 167,750 | **83.0%** |
| …of which verified bit-exact vs MAME | 1418 | 123,784 | 73.8% |
| **Remaining** | 517 | 28,556 | **17.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 142/306 | 15,222 |  61.0% | `████████████░░░░░░░░` |
| `0x010000` | 130/177 | 17,678 |  77.0% | `███████████████░░░░░` |
| `0x040000` | 101/124 | 10,826 |  87.5% | `█████████████████░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 9/25 | 2,122 |  42.2% | `████████░░░░░░░░░░░░` |
| `0x0A0000` | 274/327 | 22,440 |  80.6% | `████████████████░░░░` |
| `0x0B0000` | 157/192 | 18,490 |  86.3% | `█████████████████░░░` |
| `0x0C0000` | 354/374 | 38,266 |  95.9% | `███████████████████░` |
| `0x0D0000` | 346/383 | 26,868 |  87.4% | `█████████████████░░░` |
| `0x0E0000` | 135/243 | 12,408 |  70.7% | `██████████████░░░░░░` |
| `0x0F0000` | 40/50 | 3,388 |  86.8% | `█████████████████░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
