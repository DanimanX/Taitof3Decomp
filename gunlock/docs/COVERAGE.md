# Decompilation coverage — Rayforce (maincpu)

**76.2% decompiled · 23.8% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1893 / 2429 | 294,968 / 387,104 | **76.2%** |
| …of which verified bit-exact vs MAME | 1666 | 270,608 | 69.9% |
| **Remaining** | 536 | 92,136 | **23.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 218/357 | 30,212 |  58.0% | `████████████░░░░░░░░` |
| `0x010000` | 74/105 | 21,958 |  24.2% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 242/275 | 28,342 |  89.9% | `██████████████████░░` |
| `0x030000` | 251/351 | 37,336 |  78.8% | `████████████████░░░░` |
| `0x040000` | 294/388 | 41,172 |  86.5% | `█████████████████░░░` |
| `0x050000` | 118/146 | 39,004 |  82.3% | `████████████████░░░░` |
| `0x060000` | 124/152 | 37,956 |  91.5% | `██████████████████░░` |
| `0x070000` | 82/92 | 33,476 |  61.3% | `████████████░░░░░░░░` |
| `0x080000` | 92/111 | 40,984 |  75.1% | `███████████████░░░░░` |
| `0x090000` | 194/211 | 43,256 |  80.2% | `████████████████░░░░` |
| `0x0A0000` | 155/185 | 28,622 |  84.6% | `█████████████████░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
