# Decompilation coverage — Rayforce (maincpu)

**47.9% decompiled · 52.1% remaining**  
`███████████████████░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1218 / 2429 | 185,258 / 387,104 | **47.9%** |
| …of which verified bit-exact vs MAME | 1072 | 171,492 | 44.3% |
| **Remaining** | 1211 | 201,846 | **52.1%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 143/357 | 30,212 |  36.0% | `███████░░░░░░░░░░░░░` |
| `0x010000` | 40/105 | 21,958 |  14.8% | `███░░░░░░░░░░░░░░░░░` |
| `0x020000` | 198/275 | 28,342 |  74.5% | `███████████████░░░░░` |
| `0x030000` | 197/351 | 37,336 |  61.4% | `████████████░░░░░░░░` |
| `0x040000` | 188/388 | 41,172 |  61.0% | `████████████░░░░░░░░` |
| `0x050000` | 82/146 | 39,004 |  48.8% | `██████████░░░░░░░░░░` |
| `0x060000` | 61/152 | 37,956 |  37.9% | `████████░░░░░░░░░░░░` |
| `0x070000` | 55/92 | 33,476 |  37.1% | `███████░░░░░░░░░░░░░` |
| `0x080000` | 70/111 | 40,984 |  66.5% | `█████████████░░░░░░░` |
| `0x090000` | 127/211 | 43,256 |  54.0% | `███████████░░░░░░░░░` |
| `0x0A0000` | 38/185 | 28,622 |  15.6% | `███░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 19/56 | 4,786 |  22.3% | `████░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
