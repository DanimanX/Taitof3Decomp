# Decompilation coverage — Rayforce (maincpu)

**92.4% decompiled · 7.6% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2345 / 2421 | 357,580 / 386,824 | **92.4%** |
| …of which verified bit-exact vs MAME | 2103 | 331,932 | 85.8% |
| **Remaining** | 76 | 29,244 | **7.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 325/356 | 30,206 |  85.7% | `█████████████████░░░` |
| `0x010000` | 94/105 | 21,958 |  29.3% | `██████░░░░░░░░░░░░░░` |
| `0x020000` | 268/275 | 28,342 |  93.5% | `███████████████████░` |
| `0x030000` | 345/351 | 37,336 |  99.6% | `████████████████████` |
| `0x040000` | 385/388 | 41,172 |  96.6% | `███████████████████░` |
| `0x050000` | 145/146 | 39,004 |  99.9% | `████████████████████` |
| `0x060000` | 146/148 | 37,878 |  99.2% | `████████████████████` |
| `0x070000` | 90/91 | 33,316 |  98.6% | `████████████████████` |
| `0x080000` | 107/111 | 40,984 |  95.1% | `███████████████████░` |
| `0x090000` | 208/211 | 43,256 |  96.1% | `███████████████████░` |
| `0x0A0000` | 178/185 | 28,622 |  94.9% | `███████████████████░` |
| `0x0B0000` | 54/54 | 4,750 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2421 Ghidra functions in maincpu (386,824 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
