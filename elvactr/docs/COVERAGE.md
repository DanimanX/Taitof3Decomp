# Decompilation coverage — Elevator Action Returns (maincpu)

**11.8% decompiled · 88.2% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 63 / 1600 | 20,476 / 172,914 | **11.8%** |
| …of which verified bit-exact vs MAME | 57 | 20,058 | 11.6% |
| **Remaining** | 1537 | 152,438 | **88.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 17/301 | 21,582 |   5.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 4/166 | 14,656 |   9.8% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 10/170 | 13,750 |  24.1% | `█████░░░░░░░░░░░░░░░` |
| `0x0C0000` | 15/291 | 36,014 |  23.1% | `█████░░░░░░░░░░░░░░░` |
| `0x0D0000` | 2/16 | 2,290 |  34.2% | `███████░░░░░░░░░░░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 1/14 | 8,940 |   4.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 10/147 | 23,800 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x140000` | 1/126 | 14,634 |   1.9% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 3/233 | 18,432 |   5.0% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x160000` | 0/71 | 4,800 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x170000` | 0/40 | 12,420 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
