# Decompilation coverage — Elevator Action Returns (maincpu)

**35.1% decompiled · 64.9% remaining**  
`██████████████░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 337 / 1600 | 60,686 / 172,914 | **35.1%** |
| …of which verified bit-exact vs MAME | 305 | 58,682 | 33.9% |
| **Remaining** | 1263 | 112,228 | **64.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 59/301 | 21,582 |  40.9% | `████████░░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 26/166 | 14,656 |  27.0% | `█████░░░░░░░░░░░░░░░` |
| `0x0B0000` | 38/170 | 13,750 |  47.1% | `█████████░░░░░░░░░░░` |
| `0x0C0000` | 74/291 | 36,014 |  52.7% | `███████████░░░░░░░░░` |
| `0x0D0000` | 7/16 | 2,290 |  76.6% | `███████████████░░░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 2/14 | 8,940 |   5.6% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 37/147 | 23,800 |  29.9% | `██████░░░░░░░░░░░░░░` |
| `0x140000` | 21/126 | 14,634 |  27.3% | `█████░░░░░░░░░░░░░░░` |
| `0x150000` | 57/233 | 18,432 |  33.8% | `███████░░░░░░░░░░░░░` |
| `0x160000` | 10/71 | 4,800 |  35.8% | `███████░░░░░░░░░░░░░` |
| `0x170000` | 6/40 | 12,420 |   9.1% | `██░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
