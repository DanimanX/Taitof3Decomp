# Decompilation coverage — Elevator Action Returns (maincpu)

**86.0% decompiled · 14.0% remaining**  
`██████████████████████████████████░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1331 / 1600 | 148,628 / 172,914 | **86.0%** |
| …of which verified bit-exact vs MAME | 1326 | 148,422 | 85.8% |
| **Remaining** | 269 | 24,286 | **14.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 238/301 | 21,582 |  90.8% | `██████████████████░░` |
| `0x010000` | 17/22 | 1,458 |  55.4% | `███████████░░░░░░░░░` |
| `0x0A0000` | 144/166 | 14,656 |  78.7% | `████████████████░░░░` |
| `0x0B0000` | 139/170 | 13,750 |  84.7% | `█████████████████░░░` |
| `0x0C0000` | 225/291 | 36,014 |  84.2% | `█████████████████░░░` |
| `0x0D0000` | 16/16 | 2,290 | 100.0% | `████████████████████` |
| `0x0E0000` | 3/3 | 138 | 100.0% | `████████████████████` |
| `0x120000` | 13/14 | 8,940 |  98.8% | `████████████████████` |
| `0x130000` | 131/147 | 23,800 |  94.9% | `███████████████████░` |
| `0x140000` | 103/126 | 14,634 |  81.0% | `████████████████░░░░` |
| `0x150000` | 206/233 | 18,432 |  84.5% | `█████████████████░░░` |
| `0x160000` | 63/71 | 4,800 |  94.9% | `███████████████████░` |
| `0x170000` | 33/40 | 12,420 |  71.7% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
