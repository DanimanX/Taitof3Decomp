# Decompilation coverage — Bubble Bobble II (maincpu)

**99.8% decompiled · 0.2% remaining**  
`████████████████████████████████████████`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2170 / 2180 | 165,488 / 165,840 | **99.8%** |
| …of which verified bit-exact vs MAME | 1873 | 148,294 | 89.4% |
| **Remaining** | 10 | 352 | **0.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 300/301 | 15,064 |  99.5% | `████████████████████` |
| `0x010000` | 176/177 | 17,678 | 100.0% | `████████████████████` |
| `0x040000` | 116/116 | 10,414 | 100.0% | `████████████████████` |
| `0x090000` | 24/25 | 2,122 |  99.2% | `████████████████████` |
| `0x0A0000` | 323/324 | 21,764 | 100.0% | `████████████████████` |
| `0x0B0000` | 190/190 | 18,224 | 100.0% | `████████████████████` |
| `0x0C0000` | 373/373 | 38,192 | 100.0% | `████████████████████` |
| `0x0D0000` | 382/382 | 26,600 | 100.0% | `████████████████████` |
| `0x0E0000` | 236/242 | 12,394 |  97.9% | `████████████████████` |
| `0x0F0000` | 50/50 | 3,388 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2180 Ghidra functions in maincpu (165,840 of 169,108 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`bublbob2/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `bublbob2/src/`. Regenerate with `make coverage-bublbob2`.
