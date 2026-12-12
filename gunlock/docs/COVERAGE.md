# Decompilation coverage — Rayforce (maincpu)

**89.6% decompiled · 10.4% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2262 / 2429 | 347,018 / 387,104 | **89.6%** |
| …of which verified bit-exact vs MAME | 2025 | 322,224 | 83.2% |
| **Remaining** | 167 | 40,086 | **10.4%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 289/357 | 30,212 |  76.2% | `███████████████░░░░░` |
| `0x010000` | 84/105 | 21,958 |  27.0% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 261/275 | 28,342 |  92.1% | `██████████████████░░` |
| `0x030000` | 338/351 | 37,336 |  88.8% | `██████████████████░░` |
| `0x040000` | 384/388 | 41,172 |  96.5% | `███████████████████░` |
| `0x050000` | 144/146 | 39,004 |  99.7% | `████████████████████` |
| `0x060000` | 141/152 | 37,956 |  97.8% | `████████████████████` |
| `0x070000` | 90/92 | 33,476 |  98.1% | `████████████████████` |
| `0x080000` | 104/111 | 40,984 |  94.1% | `███████████████████░` |
| `0x090000` | 205/211 | 43,256 |  94.3% | `███████████████████░` |
| `0x0A0000` | 171/185 | 28,622 |  91.8% | `██████████████████░░` |
| `0x0B0000` | 51/56 | 4,786 |  97.0% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
