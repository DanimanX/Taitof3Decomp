# Decompilation coverage — Rayforce (maincpu)

**78.4% of the code translated · 21.6% remaining**  
`███████████████████████████████░░░░░░░░░`  
Every routine has a C entry point that passes its MAME test (100.0%), but many still return -1 on the paths no MAME capture has reached yet; those instructions count as missing.

| | functions | bytes | % |
|---|---:|---:|---:|
| **Instructions translated to C (every path)** | | 295,942 / 377,690 | **78.4%** |
| Routines with a C entry point | 2417 / 2417 | 386,640 / 386,640 (whole span) | 100.0% |
| …of which pass a bit-exact test vs MAME | 2417 | 386,640 (whole span) | 100.0% |
| **Instructions still missing** | | 81,748 | **21.6%** |

## Map by 64 KiB ROM bank

`█` decompiled · `░` remaining (by code bytes)

| ROM bank | functions (done/total) | code bytes | decompiled | map |
|---|---:|---:|---:|---|
| `0x000000` | 356/356 | 30,206 | 100.0% | `████████████████████` |
| `0x010000` | 104/104 | 21,832 | 100.0% | `████████████████████` |
| `0x020000` | 274/274 | 28,340 | 100.0% | `████████████████████` |
| `0x030000` | 349/349 | 37,280 | 100.0% | `████████████████████` |
| `0x040000` | 388/388 | 41,172 | 100.0% | `████████████████████` |
| `0x050000` | 146/146 | 39,004 | 100.0% | `████████████████████` |
| `0x060000` | 148/148 | 37,878 | 100.0% | `████████████████████` |
| `0x070000` | 91/91 | 33,316 | 100.0% | `████████████████████` |
| `0x080000` | 111/111 | 40,984 | 100.0% | `████████████████████` |
| `0x090000` | 211/211 | 43,256 | 100.0% | `████████████████████` |
| `0x0A0000` | 185/185 | 28,622 | 100.0% | `████████████████████` |
| `0x0B0000` | 54/54 | 4,750 | 100.0% | `████████████████████` |

Code bytes = instruction bytes of the 2417 Ghidra functions in maincpu (386,640 of 394,852 disassembled bytes). The function list comes from Ghidra seeded with every PC MAME executed in traced play (`gunlock/work/functions.tsv`). A function counts as having a C entry point when its entry is annotated `ROM 0x…` in `gunlock/src/`; an instruction counts as translated when its address is translated in `gunlock/src/` (not just listed as 'no capture reaches it yet, not counted'). Regenerate with `make coverage-gunlock`.
