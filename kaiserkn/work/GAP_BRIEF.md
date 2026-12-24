# GAP brief: translate the missing PATHS of kaiserkn routines

Kaiser Knuckle (Taito F3, 68020) → C, bit-exact against MAME captures. Every routine has C already,
but many paths are stubs (`return -1`, "no capture reaches it yet, not counted"), because no capture
ran them. Your job: capture those paths in MAME, translate them, install. MAME is the only oracle:
**a path counts only when a passing capture executes it.** `gap.py` enforces this with gcov.

Read first: kaiserkn/work/AGENT_BRIEF.md (C conventions; its rules on where to write and what not to
run are replaced by this file) and kaiserkn/work/CAPTURE_BRIEF.md (states, TRAMOS = task bodies).

**Goal: 100% VALIDATED.** Pending list: kaiserkn/work/exec_gaps.tsv (ADDR, missing bytes, span, own file, bytes translated
but never run by a capture), refreshed about every 20 min. Two kinds of gap, both shown by `gap.py show`:
"untranslated", and "translated, never captured": the C exists but nothing has proved it. For the second kind add captures that
run it (fix the C if it turns out wrong), then `gap.py accept FUNC <copy of the file>`; if the C runs but its address is only in the
file header or in a comment that is not next to the code, put the address on the line that does the work.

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
- Only `gap.py check` tests without installing. `safe`, `fix` and `accept` all INSTALL the draft when it passes.
- `line_cov.py` counts the lines behind a call that always yields apart ("unreachable: callee always yields", from `always_yield.tsv`): do not try to
  capture them, and do not take them out of the C.
- Task scripts: HOOK 000276, P_play2500, `MODE=seg EXIT=000A86 F3_NOIRQ=1 F3_INJECT_REGS=PC=<all resume points>`: ~22 pairs in 7 s.
- Branches on flags left by a callee: capture with F3_SRCOL=1 (r->sr = real SR at the start).
- Cutscene script vars: 41670E (FFFFFFFF = text ended, D0=FFFF; else 41670E=00060000,416712=0,416720=ptr to the byte 05C6D8 returns:
  6002E=F0, 60091=40, 6000E=00), 4167C2 bits 4/5/6 = wait loops (44 = skip/exit), sprite slots 4165A6+16*n.
- `Kk_064248` yields inside itself: push the return address, r->pc = 0x64248, return its result; the next insn is a resume point.
- C generator for straight script code: kaiserkn/work/drafts/gaps/tsk_gen.py START END FUNC [statics].
- CPU-AI task routines (029C00-03BFFF), automatic: kaiserkn/work/drafts/gaps/aigen/drive.py (`AIGEN_CFG=mycfg drive.py all ADDR,..`; copy
  cfg.py's form into your own aigen/mycfg.py). gen.py writes the C from the disassembly, sim.c fuzzes it to find a few inputs that reach
  every instruction and branch side, drive.py captures them in MAME, checks and accepts. MAME stays the oracle: a wrong C still fails.
  - Capture form: HOOK 000276, P_play2500, `MODE=seg F3_NOIRQ=1 F3_COND=a5==1` (blocks natural entries), EXIT = 000A86,000276 + the outside
    jump targets; INJECT_REGS sets PC (entry or the PC after each jsr that yields), D0-D7, A0-A6, SP and SR (use SR=0/4, never 07xx: the
    mask would stay raised and the capture stops at 1 pair). Synthetic A2/A3/A5/sub-objects/stack go in free RAM with F3_POKE32: 411500-413000,
    418000-41A000, 41A600-41AD00, 41B700-41E700, 41E800-41F800. RNG seed = (A5-0x1E40).w, difficulty (A5+13BC), so a fake A5 fixes the dice.
  - C form: `switch (r->pc)` on the resume PCs, every callee called with r->pc = its address, stop when r->pc == 0x000A86 afterwards,
    rts sets r->pc to the popped address. After a wait helper Z means D0 == 0 (they all end in moveq #0/#-1).
  - `lea table(pc),a0 ... sub.w (a0,d1.w),d0 ... jmp (a0)`: table of 7 entries x 0x24 bytes (16 weights.w + handler.l) = DATA.
  - Installed shared helpers: 02A8A2 (yield + refresh D2/D3/D6/D7), 02A902, 02A96A, 02A9E0, 02AA22, 02AA3C, 02AA50, 02AAB8, 02AB66, 02ABB0, 02ED28.
- CPU AI / object code (any straight routine): kaiserkn/work/drafts/gaps/cpuai/. `batch.sh all FUNC` = C draft from the ROM (gen.py) + capture inputs
  found with a ROM interpreter that covers every instruction and both sides of each branch (pick.py) + gap.py cap + check; `go.sh FUNC..` also accepts.
  conf.py: `entries` (extra entry points of the span), `also`/`hi`/`stop` (address ranges), `deep` = calls followed up to `jsr $A86` (else the segment
  ends at the callee entry), `hyb` = keep the old C for the normal entry and add only the new resume points, `data` = proven tables, `mode`.
  Always fall back to `gap.py check`: MAME decides, not the interpreter.
- Synthetic fighters that worked (free RAM): A5 = 41A300+20*k (needs -1E40 PRNG seed, +13A6, +13BC, +13BE, +1398, +139A, +3161), A2 = 41B800+180*k,
  A3 = 41BE00+100*k, projectiles (A3+2C/+30) at 41C600+40*k, script stack (A2+120/+122) = 41D300. PRNG 0x001FFA is invertible: poke the seed that gives 0.
- After a call that yields: start with PC=<return address>, D0 and SR set (SR=0/4/8 = plus/zero/minus, user mode) and F3_SRCOL=1. EXIT may list
  000276 to catch an `rts`, or a callee entry (push the return address, r->pc = callee, return 0).
- Weight tables of the AI: 16 words + jump target (0x24 bytes per entry), last entry all 0x00FF. Capstone omits the scale of `(d8,PC,Dn)` and is 2 bytes
  off for `movem (d8,PC,Dn)`.

## Small gaps (< 40 bytes)

Many 2-8 byte gaps are instructions the C already models but whose address comment is missing (an `rts`, a `nop`, a
`movem` restore, a `bra`). For each one read the instruction and the C: if a line really does its work, add the address
to that line's comment (gap.py still requires that a capture executes that line). If nothing models it, or it is a
missing branch, translate and capture it like any other gap. Never put an address on a line that does something else.
- Kk_0066DE protocol (fixed 06:45, stable): with r->pc = 0x0066DE (or 0x00690A to resume) it runs as a task: pushes and returns 0 with
  r->pc = 0xA86 at the yield. With any other r->pc it returns -1 at 0x006902 BEFORE the two pushes (older callers do them). Do not change it.
- A shared routine keeps its contract with the installed callers; `accept` tests all (transitive) callers against your draft before installing (seconds, outside the lock).
- "Dead" code (a test whose result is fixed in this ROM, code nobody jumps to) is still validated: inject in mid-routine with
  F3_INJECT_REGS=PC=<insn after the impossible test>,Dn=... and let the C resume there through r->pc. Only leave a stub when MAME itself cannot
  run it to a stable exit. Say in a comment that the game never gets there.
- 0xXXXXXXXX (8 digits) literals no longer count as addresses: write 6-digit addresses in the comments.
## Code outside Ghidra's functions (found 2026-12-22 12:20)
Ghidra ended many functions right after a `jsr` it took for no-return ($A86, $B56, $CD2, $CFE...), so real code was in no function
and was not measured. kaiserkn/work/extra_code.tsv (START, span) lists it; exec_gaps.tsv and `gap.py show START` now include it.
- It is usually the continuation of the routine just before (after the yield) or a branch target of it. Prefer extending the parent's C
  file: `gap.py accept PARENT draft` counts the gain wherever the address is. If it is entered on its own, a new kk_START.c is fine.
- The list was made by following branches statically: if a run is really data (inline string after a call that prints it, table),
  mark it DATA with the reading instruction. If you find more real code in no list (jump-table targets), report the addresses.
- Static reading, to be re-checked: probably DATA, not code: 0208F8 (lea at 020896), 020B26 (lea at 020AD6; from 020B56 read by 020B8E/020BA2), 0275A0 (02766C),
  028202 (02818E), 028326 (0283CE), 0288E0 (lea at 026610, 026C08, 026C16, 029308). The DATA mark goes in the C file of the reading routine.
## Second batch of unlisted code (12:40): jump-table targets
outside.py now follows word jump tables, AI weight tables and pointer tables: about 77 KB more real code, in extra_code.tsv; one list per worker in
kaiserkn/work/night/lists/. Mostly fighter move handlers (`move.w T(pc,d0.w),d0 ; jmp T(pc,d0.w)`) and AI handlers.
- Generators: move handlers = kaiserkn/work/drafts/gaps/sg_mv.py `all FUNC..` (or mv_auto.py; copy settings into your own folder first); AI = drafts/gaps/cpuai/.
- A row is a run of contiguous code, not always one routine: it may hold several handlers. A handler reached by `jmp T(pc,d0.w)` can be its own kk_ADDR.c
  (task style: r->pc in, r->pc out), with the shared exits as EXIT addresses.
- If part of a row is data, mark it DATA with the reading instruction.
## Third batch (13:55): code found by its calls
Lists kaiserkn/work/night/lists/N*.tsv: code behind inline strings and code that nothing known reaches but that calls known routines (test menus, unused screens).
It is a static finding: the first bytes of a row may be the tail of a table (then mark them DATA, or tell me if nothing reads them). Nothing calls some of it:
capture it by injecting PC at its start, and say so in a comment.
- /tmp is a small RAM disk that has filled up (odd compile or capture failures): use kaiserkn/work/drafts/gaps/ or build/tmp (TMPDIR=$PWD/build/tmp), and delete
  only temporary files you created yourself.

## Fourth batch (22:55): islands, code that no list had (about 7.3 KB)
Found by two independent methods: kaiserkn/work/tools/islands.py (classifies every unlisted ROM word as code or data) and W1-3's scan.
- Rows of a few bytes are usually a tail that branches of a known routine reach (`moveq #-1,d0 ; rts`), or the head of a row whose first word was an
  operand: extend the existing C, or add the missing address comment if the line is already there.
- `lea X(pc),a1 ; jsr $8676(pc) ; rts` is followed by data (menu item records), not by code.
- 070000: small map readers `add.w d1,d1 ... rts` are entries of the jump tables at 06FF50, 0700E6 and 070280: capture them through the dispatcher.
- If a row turns out to be data, do not translate it: report it with the instruction that reads it.
- tools: left.py -l (open rows), overlap.py (instructions that overlap = a false start), outside.py, islands.py.

## Fifth batch (23-12 04:10): addresses that only a header comment claimed
exec_cov.py no longer credits comments outside a function body. Each row of night/lists/H*.tsv is one of these:
- a) the body does the work but its lines carry no address: add the 0xADDR comments on the lines that really do each instruction (one line per
  branch target: never a range 0xA..0xB that covers code on another path);
- b) the body gives up (`return -1`) or skips it: translate it, capture it in MAME, accept.
Never add an address to a line that does not do that instruction. For a) the captures must run that line, as gap.py accept checks.

## Sixth batch (23-12 04:30): claimed by a comment, but the ROM never runs it in any registered capture
`python3 kaiserkn/work/tools/rom_cov.py` (2.5 min; output in build/rom_cov) runs the ROM itself in an emulator from each capture's start state. The rows of
night/lists/R0.tsv and R3.tsv are instructions that the C claims on an executed line, while no capture makes the ROM run them. Causes: a range
`0xA..0xB` in one comment that covers code on another path, a comment on the wrong line, or a C that takes another way than the ROM.
For each run: read the ROM and the C; make a MAME capture that really goes there (inject if the game cannot get there, with a comment); if the C is
wrong or missing, fix it (`gap.py fix`, or accept). A new capture whose C is already right adds no bytes: `gap.py accept` refuses it, so in
that case split the comment so that each branch has its own line and address, and use `gap.py fix` only when the old C fails. If neither
installs, leave the capture, and list it as "capture only: FUNC TAG" in the report; the orchestrator registers those.

## Machine load (24-12 00:20)
8 cores, load 40: everybody slows everybody. Start every bulk run (long runs, sweeps, fuzzing, closure runs) with `nice -n 15`, and at most 3 of them
at a time per worker. Captures, gap.py and the full test stay at normal priority.

## Seventh batch (24-12 19:55): open LINES (1243 left), after 1082 private copies became calls of the shared routine
All instructions are validated; what is open now is C lines that no passing capture has run. Lists night/lists/L1..L5.tsv
(FILE, FUNCTION, kind, dead, open lines, line numbers; line numbers as of 24-12 19:50). For each line, in this order:
1. A private copy of a routine that has a shared `Kk_`: call the shared one (drafts/gaps/z4/dd.py OUT ADDR; its SKIP reasons say what needs a hand).
   A copy can differ only in setting r->pc at its rts (04ED00/04F0A0): that is a convention, keep it right for both kinds of capture.
2. Automatic search: `nice -n 15 python3 kaiserkn/work/drafts/gaps/mg/lf/lf.py FILE.. +st -s 25` finds inputs that reach open lines and compares them with
   the ROM in an emulator; then `python3 kaiserkn/work/drafts/gaps/mg/lf/capl.py FILE..` captures them in MAME and registers what passes.
   Results: build/mglf/FILE.out (P = equal, D = C differs from the ROM = a possible real bug, U = only reached with a failure), lf/cap/FILE.txt.
   Never pass `-mk`: it rebuilds an archive that all workers share.
3. By hand: read the ROM, choose inputs, `gap.py cap`, then `gap.py register FUNC TAG` (or `fix` when the C is wrong).
4. Lines that cannot run (a condition the ROM's own code excludes): a comment `not counted: <reason>` just above, with the evidence, by `gap.py safe`.
   Only with a proof from the ROM (value ranges, callers, tables). "I could not reach it" is no proof: report it as open.
   C code that does no ROM instruction and cannot run may be removed instead.
Files are private to the worker whose list names them. No git, no full test, no line_cov.py / exec_cov.py: the orchestrator runs them.
