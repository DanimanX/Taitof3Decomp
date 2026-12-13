# Decompilation coverage — Elevator Action Returns (maincpu)

**74.6% of the code translated · 25.4% remaining**  
`██████████████████████████████░░░░░░░░░░`  
Every routine has a C entry point that passes its MAME test (100.0%), but many still return -1 on the paths no MAME capture has reached yet; those instructions count as missing.

| | functions | bytes | % |
|---|---:|---:|---:|
| **Instructions translated to C (every path)** | | 128,364 / 171,962 | **74.6%** |
| Routines with a C entry point | 1597 / 1597 | 172,166 / 172,166 (whole span) | 100.0% |
| …of which pass a bit-exact test vs MAME | 1597 | 172,166 (whole span) | 100.0% |
| **Instructions still missing** | | 43,598 | **25.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 301/301 | 21,582 | 100.0% | `████████████████████` |
| `0x010000` | 22/22 | 1,458 | 100.0% | `████████████████████` |
| `0x0A0000` | 166/166 | 14,656 | 100.0% | `████████████████████` |
| `0x0B0000` | 170/170 | 13,750 | 100.0% | `████████████████████` |
| `0x0C0000` | 291/291 | 36,014 | 100.0% | `████████████████████` |
| `0x0D0000` | 16/16 | 2,290 | 100.0% | `████████████████████` |
| `0x0E0000` | 3/3 | 138 | 100.0% | `████████████████████` |
| `0x120000` | 14/14 | 8,940 | 100.0% | `████████████████████` |
| `0x130000` | 147/147 | 23,800 | 100.0% | `████████████████████` |
| `0x140000` | 123/123 | 13,886 | 100.0% | `████████████████████` |
| `0x150000` | 233/233 | 18,432 | 100.0% | `████████████████████` |
| `0x160000` | 71/71 | 4,800 | 100.0% | `████████████████████` |
| `0x170000` | 40/40 | 12,420 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 1597 Ghidra functions in maincpu (172,166 of 173,776 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`elvactr/work/functions.tsv`). A function counts as having a C entry point when its entry is annotated `ROM 0x…` in `elvactr/src/`; an instruction counts as translated when its address is translated in `elvactr/src/` (not just listed as 'no capture reaches it yet, not counted'). Regenerate with `make coverage-elvactr`.
