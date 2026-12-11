# Decompilation coverage — Rayforce (maincpu)

**73.1% decompiled · 26.9% remaining**  
`█████████████████████████████░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1831 / 2429 | 283,128 / 387,104 | **73.1%** |
| …of which verified bit-exact vs MAME | 1607 | 258,894 | 66.9% |
| **Remaining** | 598 | 103,976 | **26.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 202/357 | 30,212 |  47.9% | `██████████░░░░░░░░░░` |
| `0x010000` | 72/105 | 21,958 |  22.5% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 240/275 | 28,342 |  88.3% | `██████████████████░░` |
| `0x030000` | 247/351 | 37,336 |  77.0% | `███████████████░░░░░` |
| `0x040000` | 287/388 | 41,172 |  83.8% | `█████████████████░░░` |
| `0x050000` | 113/146 | 39,004 |  79.5% | `████████████████░░░░` |
| `0x060000` | 120/152 | 37,956 |  89.5% | `██████████████████░░` |
| `0x070000` | 79/92 | 33,476 |  59.2% | `████████████░░░░░░░░` |
| `0x080000` | 88/111 | 40,984 |  73.0% | `███████████████░░░░░` |
| `0x090000` | 191/211 | 43,256 |  78.9% | `████████████████░░░░` |
| `0x0A0000` | 143/185 | 28,622 |  76.9% | `███████████████░░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
