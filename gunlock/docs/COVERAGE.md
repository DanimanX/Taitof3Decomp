# Decompilation coverage — Rayforce (maincpu)

**70.0% decompiled · 30.0% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1654 / 2429 | 270,826 / 387,104 | **70.0%** |
| …of which verified bit-exact vs MAME | 1442 | 247,818 | 64.0% |
| **Remaining** | 775 | 116,278 | **30.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 188/357 | 30,212 |  45.7% | `█████████░░░░░░░░░░░` |
| `0x010000` | 65/105 | 21,958 |  20.4% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 231/275 | 28,342 |  86.0% | `█████████████████░░░` |
| `0x030000` | 232/351 | 37,336 |  73.8% | `███████████████░░░░░` |
| `0x040000` | 243/388 | 41,172 |  77.4% | `███████████████░░░░░` |
| `0x050000` | 105/146 | 39,004 |  77.2% | `███████████████░░░░░` |
| `0x060000` | 115/152 | 37,956 |  88.7% | `██████████████████░░` |
| `0x070000` | 78/92 | 33,476 |  58.8% | `████████████░░░░░░░░` |
| `0x080000` | 79/111 | 40,984 |  71.7% | `██████████████░░░░░░` |
| `0x090000` | 175/211 | 43,256 |  76.9% | `███████████████░░░░░` |
| `0x0A0000` | 112/185 | 28,622 |  67.4% | `█████████████░░░░░░░` |
| `0x0B0000` | 31/56 | 4,786 |  68.5% | `██████████████░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
