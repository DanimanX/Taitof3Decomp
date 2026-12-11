# Decompilation coverage — Rayforce (maincpu)

**86.5% decompiled · 13.5% remaining**  
`███████████████████████████████████░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1939 / 2429 | 334,784 / 387,104 | **86.5%** |
| …of which verified bit-exact vs MAME | 1706 | 310,254 | 80.1% |
| **Remaining** | 490 | 52,320 | **13.5%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 238/357 | 30,212 |  72.0% | `██████████████░░░░░░` |
| `0x010000` | 74/105 | 21,958 |  24.2% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 244/275 | 28,342 |  90.0% | `██████████████████░░` |
| `0x030000` | 254/351 | 37,336 |  83.3% | `█████████████████░░░` |
| `0x040000` | 296/388 | 41,172 |  88.6% | `██████████████████░░` |
| `0x050000` | 123/146 | 39,004 |  92.3% | `██████████████████░░` |
| `0x060000` | 127/152 | 37,956 |  97.4% | `███████████████████░` |
| `0x070000` | 88/92 | 33,476 |  96.9% | `███████████████████░` |
| `0x080000` | 93/111 | 40,984 |  92.9% | `███████████████████░` |
| `0x090000` | 196/211 | 43,256 |  93.9% | `███████████████████░` |
| `0x0A0000` | 157/185 | 28,622 |  90.6% | `██████████████████░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
