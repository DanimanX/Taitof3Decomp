# Decompilation coverage — Rayforce (maincpu)

**74.1% decompiled · 25.9% remaining**  
`██████████████████████████████░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 1855 / 2429 | 287,014 / 387,104 | **74.1%** |
| …of which verified bit-exact vs MAME | 1630 | 262,682 | 67.9% |
| **Remaining** | 574 | 100,090 | **25.9%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 206/357 | 30,212 |  49.9% | `██████████░░░░░░░░░░` |
| `0x010000` | 72/105 | 21,958 |  22.5% | `████░░░░░░░░░░░░░░░░` |
| `0x020000` | 240/275 | 28,342 |  88.3% | `██████████████████░░` |
| `0x030000` | 249/351 | 37,336 |  78.1% | `████████████████░░░░` |
| `0x040000` | 293/388 | 41,172 |  86.0% | `█████████████████░░░` |
| `0x050000` | 114/146 | 39,004 |  79.8% | `████████████████░░░░` |
| `0x060000` | 122/152 | 37,956 |  90.5% | `██████████████████░░` |
| `0x070000` | 80/92 | 33,476 |  59.6% | `████████████░░░░░░░░` |
| `0x080000` | 88/111 | 40,984 |  73.0% | `███████████████░░░░░` |
| `0x090000` | 194/211 | 43,256 |  80.2% | `████████████████░░░░` |
| `0x0A0000` | 148/185 | 28,622 |  79.5% | `████████████████░░░░` |
| `0x0B0000` | 49/56 | 4,786 |  96.5% | `███████████████████░` |

Code bytes = instruction bytes of the 2429 Ghidra functions in maincpu (387,104 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
