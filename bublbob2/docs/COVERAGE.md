# Decompilation coverage — Bubble Bobble II (maincpu)

**95.1% of the code translated · 4.9% remaining**  
`██████████████████████████████████████░░`  
Every routine has a C entry point that passes its MAME test (100.0%), but many still return -1 on the paths no MAME capture has reached yet; those instructions count as missing.

| | functions | bytes | % |
|---|---:|---:|---:|
| **Instructions translated to C (every path)** | | 157,616 / 165,782 | **95.1%** |
| Routines with a C entry point | 2180 / 2180 | 165,840 / 165,840 (whole span) | 100.0% |
| …of which pass a bit-exact test vs MAME | 2180 | 165,840 (whole span) | 100.0% |
| **Instructions still missing** | | 8,166 | **4.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 301/301 | 15,064 | 100.0% | `████████████████████` |
| `0x010000` | 177/177 | 17,678 | 100.0% | `████████████████████` |
| `0x040000` | 116/116 | 10,414 | 100.0% | `████████████████████` |
| `0x090000` | 25/25 | 2,122 | 100.0% | `████████████████████` |
| `0x0A0000` | 324/324 | 21,764 | 100.0% | `████████████████████` |
| `0x0B0000` | 190/190 | 18,224 | 100.0% | `████████████████████` |
| `0x0C0000` | 373/373 | 38,192 | 100.0% | `████████████████████` |
| `0x0D0000` | 382/382 | 26,600 | 100.0% | `████████████████████` |
| `0x0E0000` | 242/242 | 12,394 | 100.0% | `████████████████████` |
| `0x0F0000` | 50/50 | 3,388 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2180 Ghidra functions in maincpu (165,840 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as having a C entry point when its entry is annotated `ROM 0x…` in `bublbob2/src/`; an instruction counts as translated when its address is translated in `bublbob2/src/` (not just listed as 'no capture reaches it yet, not counted'). Regenerate with `make coverage-bublbob2`.
