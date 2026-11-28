# Decompilation coverage — Elevator Action Returns (maincpu)

**21.6% decompiled · 78.4% remaining**  
`█████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 208 / 1600 | 37,264 / 172,914 | **21.6%** |
| …of which verified bit-exact vs MAME | 200 | 36,738 | 21.2% |
| **Remaining** | 1392 | 135,650 | **78.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 30/301 | 21,582 |  12.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 16/166 | 14,656 |  16.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 27/170 | 13,750 |  38.7% | `████████░░░░░░░░░░░░` |
| `0x0C0000` | 46/291 | 36,014 |  36.9% | `███████░░░░░░░░░░░░░` |
| `0x0D0000` | 3/16 | 2,290 |  43.6% | `█████████░░░░░░░░░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 2/14 | 8,940 |   5.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 32/147 | 23,800 |  25.8% | `█████░░░░░░░░░░░░░░░` |
| `0x140000` | 5/126 | 14,634 |   4.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 46/233 | 18,432 |  27.6% | `██████░░░░░░░░░░░░░░` |
| `0x160000` | 1/71 | 4,800 |   2.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x170000` | 0/40 | 12,420 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
