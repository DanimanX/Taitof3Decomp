# Decompilation coverage — Rayforce (maincpu)

**88.1% decompiled · 11.9% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2227 / 2429 | 340,944 / 387,104 | **88.1%** |
| …of which verified bit-exact vs MAME | 1990 | 316,150 | 81.7% |
| **Remaining** | 202 | 46,160 | **11.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 287/357 | 30,212 |  75.9% | `███████████████░░░░░` |
| `0x010000` | 81/105 | 21,958 |  24.7% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 260/275 | 28,342 |  91.9% | `██████████████████░░` |
| `0x030000` | 331/351 | 37,336 |  87.1% | `█████████████████░░░` |
| `0x040000` | 375/388 | 41,172 |  93.4% | `███████████████████░` |
| `0x050000` | 135/146 | 39,004 |  92.6% | `███████████████████░` |
| `0x060000` | 141/152 | 37,956 |  97.8% | `████████████████████` |
| `0x070000` | 89/92 | 33,476 |  97.0% | `███████████████████░` |
| `0x080000` | 103/111 | 40,984 |  93.4% | `███████████████████░` |
| `0x090000` | 205/211 | 43,256 |  94.3% | `███████████████████░` |
| `0x0A0000` | 169/185 | 28,622 |  91.3% | `██████████████████░░` |
| `0x0B0000` | 51/56 | 4,786 |  97.0% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
