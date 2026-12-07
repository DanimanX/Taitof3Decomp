# Decompilation coverage — Rayforce (maincpu)

**7.3% decompiled · 92.7% remaining**  
`███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 279 / 2429 | 28,302 / 387,104 | **7.3%** |
| …of which verified bit-exact vs MAME | 236 | 25,414 | 6.6% |
| **Remaining** | 2150 | 358,802 | **92.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 101/357 | 30,212 |  26.8% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 27/105 | 21,958 |  11.7% | `██░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 106/275 | 28,342 |  48.1% | `██████████░░░░░░░░░░` |
| `0x030000` | 28/351 | 37,336 |   8.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 3/388 | 41,172 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 1/146 | 39,004 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/152 | 37,956 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/92 | 33,476 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/211 | 43,256 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 1/185 | 28,622 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 12/56 | 4,786 |  13.7% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
