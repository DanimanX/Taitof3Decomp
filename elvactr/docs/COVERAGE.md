# Decompilation coverage — Elevator Action Returns (maincpu)

**29.7% decompiled · 70.3% remaining**  
`████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 253 / 1600 | 51,364 / 172,914 | **29.7%** |
| …of which verified bit-exact vs MAME | 239 | 50,382 | 29.1% |
| **Remaining** | 1347 | 121,550 | **70.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 46/301 | 21,582 |  35.3% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 19/166 | 14,656 |  21.8% | `████░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 29/170 | 13,750 |  40.5% | `████████░░░░░░░░░░░░` |
| `0x0C0000` | 54/291 | 36,014 |  45.3% | `█████████░░░░░░░░░░░` |
| `0x0D0000` | 5/16 | 2,290 |  66.4% | `█████████████░░░░░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 2/14 | 8,940 |   5.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 34/147 | 23,800 |  28.2% | `██████░░░░░░░░░░░░░░` |
| `0x140000` | 10/126 | 14,634 |  20.2% | `████░░░░░░░░░░░░░░░░` |
| `0x150000` | 47/233 | 18,432 |  28.2% | `██████░░░░░░░░░░░░░░` |
| `0x160000` | 3/71 | 4,800 |  18.0% | `████░░░░░░░░░░░░░░░░` |
| `0x170000` | 4/40 | 12,420 |   7.2% | `█░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
