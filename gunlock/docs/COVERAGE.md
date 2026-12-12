# Decompilation coverage — Rayforce (maincpu)

**97.7% decompiled · 2.3% remaining**  
`███████████████████████████████████████░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 2393 / 2418 | 378,026 / 386,766 | **97.7%** |
| …of which verified bit-exact vs MAME | 2149 | 352,034 | 91.0% |
| **Remaining** | 25 | 8,740 | **2.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 344/356 | 30,206 |  91.3% | `██████████████████░░` |
| `0x010000` | 102/105 | 21,958 |  95.5% | `███████████████████░` |
| `0x020000` | 272/274 | 28,340 |  96.1% | `███████████████████░` |
| `0x030000` | 349/349 | 37,280 | 100.0% | `████████████████████` |
| `0x040000` | 386/388 | 41,172 |  97.6% | `████████████████████` |
| `0x050000` | 146/146 | 39,004 | 100.0% | `████████████████████` |
| `0x060000` | 147/148 | 37,878 |  99.3% | `████████████████████` |
| `0x070000` | 90/91 | 33,316 |  98.6% | `████████████████████` |
| `0x080000` | 110/111 | 40,984 |  98.9% | `████████████████████` |
| `0x090000` | 209/211 | 43,256 |  96.7% | `███████████████████░` |
| `0x0A0000` | 184/185 | 28,622 |  98.5% | `████████████████████` |
| `0x0B0000` | 54/54 | 4,750 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2418 Ghidra functions in maincpu (386,766 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
