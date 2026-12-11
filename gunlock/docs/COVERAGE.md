# Decompilation coverage — Rayforce (maincpu)

**49.9% decompiled · 50.1% remaining**  
`████████████████████░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1313 / 2429 | 193,336 / 387,104 | **49.9%** |
| …of which verified bit-exact vs MAME | 1151 | 179,266 | 46.3% |
| **Remaining** | 1116 | 193,768 | **50.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 182/357 | 30,212 |  45.0% | `█████████░░░░░░░░░░░` |
| `0x010000` | 63/105 | 21,958 |  20.2% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 224/275 | 28,342 |  83.8% | `█████████████████░░░` |
| `0x030000` | 203/351 | 37,336 |  65.3% | `█████████████░░░░░░░` |
| `0x040000` | 188/388 | 41,172 |  61.0% | `████████████░░░░░░░░` |
| `0x050000` | 82/146 | 39,004 |  48.8% | `██████████░░░░░░░░░░` |
| `0x060000` | 61/152 | 37,956 |  37.9% | `████████░░░░░░░░░░░░` |
| `0x070000` | 55/92 | 33,476 |  37.1% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 70/111 | 40,984 |  66.5% | `█████████████░░░░░░░` |
| `0x090000` | 127/211 | 43,256 |  54.0% | `███████████░░░░░░░░░` |
| `0x0A0000` | 38/185 | 28,622 |  15.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 20/56 | 4,786 |  24.7% | `█████░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
