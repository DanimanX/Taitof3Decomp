# Decompilation coverage — Rayforce (maincpu)

**42.7% decompiled · 57.3% remaining**  
`█████████████████░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1094 / 2429 | 165,462 / 387,104 | **42.7%** |
| …of which verified bit-exact vs MAME | 980 | 156,144 | 40.3% |
| **Remaining** | 1335 | 221,642 | **57.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 121/357 | 30,212 |  33.4% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 40/105 | 21,958 |  14.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 195/275 | 28,342 |  74.1% | `███████████████░░░░░` |
| `0x030000` | 163/351 | 37,336 |  52.0% | `██████████░░░░░░░░░░` |
| `0x040000` | 173/388 | 41,172 |  56.4% | `███████████░░░░░░░░░` |
| `0x050000` | 74/146 | 39,004 |  37.6% | `████████░░░░░░░░░░░░` |
| `0x060000` | 55/152 | 37,956 |  28.9% | `██████░░░░░░░░░░░░░░` |
| `0x070000` | 53/92 | 33,476 |  36.0% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 62/111 | 40,984 |  64.1% | `█████████████░░░░░░░` |
| `0x090000` | 108/211 | 43,256 |  46.9% | `█████████░░░░░░░░░░░` |
| `0x0A0000` | 32/185 | 28,622 |  11.2% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 18/56 | 4,786 |  21.2% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
