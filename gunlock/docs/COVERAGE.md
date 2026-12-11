# Decompilation coverage — Rayforce (maincpu)

**87.1% decompiled · 12.9% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2103 / 2429 | 337,298 / 387,104 | **87.1%** |
| …of which verified bit-exact vs MAME | 1868 | 312,734 | 80.8% |
| **Remaining** | 326 | 49,806 | **12.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 276/357 | 30,212 |  73.7% | `███████████████░░░░░` |
| `0x010000` | 81/105 | 21,958 |  24.7% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 258/275 | 28,342 |  90.6% | `██████████████████░░` |
| `0x030000` | 327/351 | 37,336 |  86.7% | `█████████████████░░░` |
| `0x040000` | 327/388 | 41,172 |  89.7% | `██████████████████░░` |
| `0x050000` | 123/146 | 39,004 |  92.3% | `██████████████████░░` |
| `0x060000` | 127/152 | 37,956 |  97.4% | `███████████████████░` |
| `0x070000` | 88/92 | 33,476 |  96.9% | `███████████████████░` |
| `0x080000` | 93/111 | 40,984 |  92.9% | `███████████████████░` |
| `0x090000` | 197/211 | 43,256 |  93.9% | `███████████████████░` |
| `0x0A0000` | 157/185 | 28,622 |  90.6% | `██████████████████░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
