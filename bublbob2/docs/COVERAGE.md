# Decompilation coverage — Bubble Bobble II (maincpu)

**96.4% decompiled · 3.6% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2131 / 2205 | 161,692 / 167,750 | **96.4%** |
| …of which verified bit-exact vs MAME | 1827 | 143,074 | 85.3% |
| **Remaining** | 74 | 6,058 | **3.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 290/306 | 15,222 |  93.1% | `███████████████████░` |
| `0x010000` | 171/177 | 17,678 |  97.5% | `███████████████████░` |
| `0x040000` | 113/124 | 10,826 |  92.5% | `██████████████████░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 22/25 | 2,122 |  90.2% | `██████████████████░░` |
| `0x0A0000` | 317/327 | 22,440 |  93.9% | `███████████████████░` |
| `0x0B0000` | 186/192 | 18,490 |  98.5% | `████████████████████` |
| `0x0C0000` | 370/374 | 38,266 |  98.1% | `████████████████████` |
| `0x0D0000` | 378/383 | 26,868 |  97.3% | `███████████████████░` |
| `0x0E0000` | 234/243 | 12,408 |  96.6% | `███████████████████░` |
| `0x0F0000` | 50/50 | 3,388 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
