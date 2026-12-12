# Capture brief: capture + translate uncaptured gunlock routines

First read gunlock/work/AGENT_BRIEF.md (conventions, check tool, pitfalls,
examples). Same rules: do NOT run git, do NOT edit gunlock/src, tests/,
scripts/, src/; do NOT run `check_ea.py accept`. Drafts go to
`gunlock/work/drafts/codex/gl_ADDR.c`. You MAY run any python3/shell you
need (including `python3 -c`).

The routines you get have no (or too few) captured calls, because the save
states never reach them (enemy types of later rounds, bosses, spawners).
You make captures yourself, then translate until BIT-EXACT.

## Capturing

- Gameplay capture: `python3 gunlock/work/tools/cap.py ADDR [N=30] [MAXF=1500] [STATES="..."]`
- Injected capture (synthetic calls, ~10 s):
  `python3 gunlock/work/tools/inj.py ADDR STATE HOOK [N=20] [MAXF=200] [F3_INJECT_STACK=..] [F3_INJECT_REGS=..] [F3_POKE32=..] [F3_POKE8=..]`
  At hook PC HOOK (reached every frame) ADDR is called once per frame with
  the game's registers there; you override registers/stack args.
  Find hooks by looking at callers (a routine reached every frame, e.g.
  the object runner that calls ADDR's siblings).
- Captures replace gunlock/work/ram/fn_ADDR_*; check with
  `python3 gunlock/work/tools/chk.py listing ADDR` / `check ADDR draft`.
- Work RAM: A5 = 0x408000. Find the caller (search the ROM
  gunlock/work/maincpu.bin for jsr/bsr/pointer tables to ADDR) to learn what
  arguments it really gets, and use realistic ones (e.g. a live enemy slot):
  pass several values with "|" so different branches run.
- A capture is only accepted if a do-nothing function would fail it
  ("weak capture"); choose inputs so the routine does real work, and cover
  its main branches (more pairs, several arg sets). A routine whose inputs
  make it crash or never return: skip it.
- Skip routines using Line-A opcodes ($Axxx), input ports 0x4A0000, or waits
  for VBlank (see AGENT_BRIEF.md).
- Callees: only call functions declared in gunlock/src/gl_auto.h. Untranslated
  callee in a reached path: translate it too inside your draft as a static
  function with its own `/* ROM 0xSUB: */` header, or `return -1` there.

## Report

For each ADDR, one line: `ADDR RESULT-line | recipe (inj.py/cap.py args used)`.
Also keep every successful recipe (inj.py logs it to gunlock/work/inj_recipes.tsv).

## Inline-string print helper 0x001D58

`jsr $1d58` is followed by string DATA (not code): 1D58 writes the bytes at its
return address to (A0), A0 += 0x80 per char, then returns past the string
(word-aligned). The listing stops at such a jsr; dump the string bytes from
gunlock/work/maincpu.bin and continue disassembling after it. Routines like
00514A (text screens) are hit by the survey (state P_play2500, frame ~957, with
F3_INPUT=fire) yet cap.py gives pairs=0: try `F3_INPUT=fire` and a larger MAXF,
or an injected capture.
