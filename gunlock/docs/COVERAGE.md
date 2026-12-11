# Decompilation coverage — Rayforce (maincpu)

**54.3% decompiled · 45.7% remaining**  
`██████████████████████░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1413 / 2429 | 210,326 / 387,104 | **54.3%** |
| …of which verified bit-exact vs MAME | 1241 | 192,630 | 49.8% |
| **Remaining** | 1016 | 176,778 | **45.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 182/357 | 30,212 |  45.0% | `█████████░░░░░░░░░░░` |
| `0x010000` | 63/105 | 21,958 |  20.2% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 224/275 | 28,342 |  83.8% | `█████████████████░░░` |
| `0x030000` | 229/351 | 37,336 |  73.4% | `███████████████░░░░░` |
| `0x040000` | 241/388 | 41,172 |  77.3% | `███████████████░░░░░` |
| `0x050000` | 92/146 | 39,004 |  61.2% | `████████████░░░░░░░░` |
| `0x060000` | 72/152 | 37,956 |  44.2% | `█████████░░░░░░░░░░░` |
| `0x070000` | 55/92 | 33,476 |  37.1% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 70/111 | 40,984 |  66.5% | `█████████████░░░░░░░` |
| `0x090000` | 127/211 | 43,256 |  54.0% | `███████████░░░░░░░░░` |
| `0x0A0000` | 38/185 | 28,622 |  15.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 20/56 | 4,786 |  24.7% | `█████░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
