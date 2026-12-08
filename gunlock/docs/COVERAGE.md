# Decompilation coverage — Rayforce (maincpu)

**27.8% decompiled · 72.2% remaining**  
`███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 876 / 2429 | 107,730 / 387,104 | **27.8%** |
| …of which verified bit-exact vs MAME | 792 | 100,126 | 25.9% |
| **Remaining** | 1553 | 279,374 | **72.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 121/357 | 30,212 |  33.4% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 40/105 | 21,958 |  14.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 192/275 | 28,342 |  73.5% | `███████████████░░░░░` |
| `0x030000` | 156/351 | 37,336 |  51.4% | `██████████░░░░░░░░░░` |
| `0x040000` | 166/388 | 41,172 |  55.5% | `███████████░░░░░░░░░` |
| `0x050000` | 74/146 | 39,004 |  37.6% | `████████░░░░░░░░░░░░` |
| `0x060000` | 40/152 | 37,956 |  23.2% | `█████░░░░░░░░░░░░░░░` |
| `0x070000` | 3/92 | 33,476 |   0.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 1/111 | 40,984 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 34/211 | 43,256 |   8.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 32/185 | 28,622 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 17/56 | 4,786 |  18.8% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
