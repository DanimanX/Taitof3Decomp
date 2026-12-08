# Decompilation coverage — Rayforce (maincpu)

**22.6% decompiled · 77.4% remaining**  
`█████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 788 / 2429 | 87,628 / 387,104 | **22.6%** |
| …of which verified bit-exact vs MAME | 712 | 80,780 | 20.9% |
| **Remaining** | 1641 | 299,476 | **77.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 121/357 | 30,212 |  33.4% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 40/105 | 21,958 |  14.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 190/275 | 28,342 |  73.4% | `███████████████░░░░░` |
| `0x030000` | 154/351 | 37,336 |  50.9% | `██████████░░░░░░░░░░` |
| `0x040000` | 153/388 | 41,172 |  49.2% | `██████████░░░░░░░░░░` |
| `0x050000` | 44/146 | 39,004 |  16.0% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/152 | 37,956 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 2/92 | 33,476 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 33/211 | 43,256 |   8.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 32/185 | 28,622 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 17/56 | 4,786 |  18.8% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
