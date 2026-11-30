# Decompilation coverage — Bubble Bobble II (maincpu)

**2.0% decompiled · 98.0% remaining**  
`█░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 40 / 2205 | 3,374 / 167,750 | **2.0%** |
| …of which verified bit-exact vs MAME | 28 | 2,110 | 1.3% |
| **Remaining** | 2165 | 164,376 | **98.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 9/306 | 15,222 |   4.9% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 11/177 | 17,678 |   5.0% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 4/124 | 10,826 |   0.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/25 | 2,122 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 2/327 | 22,440 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 1/192 | 18,490 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0C0000` | 1/374 | 38,266 |   0.8% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0D0000` | 0/383 | 26,868 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 4/243 | 12,408 |   7.0% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 8/50 | 3,388 |  14.4% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
