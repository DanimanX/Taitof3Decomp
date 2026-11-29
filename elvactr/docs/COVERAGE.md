# Decompilation coverage — Elevator Action Returns (maincpu)

**80.6% decompiled · 19.4% remaining**  
`████████████████████████████████░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1147 / 1600 | 139,300 / 172,914 | **80.6%** |
| …of which verified bit-exact vs MAME | 1142 | 139,094 | 80.4% |
| **Remaining** | 453 | 33,614 | **19.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 203/301 | 21,582 |  85.0% | `█████████████████░░░` |
| `0x010000` | 16/22 | 1,458 |  55.3% | `███████████░░░░░░░░░` |
| `0x0A0000` | 116/166 | 14,656 |  71.5% | `██████████████░░░░░░` |
| `0x0B0000` | 116/170 | 13,750 |  78.1% | `████████████████░░░░` |
| `0x0C0000` | 181/291 | 36,014 |  77.9% | `████████████████░░░░` |
| `0x0D0000` | 15/16 | 2,290 |  98.7% | `████████████████████` |
| `0x0E0000` | 3/3 | 138 | 100.0% | `████████████████████` |
| `0x120000` | 13/14 | 8,940 |  98.8% | `████████████████████` |
| `0x130000` | 112/147 | 23,800 |  88.4% | `██████████████████░░` |
| `0x140000` | 93/126 | 14,634 |  78.1% | `████████████████░░░░` |
| `0x150000` | 187/233 | 18,432 |  74.8% | `███████████████░░░░░` |
| `0x160000` | 59/71 | 4,800 |  93.3% | `███████████████████░` |
| `0x170000` | 33/40 | 12,420 |  71.7% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
