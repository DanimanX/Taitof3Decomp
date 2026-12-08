# Decompilation coverage — Rayforce (maincpu)

**15.9% decompiled · 84.1% remaining**  
`██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 573 / 2429 | 61,570 / 387,104 | **15.9%** |
| …of which verified bit-exact vs MAME | 505 | 56,674 | 14.6% |
| **Remaining** | 1856 | 325,534 | **84.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 108/357 | 30,212 |  30.7% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 37/105 | 21,958 |  13.5% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 119/275 | 28,342 |  50.6% | `██████████░░░░░░░░░░` |
| `0x030000` | 118/351 | 37,336 |  37.8% | `████████░░░░░░░░░░░░` |
| `0x040000` | 86/388 | 41,172 |  26.2% | `█████░░░░░░░░░░░░░░░` |
| `0x050000` | 41/146 | 39,004 |  13.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/152 | 37,956 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 1/92 | 33,476 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 21/211 | 43,256 |   4.0% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 24/185 | 28,622 |   7.3% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 16/56 | 4,786 |  18.2% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
