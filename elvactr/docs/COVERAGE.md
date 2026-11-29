# Decompilation coverage — Elevator Action Returns (maincpu)

**61.6% decompiled · 38.4% remaining**  
`█████████████████████████░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 638 / 1600 | 106,556 / 172,914 | **61.6%** |
| …of which verified bit-exact vs MAME | 625 | 105,816 | 61.2% |
| **Remaining** | 962 | 66,358 | **38.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 105/301 | 21,582 |  56.4% | `███████████░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 56/166 | 14,656 |  47.0% | `█████████░░░░░░░░░░░` |
| `0x0B0000` | 67/170 | 13,750 |  60.5% | `████████████░░░░░░░░` |
| `0x0C0000` | 119/291 | 36,014 |  66.2% | `█████████████░░░░░░░` |
| `0x0D0000` | 11/16 | 2,290 |  93.8% | `███████████████████░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 9/14 | 8,940 |  97.0% | `███████████████████░` |
| `0x130000` | 76/147 | 23,800 |  77.7% | `████████████████░░░░` |
| `0x140000` | 56/126 | 14,634 |  60.4% | `████████████░░░░░░░░` |
| `0x150000` | 97/233 | 18,432 |  48.6% | `██████████░░░░░░░░░░` |
| `0x160000` | 25/71 | 4,800 |  80.6% | `████████████████░░░░` |
| `0x170000` | 17/40 | 12,420 |  35.2% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
