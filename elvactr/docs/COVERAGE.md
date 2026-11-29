# Decompilation coverage — Elevator Action Returns (maincpu)

**73.6% decompiled · 26.4% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 862 / 1600 | 127,346 / 172,914 | **73.6%** |
| …of which verified bit-exact vs MAME | 856 | 127,084 | 73.5% |
| **Remaining** | 738 | 45,568 | **26.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 139/301 | 21,582 |  72.6% | `███████████████░░░░░` |
| `0x010000` | 2/22 | 1,458 |  17.8% | `████░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 83/166 | 14,656 |  62.8% | `█████████████░░░░░░░` |
| `0x0B0000` | 88/170 | 13,750 |  71.6% | `██████████████░░░░░░` |
| `0x0C0000` | 149/291 | 36,014 |  71.9% | `██████████████░░░░░░` |
| `0x0D0000` | 12/16 | 2,290 |  95.8% | `███████████████████░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 12/14 | 8,940 |  98.5% | `████████████████████` |
| `0x130000` | 97/147 | 23,800 |  85.2% | `█████████████████░░░` |
| `0x140000` | 80/126 | 14,634 |  71.9% | `██████████████░░░░░░` |
| `0x150000` | 140/233 | 18,432 |  64.3% | `█████████████░░░░░░░` |
| `0x160000` | 31/71 | 4,800 |  85.1% | `█████████████████░░░` |
| `0x170000` | 29/40 | 12,420 |  70.5% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
