# Decompilation coverage — Rayforce (maincpu)

**71.5% decompiled · 28.5% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1765 / 2429 | 276,664 / 387,104 | **71.5%** |
| …of which verified bit-exact vs MAME | 1546 | 252,998 | 65.4% |
| **Remaining** | 664 | 110,440 | **28.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 199/357 | 30,212 |  46.9% | `█████████░░░░░░░░░░░` |
| `0x010000` | 70/105 | 21,958 |  21.7% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 237/275 | 28,342 |  87.2% | `█████████████████░░░` |
| `0x030000` | 236/351 | 37,336 |  74.2% | `███████████████░░░░░` |
| `0x040000` | 268/388 | 41,172 |  80.0% | `████████████████░░░░` |
| `0x050000` | 108/146 | 39,004 |  77.6% | `████████████████░░░░` |
| `0x060000` | 118/152 | 37,956 |  89.1% | `██████████████████░░` |
| `0x070000` | 78/92 | 33,476 |  58.8% | `████████████░░░░░░░░` |
| `0x080000` | 87/111 | 40,984 |  72.8% | `███████████████░░░░░` |
| `0x090000` | 187/211 | 43,256 |  77.9% | `████████████████░░░░` |
| `0x0A0000` | 128/185 | 28,622 |  71.3% | `██████████████░░░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
