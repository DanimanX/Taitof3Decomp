# Decompilation coverage — Rayforce (maincpu)

**11.7% decompiled · 88.3% remaining**  
`█████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 458 / 2429 | 45,384 / 387,104 | **11.7%** |
| …of which verified bit-exact vs MAME | 402 | 41,546 | 10.7% |
| **Remaining** | 1971 | 341,720 | **88.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 107/357 | 30,212 |  27.5% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 37/105 | 21,958 |  13.5% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 115/275 | 28,342 |  49.7% | `██████████░░░░░░░░░░` |
| `0x030000` | 99/351 | 37,336 |  30.7% | `██████░░░░░░░░░░░░░░` |
| `0x040000` | 42/388 | 41,172 |  13.4% | `███░░░░░░░░░░░░░░░░░` |
| `0x050000` | 9/146 | 39,004 |   0.8% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/152 | 37,956 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 1/92 | 33,476 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 13/211 | 43,256 |   1.3% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 20/185 | 28,622 |   4.8% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 13/56 | 4,786 |  14.8% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
