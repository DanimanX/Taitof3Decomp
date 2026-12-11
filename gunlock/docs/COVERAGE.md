# Decompilation coverage — Rayforce (maincpu)

**65.3% decompiled · 34.7% remaining**  
`██████████████████████████░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1552 / 2429 | 252,898 / 387,104 | **65.3%** |
| …of which verified bit-exact vs MAME | 1353 | 231,004 | 59.7% |
| **Remaining** | 877 | 134,206 | **34.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 184/357 | 30,212 |  45.0% | `█████████░░░░░░░░░░░` |
| `0x010000` | 63/105 | 21,958 |  20.2% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 224/275 | 28,342 |  83.8% | `█████████████████░░░` |
| `0x030000` | 232/351 | 37,336 |  73.8% | `███████████████░░░░░` |
| `0x040000` | 242/388 | 41,172 |  77.3% | `███████████████░░░░░` |
| `0x050000` | 105/146 | 39,004 |  77.2% | `███████████████░░░░░` |
| `0x060000` | 115/152 | 37,956 |  88.7% | `██████████████████░░` |
| `0x070000` | 77/92 | 33,476 |  58.7% | `████████████░░░░░░░░` |
| `0x080000` | 79/111 | 40,984 |  71.7% | `██████████████░░░░░░` |
| `0x090000` | 173/211 | 43,256 |  76.7% | `███████████████░░░░░` |
| `0x0A0000` | 38/185 | 28,622 |  15.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 20/56 | 4,786 |  24.7% | `█████░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
