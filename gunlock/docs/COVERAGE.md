# Decompilation coverage — Rayforce (maincpu)

**86.8% decompiled · 13.2% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2024 / 2429 | 336,050 / 387,104 | **86.8%** |
| …of which verified bit-exact vs MAME | 1789 | 311,486 | 80.5% |
| **Remaining** | 405 | 51,054 | **13.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 276/357 | 30,212 |  73.7% | `███████████████░░░░░` |
| `0x010000` | 81/105 | 21,958 |  24.7% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 258/275 | 28,342 |  90.6% | `██████████████████░░` |
| `0x030000` | 279/351 | 37,336 |  84.6% | `█████████████████░░░` |
| `0x040000` | 296/388 | 41,172 |  88.6% | `██████████████████░░` |
| `0x050000` | 123/146 | 39,004 |  92.3% | `██████████████████░░` |
| `0x060000` | 127/152 | 37,956 |  97.4% | `███████████████████░` |
| `0x070000` | 88/92 | 33,476 |  96.9% | `███████████████████░` |
| `0x080000` | 93/111 | 40,984 |  92.9% | `███████████████████░` |
| `0x090000` | 197/211 | 43,256 |  93.9% | `███████████████████░` |
| `0x0A0000` | 157/185 | 28,622 |  90.6% | `██████████████████░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
