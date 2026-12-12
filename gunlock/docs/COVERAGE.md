# Decompilation coverage — Rayforce (maincpu)

**91.2% decompiled · 8.8% remaining**  
`████████████████████████████████████░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2322 / 2421 | 352,734 / 386,824 | **91.2%** |
| …of which verified bit-exact vs MAME | 2080 | 327,086 | 84.6% |
| **Remaining** | 99 | 34,090 | **8.8%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 317/356 | 30,206 |  84.0% | `█████████████████░░░` |
| `0x010000` | 90/105 | 21,958 |  27.7% | `██████░░░░░░░░░░░░░░` |
| `0x020000` | 265/275 | 28,342 |  92.6% | `███████████████████░` |
| `0x030000` | 341/351 | 37,336 |  90.2% | `██████████████████░░` |
| `0x040000` | 385/388 | 41,172 |  96.6% | `███████████████████░` |
| `0x050000` | 144/146 | 39,004 |  99.7% | `████████████████████` |
| `0x060000` | 145/148 | 37,878 |  99.0% | `████████████████████` |
| `0x070000` | 90/91 | 33,316 |  98.6% | `████████████████████` |
| `0x080000` | 106/111 | 40,984 |  94.9% | `███████████████████░` |
| `0x090000` | 208/211 | 43,256 |  96.1% | `███████████████████░` |
| `0x0A0000` | 178/185 | 28,622 |  94.9% | `███████████████████░` |
| `0x0B0000` | 53/54 | 4,750 |  99.6% | `████████████████████` |

Code bytes = instruction bytes of the 2421 Ghidra functions in maincpu (386,824 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
