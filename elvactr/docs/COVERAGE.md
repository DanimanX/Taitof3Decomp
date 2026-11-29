# Decompilation coverage — Elevator Action Returns (maincpu)

**86.5% decompiled · 13.5% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1359 / 1600 | 149,618 / 172,914 | **86.5%** |
| …of which verified bit-exact vs MAME | 1354 | 149,412 | 86.4% |
| **Remaining** | 241 | 23,296 | **13.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 248/301 | 21,582 |  91.3% | `██████████████████░░` |
| `0x010000` | 17/22 | 1,458 |  55.4% | `███████████░░░░░░░░░` |
| `0x0A0000` | 145/166 | 14,656 |  79.7% | `████████████████░░░░` |
| `0x0B0000` | 143/170 | 13,750 |  86.1% | `█████████████████░░░` |
| `0x0C0000` | 232/291 | 36,014 |  84.5% | `█████████████████░░░` |
| `0x0D0000` | 16/16 | 2,290 | 100.0% | `████████████████████` |
| `0x0E0000` | 3/3 | 138 | 100.0% | `████████████████████` |
| `0x120000` | 13/14 | 8,940 |  98.8% | `████████████████████` |
| `0x130000` | 134/147 | 23,800 |  95.8% | `███████████████████░` |
| `0x140000` | 104/126 | 14,634 |  81.5% | `████████████████░░░░` |
| `0x150000` | 208/233 | 18,432 |  85.1% | `█████████████████░░░` |
| `0x160000` | 63/71 | 4,800 |  94.9% | `███████████████████░` |
| `0x170000` | 33/40 | 12,420 |  71.7% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
