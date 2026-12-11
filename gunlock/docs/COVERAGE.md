# Decompilation coverage — Rayforce (maincpu)

**83.0% decompiled · 17.0% remaining**  
`█████████████████████████████████░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1921 / 2429 | 321,298 / 387,104 | **83.0%** |
| …of which verified bit-exact vs MAME | 1690 | 296,810 | 76.7% |
| **Remaining** | 508 | 65,806 | **17.0%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 229/357 | 30,212 |  68.1% | `██████████████░░░░░░` |
| `0x010000` | 74/105 | 21,958 |  24.2% | `█████░░░░░░░░░░░░░░░` |
| `0x020000` | 243/275 | 28,342 |  89.9% | `██████████████████░░` |
| `0x030000` | 253/351 | 37,336 |  80.3% | `████████████████░░░░` |
| `0x040000` | 296/388 | 41,172 |  88.6% | `██████████████████░░` |
| `0x050000` | 122/146 | 39,004 |  89.4% | `██████████████████░░` |
| `0x060000` | 124/152 | 37,956 |  91.5% | `██████████████████░░` |
| `0x070000` | 86/92 | 33,476 |  79.5% | `████████████████░░░░` |
| `0x080000` | 93/111 | 40,984 |  92.9% | `███████████████████░` |
| `0x090000` | 195/211 | 43,256 |  89.3% | `██████████████████░░` |
| `0x0A0000` | 157/185 | 28,622 |  90.6% | `██████████████████░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
