# GAP brief: translate the missing PATHS of kaiserkn routines

Kaiser Knuckle (Taito F3, 68020) → C, bit-exact against MAME captures. Every routine has C already,
but many paths are stubs (`return -1`, "no capture reaches it yet, not counted"), because no capture
ran them. Your job: capture those paths in MAME, translate them, install. MAME is the only oracle:
**a path counts only when a passing capture executes it.** `gap.py` enforces this with gcov.

Read first: kaiserkn/work/AGENT_BRIEF.md (C conventions; its rules on where to write and what not to
run are replaced by this file) and kaiserkn/work/CAPTURE_BRIEF.md (states, TRAMOS = task bodies).

## Loop for each routine

1. `python3 kaiserkn/work/tools/gap.py show ADDR`: missing ranges, C file(s), captures.
   If the gap belongs to a routine whose C file has another name, FUNC is that file's Kk_XXXXXX.
2. Disassemble: `python3 kaiserkn/work/tools/pcrel.py ADDR SIZE_HEX`. Work out which inputs (registers, object
   fields, RAM flags) select each missing path. Find the exits (rts, tail jmp, `jsr $A86` yield).
3. Capture: `gap.py cap FUNC TAG STATE HOOK|- [MODE=full|seg] [EXIT=ret|PC,..] [N=12] [MAXF=300] [F3_..]`
   - Header of scripts/lua/capture_fn.lua lists the options. Most useful: F3_INJECT_REGS (e.g.
     `A2=4131CC|4133CC,D0=1|2`: values cycle per pair; `PC=0xxxxx|...` starts in mid-routine),
     F3_POKE8/F3_POKE32 (`addr=val,...`), F3_INJECT_STACK, F3_NOIRQ=1 (long routines), F3_PORTS=1 (0x4A0000 inputs).
   - HOOK 000276 in P_play2500 runs every frame. Past recipes that worked:
     kaiserkn/work/gap_recipes.tsv, kaiserkn/work/capture_recipes.tsv (grep your address and its neighbours).
   - One capture can hit many paths (cycle values). Several TAGs per routine are fine. Keep N small (4-16).
   - Fighter structs P1/P2 are at 0x4131CC / 0x4133CC. Free RAM can be prepared with pokes for synthetic objects.
   - MODE must fit how the C ends: seg = the C sets r->pc to the exit PC (task bodies); full = PC not compared.
4. Copy the current src file to `kaiserkn/work/drafts/gaps/kk_FUNC.c`, replace the stubs by real C, with an
   address comment per instruction (or `0xA..0xB` for a short run handled by that line).
   Keep `(no capture reaches it yet, not counted)` on any line that no capture runs, even if you translated it.
5. `gap.py check FUNC draft.c` until it says OK, then `gap.py accept FUNC draft.c` (it takes the lock itself).
   Partial progress is welcome: accept what is verified, then go on.
6. A missing callee: translate it too as `kaiserkn/work/drafts/gaps/kk_CALLEE.c` with its own gap captures (accept installs
   new files as well). First check kaiserkn/src/kk_auto.h: it may exist already.

## Honesty rules

- Never remove a "not counted" marker, or reword a comment, to gain bytes without translating and capturing.
- Never tune the C to a capture value: translate what the instruction does. If C and MAME differ, one of your assumptions is wrong.
- Inline data (strings after `jsr $22b2`, tables) inside a span: mark `/* DATA 0xSTART-0xEND: evidence */`; only for proven data.
- Really unreachable or impossible (hardware reset, dead code)? Say so in the report, leave the stub. Do not
  spend more than ~6 capture attempts on one path: move on to the next one.
- Look out for bugs in the existing C on paths that captures did not reach; fix them the same way.

## Safety

No git. No `make test-kaiserkn`. Never delete or overwrite fn_/seg_ captures. No rm with wildcards or -r.
Do not edit functions.tsv, not_code.tsv, kk_auto.h, fn_auto.inc or tests/ by hand. Other agents run in parallel on other
routines: only change files of your routines (a shared callee: check that nobody installed it before you).
Never use pkill/killall; stop only your own processes by PID. Do not start background jobs that outlive you.
Put temporary files in kaiserkn/work/drafts/gaps/.

## Report (short)

Per routine: bytes gained, what is left and why. Then general findings that help the next agents (reusable recipes, layouts).

## Findings so far

- Installed C that fails a new capture: `gap.py fix FUNC draft.c` installs a bug fix that adds no bytes.
- Task scripts: HOOK 000276, P_play2500, `MODE=seg EXIT=000A86 F3_NOIRQ=1 F3_INJECT_REGS=PC=<all resume points>`: ~22 pairs in 7 s.
- Branches on flags left by a callee: capture with F3_SRCOL=1 (r->sr = real SR at the start).
- Cutscene script vars: 41670E (FFFFFFFF = text ended, D0=FFFF; else 41670E=00060000,416712=0,416720=ptr to the byte 05C6D8 returns:
  6002E=F0, 60091=40, 6000E=00), 4167C2 bits 4/5/6 = wait loops (44 = skip/exit), sprite slots 4165A6+16*n.
- `Kk_064248` yields inside itself: push the return address, r->pc = 0x64248, return its result; the next insn is a resume point.
- C generator for straight script code: kaiserkn/work/drafts/gaps/tsk_gen.py START END FUNC [statics].

## Small gaps (< 40 bytes)

Many 2-8 byte gaps are instructions the C already models but whose address comment is missing (an `rts`, a `nop`, a
`movem` restore, a `bra`). For each one read the instruction and the C: if a line really does its work, add the address
to that line's comment (gap.py still requires that a capture executes that line). If nothing models it, or it is a
missing branch, translate and capture it like any other gap. Never put an address on a line that does something else.
