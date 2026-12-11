# Decompilation coverage — Rayforce (maincpu)

**70.6% decompiled · 29.4% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1696 / 2429 | 273,198 / 387,104 | **70.6%** |
| …of which verified bit-exact vs MAME | 1483 | 250,170 | 64.6% |
| **Remaining** | 733 | 113,906 | **29.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 191/357 | 30,212 |  46.0% | `█████████░░░░░░░░░░░` |
| `0x010000` | 66/105 | 21,958 |  20.6% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 234/275 | 28,342 |  86.5% | `█████████████████░░░` |
| `0x030000` | 232/351 | 37,336 |  73.8% | `███████████████░░░░░` |
| `0x040000` | 244/388 | 41,172 |  77.5% | `████████████████░░░░` |
| `0x050000` | 106/146 | 39,004 |  77.3% | `███████████████░░░░░` |
| `0x060000` | 117/152 | 37,956 |  89.0% | `██████████████████░░` |
| `0x070000` | 78/92 | 33,476 |  58.8% | `████████████░░░░░░░░` |
| `0x080000` | 83/111 | 40,984 |  72.2% | `██████████████░░░░░░` |
| `0x090000` | 180/211 | 43,256 |  77.3% | `███████████████░░░░░` |
| `0x0A0000` | 119/185 | 28,622 |  68.5% | `██████████████░░░░░░` |
| `0x0B0000` | 46/56 | 4,786 |  94.0% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
