# Decompilation coverage — Bubble Bobble II (maincpu)

**36.5% decompiled · 63.5% remaining**  
`███████████████░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 543 / 2205 | 61,312 / 167,750 | **36.5%** |
| …of which verified bit-exact vs MAME | 431 | 52,776 | 31.5% |
| **Remaining** | 1662 | 106,438 | **63.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 97/306 | 15,222 |  47.6% | `██████████░░░░░░░░░░` |
| `0x010000` | 118/177 | 17,678 |  74.7% | `███████████████░░░░░` |
| `0x040000` | 55/124 | 10,826 |  65.0% | `█████████████░░░░░░░` |
| `0x050000` | 0/1 | 10 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/3 | 32 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/25 | 2,122 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 25/327 | 22,440 |   7.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 45/192 | 18,490 |  25.6% | `█████░░░░░░░░░░░░░░░` |
| `0x0C0000` | 164/374 | 38,266 |  62.6% | `█████████████░░░░░░░` |
| `0x0D0000` | 2/383 | 26,868 |   0.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0E0000` | 22/243 | 12,408 |  17.9% | `████░░░░░░░░░░░░░░░░` |
| `0x0F0000` | 15/50 | 3,388 |  32.9% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2205 Ghidra functions in maincpu (167,750 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
