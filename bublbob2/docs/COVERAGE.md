# Decompilation coverage — Bubble Bobble II (maincpu)

**81.5% decompiled · 18.5% remaining**  
`█████████████████████████████████░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1650 / 2205 | 136,758 / 167,750 | **81.5%** |
| …of which verified bit-exact vs MAME | 1383 | 121,422 | 72.4% |
| **Remaining** | 555 | 30,992 | **18.5%** |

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
| `0x0A0000` | 274/327 | 22,440 |  80.6% | `████████████████░░░░` |
| `0x0B0000` | 157/192 | 18,490 |  86.3% | `█████████████████░░░` |
| `0x0C0000` | 354/374 | 38,266 |  95.9% | `███████████████████░` |
| `0x0D0000` | 346/383 | 26,868 |  87.4% | `█████████████████░░░` |
| `0x0E0000` | 134/243 | 12,408 |  70.5% | `██████████████░░░░░░` |
| `0x0F0000` | 31/50 | 3,388 |  70.9% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
