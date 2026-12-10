# Decompilation coverage — Rayforce (maincpu)

**44.3% decompiled · 55.7% remaining**  
`██████████████████░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1136 / 2429 | 171,584 / 387,104 | **44.3%** |
| …of which verified bit-exact vs MAME | 1010 | 161,940 | 41.8% |
| **Remaining** | 1293 | 215,520 | **55.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 121/357 | 30,212 |  33.4% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 40/105 | 21,958 |  14.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 198/275 | 28,342 |  74.5% | `███████████████░░░░░` |
| `0x030000` | 179/351 | 37,336 |  54.6% | `███████████░░░░░░░░░` |
| `0x040000` | 179/388 | 41,172 |  58.3% | `████████████░░░░░░░░` |
| `0x050000` | 76/146 | 39,004 |  38.1% | `████████░░░░░░░░░░░░` |
| `0x060000` | 55/152 | 37,956 |  28.9% | `██████░░░░░░░░░░░░░░` |
| `0x070000` | 53/92 | 33,476 |  36.0% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 63/111 | 40,984 |  65.2% | `█████████████░░░░░░░` |
| `0x090000` | 117/211 | 43,256 |  52.4% | `██████████░░░░░░░░░░` |
| `0x0A0000` | 37/185 | 28,622 |  15.4% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 18/56 | 4,786 |  21.2% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
