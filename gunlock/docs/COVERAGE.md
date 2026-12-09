# Decompilation coverage — Rayforce (maincpu)

**30.2% decompiled · 69.8% remaining**  
`████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 927 / 2429 | 116,912 / 387,104 | **30.2%** |
| …of which verified bit-exact vs MAME | 841 | 109,266 | 28.2% |
| **Remaining** | 1502 | 270,192 | **69.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 121/357 | 30,212 |  33.4% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 40/105 | 21,958 |  14.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 193/275 | 28,342 |  73.6% | `███████████████░░░░░` |
| `0x030000` | 157/351 | 37,336 |  51.4% | `██████████░░░░░░░░░░` |
| `0x040000` | 168/388 | 41,172 |  55.9% | `███████████░░░░░░░░░` |
| `0x050000` | 74/146 | 39,004 |  37.6% | `████████░░░░░░░░░░░░` |
| `0x060000` | 54/152 | 37,956 |  28.6% | `██████░░░░░░░░░░░░░░` |
| `0x070000` | 27/92 | 33,476 |  19.9% | `████░░░░░░░░░░░░░░░░` |
| `0x080000` | 2/111 | 40,984 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 42/211 | 43,256 |   9.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 32/185 | 28,622 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 17/56 | 4,786 |  18.8% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
