# Codex brief: capture + translate uncaptured bublbob2 routines

First read bublbob2/work/AGENT_BRIEF.md (conventions, check tool, pitfalls,
examples). Same rules: do NOT run git, do NOT edit bublbob2/src, tests/,
scripts/, src/; do NOT run `check_ea.py accept`. Drafts go to
`bublbob2/work/drafts/codex/bb_ADDR.c`. You MAY run any python3/shell you
need (including `python3 -c`).

The routines you get have no (or too few) captured calls, because the save
states never reach them (enemy types of later rounds, bosses, spawners).
You make captures yourself, then translate until BIT-EXACT.

## Capturing

- Gameplay capture: `python3 bublbob2/work/tools/cap.py ADDR [N=30] [MAXF=1500] [STATES="..."]`
- Injected capture (synthetic calls, ~10 s):
  `python3 bublbob2/work/tools/inj.py ADDR STATE HOOK [N=20] [MAXF=200] [F3_INJECT_STACK=..] [F3_INJECT_REGS=..] [F3_POKE32=..] [F3_POKE8=..]`
  At hook PC HOOK (reached every frame) ADDR is called once per frame with
  the game's registers there; you override registers/stack args. Tested:
  `inj.py 0BDAB6 P_play2500 01B6E0` gives 10 pairs. Good hooks: 01B6E0
  (enemy runner), 01BEAC (enemy physics, SP+4 = enemy), 018D64 (player).
  Option details: header of scripts/lua/capture_fn.lua (F3_INJECT_STACK
  "v1,v2" = hex longs at 4(SP), 8(SP); "a|b|c" cycles per call;
  F3_INJECT_REGS "A0=404148,D0=3"; F3_POKE32 "addr=val"; F3_NOIRQ=1 if a long
  routine is cut by VBlank).
- Captures replace bublbob2/work/ram/fn_ADDR_*; check with
  `python3 bublbob2/work/tools/chk.py listing ADDR` / `check ADDR draft`.
- Work RAM: A5 = 0x408000. Enemies 16 x 0x80 at 0x404148, players 2 x 0x80
  at 0x404948, bubbles 24 x 0x40 at 0x401948, effects at 0x401F48 (0x40
  each), items at 0x402A48. Find the caller (search the ROM
  bublbob2/work/maincpu.bin for jsr/bsr/pointer tables to ADDR) to learn what
  arguments it really gets, and use realistic ones (e.g. a live enemy slot):
  pass several values with "|" so different branches run.
- A capture is only accepted if a do-nothing function would fail it
  ("weak capture"); choose inputs so the routine does real work, and cover
  its main branches (more pairs, several arg sets). A routine whose inputs
  make it crash or never return: skip it.
- Skip routines using Line-A opcodes ($Axxx), input ports 0x4A0000, or waits
  for VBlank (see AGENT_BRIEF.md).
- Callees: only call functions declared in bublbob2/src/bb_auto.h. Untranslated
  callee in a reached path: translate it too inside your draft as a static
  function with its own `/* ROM 0xSUB: */` header, or `return -1` there.

## Report

For each ADDR, one line: `ADDR RESULT-line | recipe (inj.py/cap.py args used)`.
Also keep every successful recipe (inj.py logs it to bublbob2/work/inj_recipes.tsv).
