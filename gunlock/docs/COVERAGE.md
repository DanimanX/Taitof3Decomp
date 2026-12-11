# Decompilation coverage — Rayforce (maincpu)

**69.4% decompiled · 30.6% remaining**  
`████████████████████████████░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1633 / 2429 | 268,798 / 387,104 | **69.4%** |
| …of which verified bit-exact vs MAME | 1419 | 245,230 | 63.3% |
| **Remaining** | 796 | 118,306 | **30.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 186/357 | 30,212 |  45.5% | `█████████░░░░░░░░░░░` |
| `0x010000` | 64/105 | 21,958 |  20.3% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 230/275 | 28,342 |  85.6% | `█████████████████░░░` |
| `0x030000` | 232/351 | 37,336 |  73.8% | `███████████████░░░░░` |
| `0x040000` | 242/388 | 41,172 |  77.3% | `███████████████░░░░░` |
| `0x050000` | 105/146 | 39,004 |  77.2% | `███████████████░░░░░` |
| `0x060000` | 115/152 | 37,956 |  88.7% | `██████████████████░░` |
| `0x070000` | 77/92 | 33,476 |  58.7% | `████████████░░░░░░░░` |
| `0x080000` | 79/111 | 40,984 |  71.7% | `██████████████░░░░░░` |
| `0x090000` | 173/211 | 43,256 |  76.7% | `███████████████░░░░░` |
| `0x0A0000` | 108/185 | 28,622 |  66.8% | `█████████████░░░░░░░` |
| `0x0B0000` | 22/56 | 4,786 |  37.1% | `███████░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
