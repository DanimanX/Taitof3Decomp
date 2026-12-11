# Decompilation coverage — Rayforce (maincpu)

**71.2% decompiled · 28.8% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1754 / 2429 | 275,748 / 387,104 | **71.2%** |
| …of which verified bit-exact vs MAME | 1537 | 252,534 | 65.2% |
| **Remaining** | 675 | 111,356 | **28.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 198/357 | 30,212 |  46.7% | `█████████░░░░░░░░░░░` |
| `0x010000` | 69/105 | 21,958 |  21.4% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 237/275 | 28,342 |  87.2% | `█████████████████░░░` |
| `0x030000` | 235/351 | 37,336 |  74.1% | `███████████████░░░░░` |
| `0x040000` | 264/388 | 41,172 |  79.5% | `████████████████░░░░` |
| `0x050000` | 107/146 | 39,004 |  77.5% | `████████████████░░░░` |
| `0x060000` | 118/152 | 37,956 |  89.1% | `██████████████████░░` |
| `0x070000` | 78/92 | 33,476 |  58.8% | `████████████░░░░░░░░` |
| `0x080000` | 87/111 | 40,984 |  72.8% | `███████████████░░░░░` |
| `0x090000` | 187/211 | 43,256 |  77.9% | `████████████████░░░░` |
| `0x0A0000` | 125/185 | 28,622 |  69.5% | `██████████████░░░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
