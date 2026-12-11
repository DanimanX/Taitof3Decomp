# Decompilation coverage — Rayforce (maincpu)

**73.8% decompiled · 26.2% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1847 / 2429 | 285,690 / 387,104 | **73.8%** |
| …of which verified bit-exact vs MAME | 1622 | 261,358 | 67.5% |
| **Remaining** | 582 | 101,414 | **26.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 204/357 | 30,212 |  48.8% | `██████████░░░░░░░░░░` |
| `0x010000` | 72/105 | 21,958 |  22.5% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 240/275 | 28,342 |  88.3% | `██████████████████░░` |
| `0x030000` | 249/351 | 37,336 |  78.1% | `████████████████░░░░` |
| `0x040000` | 291/388 | 41,172 |  85.2% | `█████████████████░░░` |
| `0x050000` | 114/146 | 39,004 |  79.8% | `████████████████░░░░` |
| `0x060000` | 121/152 | 37,956 |  90.0% | `██████████████████░░` |
| `0x070000` | 80/92 | 33,476 |  59.6% | `████████████░░░░░░░░` |
| `0x080000` | 88/111 | 40,984 |  73.0% | `███████████████░░░░░` |
| `0x090000` | 193/211 | 43,256 |  79.8% | `████████████████░░░░` |
| `0x0A0000` | 146/185 | 28,622 |  78.3% | `████████████████░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
