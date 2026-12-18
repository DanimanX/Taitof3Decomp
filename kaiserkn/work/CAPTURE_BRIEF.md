# Capture brief: capture + translate uncaptured kaiserkn routines

First read kaiserkn/work/AGENT_BRIEF.md (conventions, check tool, pitfalls,
examples). Same rules: do NOT run git, do NOT edit kaiserkn/src, tests/,
scripts/, src/; do NOT run `check_ea.py accept`. Drafts go to
`kaiserkn/work/drafts/codex/kk_ADDR.c`. You MAY run any python3/shell you
need (including `python3 -c`).

The routines you get have no (or too few) captured calls, because the save
states never reach them (enemy types of later rounds, bosses, spawners).
You make captures yourself, then translate until BIT-EXACT.

## Capturing

- Gameplay capture: `python3 kaiserkn/work/tools/cap.py ADDR [N=30] [MAXF=1500] [STATES="..."]`
- Injected capture (synthetic calls, ~10 s):
  `python3 kaiserkn/work/tools/inj.py ADDR STATE HOOK [N=20] [MAXF=200] [F3_INJECT_STACK=..] [F3_INJECT_REGS=..] [F3_POKE32=..] [F3_POKE8=..]`
  At hook PC HOOK (reached every frame) ADDR is called once per frame with
  the game's registers there; you override registers/stack args.
  Default hook: 000276 (main loop, every frame, user mode), e.g.
  `python3 kaiserkn/work/tools/inj.py ADDR P_play2500 000276 F3_INJECT_REGS=A0=...`.
  Better hooks are the callers' own loops (the object runner that calls
  ADDR's siblings), so registers like A0/A4 hold a live object.
- Captures replace kaiserkn/work/ram/fn_ADDR_*; check with
  `python3 kaiserkn/work/tools/chk.py listing ADDR` / `check ADDR draft`.
- Work RAM: A5 = 0x410000. Find the caller (search the ROM
  kaiserkn/work/maincpu.bin for jsr/bsr/pointer tables to ADDR) to learn what
  arguments it really gets, and use realistic ones (e.g. a live enemy slot):
  pass several values with "|" so different branches run.
- A capture is only accepted if a do-nothing function would fail it
  ("weak capture"); choose inputs so the routine does real work, and cover
  its main branches (more pairs, several arg sets). A routine whose inputs
  make it crash or never return: skip it.
- Skip routines using Line-A opcodes ($Axxx), input ports 0x4A0000, or waits
  for VBlank (see AGENT_BRIEF.md).
- Callees: only call functions declared in kaiserkn/src/kk_auto.h. Untranslated
  callee in a reached path: translate it too inside your draft as a static
  function with its own `/* ROM 0xSUB: */` header, or `return -1` there.

## Report

For each ADDR, one line: `ADDR RESULT-line | recipe (inj.py/cap.py args used)`.
Also keep every successful recipe (inj.py logs it to kaiserkn/work/inj_recipes.tsv).
## States

kaiserkn save states: A_attract1000 A_attract2400 A_attract4000 (demo), P_select
(character select), P_play2500 P_play3500 P_play5000 P_play7000 (1P vs CPU),
V_vs3000 V_vs6000 (2P versus).
