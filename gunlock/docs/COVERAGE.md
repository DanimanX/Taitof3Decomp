# Decompilation coverage — Rayforce (maincpu)

**87.6% decompiled · 12.4% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2203 / 2429 | 339,078 / 387,104 | **87.6%** |
| …of which verified bit-exact vs MAME | 1966 | 314,284 | 81.2% |
| **Remaining** | 226 | 48,026 | **12.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 281/357 | 30,212 |  74.7% | `███████████████░░░░░` |
| `0x010000` | 81/105 | 21,958 |  24.7% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 258/275 | 28,342 |  90.6% | `██████████████████░░` |
| `0x030000` | 330/351 | 37,336 |  87.0% | `█████████████████░░░` |
| `0x040000` | 363/388 | 41,172 |  91.1% | `██████████████████░░` |
| `0x050000` | 135/146 | 39,004 |  92.6% | `███████████████████░` |
| `0x060000` | 141/152 | 37,956 |  97.8% | `████████████████████` |
| `0x070000` | 89/92 | 33,476 |  97.0% | `███████████████████░` |
| `0x080000` | 102/111 | 40,984 |  93.2% | `███████████████████░` |
| `0x090000` | 204/211 | 43,256 |  94.2% | `███████████████████░` |
| `0x0A0000` | 168/185 | 28,622 |  91.2% | `██████████████████░░` |
| `0x0B0000` | 51/56 | 4,786 |  97.0% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
