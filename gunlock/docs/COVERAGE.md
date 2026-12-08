# Decompilation coverage — Rayforce (maincpu)

**17.4% decompiled · 82.6% remaining**  
`███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 621 / 2429 | 67,364 / 387,104 | **17.4%** |
| …of which verified bit-exact vs MAME | 552 | 61,846 | 16.0% |
| **Remaining** | 1808 | 319,740 | **82.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 108/357 | 30,212 |  30.7% | `██████░░░░░░░░░░░░░░` |
| `0x010000` | 37/105 | 21,958 |  13.5% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 120/275 | 28,342 |  51.0% | `██████████░░░░░░░░░░` |
| `0x030000` | 122/351 | 37,336 |  39.3% | `████████░░░░░░░░░░░░` |
| `0x040000` | 127/388 | 41,172 |  38.5% | `████████░░░░░░░░░░░░` |
| `0x050000` | 41/146 | 39,004 |  13.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x060000` | 2/152 | 37,956 |   0.2% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 1/92 | 33,476 |   0.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 23/211 | 43,256 |   4.1% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 24/185 | 28,622 |   7.3% | `█░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 16/56 | 4,786 |  18.2% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
