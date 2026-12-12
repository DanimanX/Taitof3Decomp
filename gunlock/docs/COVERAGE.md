# Decompilation coverage — Rayforce (maincpu)

**91.4% decompiled · 8.6% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2332 / 2421 | 353,690 / 386,824 | **91.4%** |
| …of which verified bit-exact vs MAME | 2090 | 328,042 | 84.8% |
| **Remaining** | 89 | 33,134 | **8.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 320/356 | 30,206 |  84.9% | `█████████████████░░░` |
| `0x010000` | 93/105 | 21,958 |  29.0% | `██████░░░░░░░░░░░░░░` |
| `0x020000` | 266/275 | 28,342 |  93.0% | `███████████████████░` |
| `0x030000` | 344/351 | 37,336 |  91.0% | `██████████████████░░` |
| `0x040000` | 385/388 | 41,172 |  96.6% | `███████████████████░` |
| `0x050000` | 144/146 | 39,004 |  99.7% | `████████████████████` |
| `0x060000` | 145/148 | 37,878 |  99.0% | `████████████████████` |
| `0x070000` | 90/91 | 33,316 |  98.6% | `████████████████████` |
| `0x080000` | 106/111 | 40,984 |  94.9% | `███████████████████░` |
| `0x090000` | 208/211 | 43,256 |  96.1% | `███████████████████░` |
| `0x0A0000` | 178/185 | 28,622 |  94.9% | `███████████████████░` |
| `0x0B0000` | 53/54 | 4,750 |  99.6% | `████████████████████` |

Code bytes = instruction bytes of the 2421 Ghidra functions in maincpu (386,824 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
