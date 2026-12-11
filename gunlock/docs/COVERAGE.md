# Decompilation coverage — Rayforce (maincpu)

**71.9% decompiled · 28.1% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1786 / 2429 | 278,208 / 387,104 | **71.9%** |
| …of which verified bit-exact vs MAME | 1564 | 254,266 | 65.7% |
| **Remaining** | 643 | 108,896 | **28.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 200/357 | 30,212 |  47.2% | `█████████░░░░░░░░░░░` |
| `0x010000` | 71/105 | 21,958 |  22.0% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 238/275 | 28,342 |  87.4% | `█████████████████░░░` |
| `0x030000` | 240/351 | 37,336 |  74.9% | `███████████████░░░░░` |
| `0x040000` | 273/388 | 41,172 |  80.5% | `████████████████░░░░` |
| `0x050000` | 108/146 | 39,004 |  77.6% | `████████████████░░░░` |
| `0x060000` | 120/152 | 37,956 |  89.5% | `██████████████████░░` |
| `0x070000` | 78/92 | 33,476 |  58.8% | `████████████░░░░░░░░` |
| `0x080000` | 88/111 | 40,984 |  73.0% | `███████████████░░░░░` |
| `0x090000` | 188/211 | 43,256 |  78.1% | `████████████████░░░░` |
| `0x0A0000` | 133/185 | 28,622 |  73.2% | `███████████████░░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
