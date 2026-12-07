# Decompilation coverage — Rayforce (maincpu)

**7.6% decompiled · 92.4% remaining**  
`███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 293 / 2429 | 29,448 / 387,104 | **7.6%** |
| …of which verified bit-exact vs MAME | 250 | 26,560 | 6.9% |
| **Remaining** | 2136 | 357,656 | **92.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 101/357 | 30,212 |  26.8% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 27/105 | 21,958 |  11.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 107/275 | 28,342 |  48.3% | `██████████░░░░░░░░░░` |
| `0x030000` | 37/351 | 37,336 |  10.6% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 4/388 | 41,172 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 2/146 | 39,004 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/152 | 37,956 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/92 | 33,476 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 1/211 | 43,256 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 1/185 | 28,622 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 13/56 | 4,786 |  14.8% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
