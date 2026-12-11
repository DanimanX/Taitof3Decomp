# Decompilation coverage — Rayforce (maincpu)

**77.3% decompiled · 22.7% remaining**  
`███████████████████████████████░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1901 / 2429 | 299,038 / 387,104 | **77.3%** |
| …of which verified bit-exact vs MAME | 1673 | 274,672 | 71.0% |
| **Remaining** | 528 | 88,066 | **22.7%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 220/357 | 30,212 |  61.9% | `████████████░░░░░░░░` |
| `0x010000` | 74/105 | 21,958 |  24.2% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 242/275 | 28,342 |  89.9% | `██████████████████░░` |
| `0x030000` | 252/351 | 37,336 |  80.3% | `████████████████░░░░` |
| `0x040000` | 295/388 | 41,172 |  86.5% | `█████████████████░░░` |
| `0x050000` | 121/146 | 39,004 |  86.9% | `█████████████████░░░` |
| `0x060000` | 124/152 | 37,956 |  91.5% | `██████████████████░░` |
| `0x070000` | 83/92 | 33,476 |  62.9% | `█████████████░░░░░░░` |
| `0x080000` | 92/111 | 40,984 |  75.1% | `███████████████░░░░░` |
| `0x090000` | 194/211 | 43,256 |  80.2% | `████████████████░░░░` |
| `0x0A0000` | 155/185 | 28,622 |  84.6% | `█████████████████░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
