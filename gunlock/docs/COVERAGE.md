# Decompilation coverage — Rayforce (maincpu)

**87.4% decompiled · 12.6% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2179 / 2429 | 338,328 / 387,104 | **87.4%** |
| …of which verified bit-exact vs MAME | 1945 | 313,776 | 81.1% |
| **Remaining** | 250 | 48,776 | **12.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 276/357 | 30,212 |  73.7% | `███████████████░░░░░` |
| `0x010000` | 81/105 | 21,958 |  24.7% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 258/275 | 28,342 |  90.6% | `██████████████████░░` |
| `0x030000` | 327/351 | 37,336 |  86.7% | `█████████████████░░░` |
| `0x040000` | 360/388 | 41,172 |  90.9% | `██████████████████░░` |
| `0x050000` | 135/146 | 39,004 |  92.6% | `███████████████████░` |
| `0x060000` | 141/152 | 37,956 |  97.8% | `████████████████████` |
| `0x070000` | 89/92 | 33,476 |  97.0% | `███████████████████░` |
| `0x080000` | 99/111 | 40,984 |  93.1% | `███████████████████░` |
| `0x090000` | 197/211 | 43,256 |  93.9% | `███████████████████░` |
| `0x0A0000` | 166/185 | 28,622 |  91.1% | `██████████████████░░` |
| `0x0B0000` | 50/56 | 4,786 |  96.7% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
