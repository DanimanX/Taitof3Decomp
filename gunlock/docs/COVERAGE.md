# Decompilation coverage — Rayforce (maincpu)

**2.1% decompiled · 97.9% remaining**  
`█░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 89 / 2244 | 8,012 / 377,858 | **2.1%** |
| …of which verified bit-exact vs MAME | 66 | 6,226 | 1.6% |
| **Remaining** | 2155 | 369,846 | **97.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 75/353 | 30,072 |  23.6% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 0/100 | 21,586 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 3/273 | 28,228 |   0.9% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x030000` | 0/341 | 37,310 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 0/230 | 32,652 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/146 | 39,004 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/152 | 37,956 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/92 | 33,476 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/205 | 43,182 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 0/185 | 28,622 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 11/56 | 4,786 |  13.3% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2244 Ghidra functions in maincpu (377,858 of 384,880 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
