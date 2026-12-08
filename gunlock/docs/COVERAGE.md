# Decompilation coverage — Rayforce (maincpu)

**8.7% decompiled · 91.3% remaining**  
`███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 339 / 2429 | 33,694 / 387,104 | **8.7%** |
| …of which verified bit-exact vs MAME | 296 | 30,806 | 8.0% |
| **Remaining** | 2090 | 353,410 | **91.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 103/357 | 30,212 |  27.2% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 27/105 | 21,958 |  11.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 110/275 | 28,342 |  49.0% | `██████████░░░░░░░░░░` |
| `0x030000` | 56/351 | 37,336 |  17.6% | `████░░░░░░░░░░░░░░░░` |
| `0x040000` | 7/388 | 41,172 |   0.9% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/146 | 39,004 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/152 | 37,956 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/92 | 33,476 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 4/211 | 43,256 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 17/185 | 28,622 |   3.7% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 13/56 | 4,786 |  14.8% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
