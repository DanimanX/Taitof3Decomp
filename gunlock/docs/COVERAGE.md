# Decompilation coverage — Rayforce (maincpu)

**90.2% decompiled · 9.8% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2295 / 2421 | 348,864 / 386,824 | **90.2%** |
| …of which verified bit-exact vs MAME | 2056 | 323,410 | 83.6% |
| **Remaining** | 126 | 37,960 | **9.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 302/356 | 30,206 |  78.0% | `████████████████░░░░` |
| `0x010000` | 89/105 | 21,958 |  27.0% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 264/275 | 28,342 |  92.1% | `██████████████████░░` |
| `0x030000` | 338/351 | 37,336 |  88.8% | `██████████████████░░` |
| `0x040000` | 385/388 | 41,172 |  96.6% | `███████████████████░` |
| `0x050000` | 144/146 | 39,004 |  99.7% | `████████████████████` |
| `0x060000` | 143/148 | 37,878 |  98.0% | `████████████████████` |
| `0x070000` | 90/91 | 33,316 |  98.6% | `████████████████████` |
| `0x080000` | 105/111 | 40,984 |  94.3% | `███████████████████░` |
| `0x090000` | 207/211 | 43,256 |  95.7% | `███████████████████░` |
| `0x0A0000` | 175/185 | 28,622 |  93.3% | `███████████████████░` |
| `0x0B0000` | 53/54 | 4,750 |  99.6% | `████████████████████` |

Code bytes = instruction bytes of the 2421 Ghidra functions in maincpu (386,824 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
