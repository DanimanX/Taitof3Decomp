# Decompilation coverage — Rayforce (maincpu)

**6.7% decompiled · 93.3% remaining**  
`███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 247 / 2244 | 25,266 / 377,858 | **6.7%** |
| …of which verified bit-exact vs MAME | 205 | 22,398 | 5.9% |
| **Remaining** | 1997 | 352,592 | **93.3%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 97/353 | 30,072 |  26.5% | `█████░░░░░░░░░░░░░░░` |
| `0x010000` | 27/100 | 21,586 |  12.0% | `██░░░░░░░░░░░░░░░░░░` |
| `0x020000` | 106/273 | 28,228 |  48.3% | `██████████░░░░░░░░░░` |
| `0x030000` | 5/341 | 37,310 |   1.1% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x040000` | 0/230 | 32,652 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x050000` | 0/146 | 39,004 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x060000` | 0/152 | 37,956 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x070000` | 0/92 | 33,476 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x080000` | 0/111 | 40,984 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x090000` | 0/205 | 43,182 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0A0000` | 0/185 | 28,622 |   0.0% | `░░░░░░░░░░░░░░░░░░░░` |
| `0x0B0000` | 12/56 | 4,786 |  13.7% | `███░░░░░░░░░░░░░░░░░` |

Code bytes = instruction bytes of the 2244 Ghidra functions in maincpu (377,858 of 384,880 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as decompiled when its entry is annotated `ROM 0x…` in `gunlock/src/`. Regenerate with `make coverage-gunlock`.
