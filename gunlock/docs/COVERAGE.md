# Decompilation coverage — Rayforce (maincpu)

**75.0% decompiled · 25.0% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1873 / 2429 | 290,280 / 387,104 | **75.0%** |
| …of which verified bit-exact vs MAME | 1647 | 265,936 | 68.7% |
| **Remaining** | 556 | 96,824 | **25.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 212/357 | 30,212 |  53.2% | `███████████░░░░░░░░░` |
| `0x010000` | 74/105 | 21,958 |  24.2% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 240/275 | 28,342 |  88.3% | `██████████████████░░` |
| `0x030000` | 249/351 | 37,336 |  78.1% | `████████████████░░░░` |
| `0x040000` | 294/388 | 41,172 |  86.5% | `█████████████████░░░` |
| `0x050000` | 115/146 | 39,004 |  80.3% | `████████████████░░░░` |
| `0x060000` | 124/152 | 37,956 |  91.5% | `██████████████████░░` |
| `0x070000` | 81/92 | 33,476 |  60.2% | `████████████░░░░░░░░` |
| `0x080000` | 89/111 | 40,984 |  73.5% | `███████████████░░░░░` |
| `0x090000` | 194/211 | 43,256 |  80.2% | `████████████████░░░░` |
| `0x0A0000` | 152/185 | 28,622 |  82.1% | `████████████████░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
