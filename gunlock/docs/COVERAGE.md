# Decompilation coverage — Rayforce (maincpu)

**90.8% decompiled · 9.2% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2312 / 2421 | 351,254 / 386,824 | **90.8%** |
| …of which verified bit-exact vs MAME | 2070 | 325,606 | 84.2% |
| **Remaining** | 109 | 35,570 | **9.2%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 315/356 | 30,206 |  83.1% | `█████████████████░░░` |
| `0x010000` | 89/105 | 21,958 |  27.0% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 264/275 | 28,342 |  92.1% | `██████████████████░░` |
| `0x030000` | 339/351 | 37,336 |  89.4% | `██████████████████░░` |
| `0x040000` | 385/388 | 41,172 |  96.6% | `███████████████████░` |
| `0x050000` | 144/146 | 39,004 |  99.7% | `████████████████████` |
| `0x060000` | 144/148 | 37,878 |  98.6% | `████████████████████` |
| `0x070000` | 90/91 | 33,316 |  98.6% | `████████████████████` |
| `0x080000` | 106/111 | 40,984 |  94.9% | `███████████████████░` |
| `0x090000` | 207/211 | 43,256 |  95.7% | `███████████████████░` |
| `0x0A0000` | 176/185 | 28,622 |  93.9% | `███████████████████░` |
| `0x0B0000` | 53/54 | 4,750 |  99.6% | `████████████████████` |

Code bytes = instruction bytes of the 2421 Ghidra functions in maincpu (386,824 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
