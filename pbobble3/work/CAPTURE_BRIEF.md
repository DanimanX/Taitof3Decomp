# Capture brief: capture + translate uncaptured pbobble3 routines

First read pbobble3/work/AGENT_BRIEF.md (conventions, check tool, pitfalls,
examples). Same rules: do NOT run git, do NOT edit pbobble3/src, tests/,
scripts/, src/; do NOT run `check_ea.py accept`. Drafts go to
`pbobble3/work/drafts/codex/pb_ADDR.c`. You MAY run any python3/shell you
need (including `python3 -c`).

The routines you get have no (or too few) captured calls, because the save
states never reach them (other modes, later rounds, menus, endings).
You make captures yourself, then translate until BIT-EXACT.

## Capturing

- Gameplay capture: `python3 pbobble3/work/tools/cap.py ADDR [N=30] [MAXF=1500] [STATES="..."]`
- Injected capture (synthetic calls, ~10 s):
  `python3 pbobble3/work/tools/inj.py ADDR STATE HOOK [N=20] [MAXF=200] [F3_INJECT_STACK=..] [F3_INJECT_REGS=..] [F3_POKE32=..] [F3_POKE8=..]`
  At hook PC HOOK (reached every frame) ADDR is called once per frame with
  the game's registers there; you override registers/stack args.
  Default hook: 0803CC (every frame, supervisor mode), e.g.
  `python3 pbobble3/work/tools/inj.py ADDR P_play2500 0803CC F3_INJECT_REGS=A0=...`.
  Better hooks are the callers' own loops (the object runner that calls
  ADDR's siblings), so registers like A0/A4 hold a live object.
- Captures replace pbobble3/work/ram/fn_ADDR_*; check with
  `python3 pbobble3/work/tools/chk.py listing ADDR` / `check ADDR draft`.
- Work RAM: A5 = 0x408000. Find the caller (search the ROM
  pbobble3/work/maincpu.bin for jsr/bsr/pointer tables to ADDR) to learn what
  arguments it really gets, and use realistic ones (e.g. a live object slot):
  pass several values with "|" so different branches run.
- A capture is only accepted if a do-nothing function would fail it
  ("weak capture"); choose inputs so the routine does real work, and cover
  its main branches (more pairs, several arg sets). A routine whose inputs
  make it crash or never return: skip it.
- Routines with `trap #$5` (task yield) are done by segments, see TRAMOS below. Trap/exception handlers: F3_INJECT_EXC=1.
- Callees: only call functions declared in pbobble3/src/pb_auto.h. Untranslated
  callee in a reached path: translate it too inside your draft as a static
  function with its own `/* ROM 0xSUB: */` header, or `return -1` there.

## Report

For each ADDR, one line: `ADDR RESULT-line | recipe (inj.py/cap.py args used)`.
Also keep every successful recipe (inj.py logs it to pbobble3/work/inj_recipes.tsv).
## States

pbobble3 save states: A_attract1000 A_attract2400 A_attract4000 (demo), P_select
(mode select), P_play2500 P_play3500 P_play5000 P_play7000 (1P game),
V_vs3000 V_vs6000 (2P versus).

## TRAMOS: task bodies that yield with `trap #$5`

These never return, so cap.py/inj.py give 0 pairs. Use `python3 pbobble3/work/tools/seg.py` (run `cat` on it: the header
documents everything).
1. `seg.py list FUNC`: resume PCs (entry + after each trap #$5) and exits.
2. `seg.py cap FUNC all N=20 MAXF=1500 [STATES="..."]`: natural capture. pbobble3/work/survey/hit_<STATE>.tsv tells the
   first frame each PC ran in each state. If the task never runs, inject each resume PC:
   `seg.py inj FUNC RESUME P_play2500 0803CC N=12 F3_INJECT_REGS=... [F3_POKE8=..]`. One capture per RESUME; all of them
   are checked together, so make them for as many resume PCs as you can.
3. C: `switch (r->pc) { case 0xFUNC: goto L_FUNC; case 0x<resume>: goto L_<resume>; default: return -1; }`. At each
   `trap #$5`, rts or rte: `r->pc = 0x<address of that instruction>u; return 0;` WITHOUT pushing or popping. If a callee
   is the one that yields, the segment ends at 001108 with the exception frame pushed.
4. `seg.py check FUNC draft.c` until `RESULT FUNC: BIT-EXACT on N segments`. At least 3 pairs in total.
