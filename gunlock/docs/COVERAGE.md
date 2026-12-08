# Decompilation coverage — Rayforce (maincpu)

**25.9% decompiled · 74.1% remaining**  
`██████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 844 / 2429 | 100,190 / 387,104 | **25.9%** |
| …of which verified bit-exact vs MAME | 765 | 92,980 | 24.0% |
| **Remaining** | 1585 | 286,914 | **74.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 121/357 | 30,212 |  33.4% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 40/105 | 21,958 |  14.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 191/275 | 28,342 |  73.5% | `███████████████░░░░░` |
| `0x030000` | 155/351 | 37,336 |  51.3% | `██████████░░░░░░░░░░` |
| `0x040000` | 165/388 | 41,172 |  55.3% | `███████████░░░░░░░░░` |
| `0x050000` | 73/146 | 39,004 |  37.2% | `███████░░░░░░░░░░░░░` |
| `0x060000` | 13/152 | 37,956 |   4.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 2/92 | 33,476 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 1/111 | 40,984 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 34/211 | 43,256 |   8.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 32/185 | 28,622 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 17/56 | 4,786 |  18.8% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
