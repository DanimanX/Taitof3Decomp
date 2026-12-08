# Decompilation coverage — Rayforce (maincpu)

**9.2% decompiled · 90.8% remaining**  
`████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 381 / 2429 | 35,574 / 387,104 | **9.2%** |
| …of which verified bit-exact vs MAME | 338 | 32,686 | 8.4% |
| **Remaining** | 2048 | 351,530 | **90.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 106/357 | 30,212 |  27.4% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 36/105 | 21,958 |  13.4% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 114/275 | 28,342 |  49.6% | `██████████░░░░░░░░░░` |
| `0x030000` | 61/351 | 37,336 |  18.5% | `████░░░░░░░░░░░░░░░░` |
| `0x040000` | 11/388 | 41,172 |   1.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 6/146 | 39,004 |   0.5% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/152 | 37,956 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 1/92 | 33,476 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 12/211 | 43,256 |   1.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 19/185 | 28,622 |   4.5% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 13/56 | 4,786 |  14.8% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
