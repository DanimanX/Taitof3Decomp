# Decompilation coverage — Rayforce (maincpu)

**72.4% decompiled · 27.6% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1802 / 2429 | 280,170 / 387,104 | **72.4%** |
| …of which verified bit-exact vs MAME | 1579 | 255,940 | 66.1% |
| **Remaining** | 627 | 106,934 | **27.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 200/357 | 30,212 |  47.2% | `█████████░░░░░░░░░░░` |
| `0x010000` | 71/105 | 21,958 |  22.0% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 239/275 | 28,342 |  87.8% | `██████████████████░░` |
| `0x030000` | 242/351 | 37,336 |  75.6% | `███████████████░░░░░` |
| `0x040000` | 281/388 | 41,172 |  82.6% | `█████████████████░░░` |
| `0x050000` | 111/146 | 39,004 |  79.0% | `████████████████░░░░` |
| `0x060000` | 120/152 | 37,956 |  89.5% | `██████████████████░░` |
| `0x070000` | 78/92 | 33,476 |  58.8% | `████████████░░░░░░░░` |
| `0x080000` | 88/111 | 40,984 |  73.0% | `███████████████░░░░░` |
| `0x090000` | 189/211 | 43,256 |  78.3% | `████████████████░░░░` |
| `0x0A0000` | 134/185 | 28,622 |  73.6% | `███████████████░░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
