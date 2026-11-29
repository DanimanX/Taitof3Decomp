# Decompilation coverage — Elevator Action Returns (maincpu)

**40.7% decompiled · 59.3% remaining**  
`████████████████░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 443 / 1600 | 70,316 / 172,914 | **40.7%** |
| …of which verified bit-exact vs MAME | 382 | 66,374 | 38.4% |
| **Remaining** | 1157 | 102,598 | **59.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 75/301 | 21,582 |  46.8% | `█████████░░░░░░░░░░░` |
| `0x010000` | 0/22 | 1,458 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 34/166 | 14,656 |  29.3% | `██████░░░░░░░░░░░░░░` |
| `0x0B0000` | 43/170 | 13,750 |  49.2% | `██████████░░░░░░░░░░` |
| `0x0C0000` | 96/291 | 36,014 |  58.4% | `████████████░░░░░░░░` |
| `0x0D0000` | 9/16 | 2,290 |  83.7% | `█████████████████░░░` |
| `0x0E0000` | 0/3 | 138 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x120000` | 4/14 | 8,940 |   7.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 42/147 | 23,800 |  33.1% | `███████░░░░░░░░░░░░░` |
| `0x140000` | 44/126 | 14,634 |  44.7% | `█████████░░░░░░░░░░░` |
| `0x150000` | 65/233 | 18,432 |  36.6% | `███████░░░░░░░░░░░░░` |
| `0x160000` | 19/71 | 4,800 |  49.1% | `██████████░░░░░░░░░░` |
| `0x170000` | 12/40 | 12,420 |  16.1% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1600 Ghidra functions in maincpu (172,914 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `elvactr/src/`. Regenerate with `make coverage-elvactr`.
