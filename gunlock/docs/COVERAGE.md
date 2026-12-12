# Decompilation coverage — Rayforce (maincpu)

**92.7% decompiled · 7.3% remaining**  
`█████████████████████████████████████░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2356 / 2421 | 358,470 / 386,824 | **92.7%** |
| …of which verified bit-exact vs MAME | 2114 | 332,822 | 86.0% |
| **Remaining** | 65 | 28,354 | **7.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 328/356 | 30,206 |  85.9% | `█████████████████░░░` |
| `0x010000` | 96/105 | 21,958 |  30.2% | `██████░░░░░░░░░░░░░░` |
| `0x020000` | 269/275 | 28,342 |  93.5% | `███████████████████░` |
| `0x030000` | 346/351 | 37,336 |  99.7% | `████████████████████` |
| `0x040000` | 385/388 | 41,172 |  96.6% | `███████████████████░` |
| `0x050000` | 145/146 | 39,004 |  99.9% | `████████████████████` |
| `0x060000` | 146/148 | 37,878 |  99.2% | `████████████████████` |
| `0x070000` | 90/91 | 33,316 |  98.6% | `████████████████████` |
| `0x080000` | 108/111 | 40,984 |  95.1% | `███████████████████░` |
| `0x090000` | 209/211 | 43,256 |  96.7% | `███████████████████░` |
| `0x0A0000` | 180/185 | 28,622 |  96.0% | `███████████████████░` |
| `0x0B0000` | 54/54 | 4,750 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2421 Ghidra functions in maincpu (386,824 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
