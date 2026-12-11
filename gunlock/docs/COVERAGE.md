# Decompilation coverage — Rayforce (maincpu)

**74.7% decompiled · 25.3% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1867 / 2429 | 289,042 / 387,104 | **74.7%** |
| …of which verified bit-exact vs MAME | 1641 | 264,698 | 68.4% |
| **Remaining** | 562 | 98,062 | **25.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 210/357 | 30,212 |  51.8% | `██████████░░░░░░░░░░` |
| `0x010000` | 73/105 | 21,958 |  23.3% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 240/275 | 28,342 |  88.3% | `██████████████████░░` |
| `0x030000` | 249/351 | 37,336 |  78.1% | `████████████████░░░░` |
| `0x040000` | 294/388 | 41,172 |  86.5% | `█████████████████░░░` |
| `0x050000` | 115/146 | 39,004 |  80.3% | `████████████████░░░░` |
| `0x060000` | 124/152 | 37,956 |  91.5% | `██████████████████░░` |
| `0x070000` | 80/92 | 33,476 |  59.6% | `████████████░░░░░░░░` |
| `0x080000` | 88/111 | 40,984 |  73.0% | `███████████████░░░░░` |
| `0x090000` | 194/211 | 43,256 |  80.2% | `████████████████░░░░` |
| `0x0A0000` | 151/185 | 28,622 |  81.4% | `████████████████░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
