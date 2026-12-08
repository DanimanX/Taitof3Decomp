# Decompilation coverage — Rayforce (maincpu)

**17.8% decompiled · 82.2% remaining**  
`███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 635 / 2429 | 68,900 / 387,104 | **17.8%** |
| …of which verified bit-exact vs MAME | 566 | 63,382 | 16.4% |
| **Remaining** | 1794 | 318,204 | **82.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 113/357 | 30,212 |  31.6% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 37/105 | 21,958 |  13.5% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 120/275 | 28,342 |  51.0% | `██████████░░░░░░░░░░` |
| `0x030000` | 122/351 | 37,336 |  39.3% | `████████░░░░░░░░░░░░` |
| `0x040000` | 132/388 | 41,172 |  40.5% | `████████░░░░░░░░░░░░` |
| `0x050000` | 42/146 | 39,004 |  13.9% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/152 | 37,956 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 1/92 | 33,476 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 23/211 | 43,256 |   4.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 27/185 | 28,622 |   8.5% | `██░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 16/56 | 4,786 |  18.2% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
