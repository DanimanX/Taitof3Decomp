# GAP brief: run EVERY instruction of pbobble3 in a passing MAME capture

Puzzle Bobble 3 (Taito F3, 68020) -> C, bit-exact against MAME. Every routine has C already, but some instructions are
untranslated, or translated and never run by a capture. Goal: 100%. **An instruction counts only when a passing capture
executes the C line that carries its address** (`gap.py check` proves it with gcov). MAME is the only oracle.

Read first: pbobble3/work/AGENT_BRIEF.md (C conventions, allowed commands) and CAPTURE_BRIEF.md (states, TRAMOS). Where they
differ from this file, this file wins. Use ONLY gap.py to capture and check here (not cap.py, inj.py, seg.py cap).

## Loop for each routine FUNC

1. `python3 pbobble3/work/tools/gap.py show ADDR`: missing ranges, C file(s), captures. If ADDR has no file of its own, the C
   is in the file `show` names; FUNC is then that file's Pb_XXXXXX.
2. `python3 pbobble3/work/tools/pcrel.py ADDR SIZE_HEX`: find which registers / RAM select each missing path, and the exits.
3. `python3 pbobble3/work/tools/gap.py cap FUNC TAG STATE HOOK|- [MODE=full|seg] [EXIT=ret|PC,PC] [N=12] [MAXF=300] [F3_..]`
   - TAG = short lowercase name, one per capture. HOOK 0803CC in P_play2500 runs every frame (supervisor mode); "-" = natural entry.
   - F3_INJECT_REGS=`A2=4131CC|4133CC,D0=1|2` (values cycle per pair), F3_POKE8 / F3_POKE32 (`addr=val,...`), F3_POKESETS (one
     line of pokes per call), F3_INJECT_STACK, F3_NOIRQ=1 (long routines), F3_SRCOL=1 (real SR at the start).
     The header of scripts/lua/capture_fn.lua lists all options. Recipes that worked: pbobble3/work/capture_recipes.tsv, gap_recipes.tsv.
   - MODE=full: normal routine that returns with rts. MODE=seg: the C sets r->pc to the exit PC (task bodies, `trap #$5`, explicit exits).
   - Build synthetic objects in free RAM with pokes. One capture can run many branches: cycle the values. N between 4 and 16.
4. Copy pbobble3/src/pb_FUNC.c to your drafts folder, translate what is missing, one address comment per instruction (`0xA..0xB`
   only for a straight run done by that line). Remove a "not counted" mark only from lines a capture now runs.
5. `python3 pbobble3/work/tools/gap.py check FUNC <folder>/pb_FUNC.c` until `RESULT FUNC: OK, +N bytes`. Leave the draft there: the
   orchestrator installs it. Partial progress is welcome, but read again what `show` lists: the aim is zero open instructions.

## Code the game never reaches (dead code, impossible tests)

It still counts and can be validated: MAME runs whatever you inject.
- Dead routine: inject it like any other, with realistic registers.
- Branch behind an impossible test: inject in MID-ROUTINE with MODE=seg and F3_INJECT_REGS=`PC=0xADDR|0xADDR2,Dn=..`, EXIT = the PC where it
  ends, and let the C start there: `switch (r->pc) { case 0xADDR: goto L_ADDR; default: break; }` at the top. The default MUST stay
  the normal entry, because installed callers do not set r->pc. Say in a comment that the game never gets there.
- Endless loop / reset / illegal jump: EXIT = the address of that last instruction or of its target; the C sets r->pc to it and returns 0.
- Once captured, drop `UNVERIFIED (...)` from the header but keep `/* ROM 0xFUNC: ...`.

## Very small gaps

Often the C already does the work but the line has no address (an `rts`, `nop`, `bra`, a `movem` restore). Read the instruction and
the C: if that line really does it, add the 0xADDR to that line's comment. The line must be inside the function body and executed.

## Honesty rules (drafts are reviewed)

- Never put an address on a line that does not do that instruction. Never reword a mark to gain bytes. No fake ranges.
- Never tune the C to captured values. If C and MAME differ, one of your assumptions is wrong.
- `/* DATA 0xSTART-0xEND: evidence */` only for proven data (name the instruction that reads it).
- If a call to an already accepted callee is wrong, say which file, line and ROM address.
- About 6 capture tries per path, then go on; explain in the report what stops it, with addresses.
- No git, no rm, do not touch pbobble3/src, tests or other routines' captures. Never kill processes. Other agents run in parallel.

Report, short: per routine the RESULT line, what is still open and why.
