# Decompilation coverage — Puzzle Bobble 3 (maincpu)

**68.1% decompiled · 31.9% remaining**  
`███████████████████████████░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1230 / 1632 | 108,042 / 158,688 | **68.1%** |
| …of which verified bit-exact vs MAME | 971 | 89,338 | 56.3% |
| **Remaining** | 402 | 50,646 | **31.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 219/343 | 29,434 |  48.2% | `██████████░░░░░░░░░░` |
| `0x010000` | 0/3 | 362 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 86/118 | 7,508 |  70.4% | `██████████████░░░░░░` |
| `0x050000` | 12/40 | 4,038 |  26.1% | `█████░░░░░░░░░░░░░░░` |
| `0x060000` | 82/125 | 15,368 |  43.2% | `█████████░░░░░░░░░░░` |
| `0x070000` | 0/8 | 1,018 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 241/291 | 16,578 |  76.1% | `███████████████░░░░░` |
| `0x090000` | 246/279 | 17,656 |  78.4% | `████████████████░░░░` |
| `0x0A0000` | 214/249 | 43,814 |  76.9% | `███████████████░░░░░` |
| `0x0B0000` | 130/147 | 22,218 |  93.2% | `███████████████████░` |
| `0x120000` | 0/17 | 510 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x130000` | 0/1 | 20 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x140000` | 0/8 | 48 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x150000` | 0/3 | 116 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 1632 Ghidra functions in maincpu (158,688 of 159,352 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`pbobble3/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `pbobble3/src/`. Regenerate with `make coverage-pbobble3`.
