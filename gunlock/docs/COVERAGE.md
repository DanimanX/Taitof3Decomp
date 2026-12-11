# Decompilation coverage — Rayforce (maincpu)

**70.7% decompiled · 29.3% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1703 / 2429 | 273,598 / 387,104 | **70.7%** |
| …of which verified bit-exact vs MAME | 1490 | 250,570 | 64.7% |
| **Remaining** | 726 | 113,506 | **29.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 191/357 | 30,212 |  46.0% | `█████████░░░░░░░░░░░` |
| `0x010000` | 66/105 | 21,958 |  20.6% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 234/275 | 28,342 |  86.5% | `█████████████████░░░` |
| `0x030000` | 232/351 | 37,336 |  73.8% | `███████████████░░░░░` |
| `0x040000` | 245/388 | 41,172 |  77.7% | `████████████████░░░░` |
| `0x050000` | 106/146 | 39,004 |  77.3% | `███████████████░░░░░` |
| `0x060000` | 118/152 | 37,956 |  89.1% | `██████████████████░░` |
| `0x070000` | 78/92 | 33,476 |  58.8% | `████████████░░░░░░░░` |
| `0x080000` | 85/111 | 40,984 |  72.5% | `██████████████░░░░░░` |
| `0x090000` | 181/211 | 43,256 |  77.5% | `███████████████░░░░░` |
| `0x0A0000` | 120/185 | 28,622 |  68.7% | `██████████████░░░░░░` |
| `0x0B0000` | 47/56 | 4,786 |  95.2% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
