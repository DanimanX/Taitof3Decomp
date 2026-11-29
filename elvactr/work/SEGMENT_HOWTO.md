# Segment captures for multi-frame elvactr routines

These routines do not return within one frame: they call kernel waits (TRAP #5 or
callees that yield) and resume frames later, so a whole-call capture always crosses
frames and test_fn skips it. Test them segment by segment, as dariusg did:

1. Disassemble ADDR (elvactr/work/drafts/ADDR.prompt.md). List the exit PCs where a
   segment ends: each instruction that yields (trap #5, or the jsr/bsr to a callee that
   yields: look at the callee), plus the routine's final rts ("ret").
2. Find how the routine was captured before: grep ADDR elvactr/work/capture_log*.tsv
   elvactr/work/inject_log*.tsv (state or inj:<hook>) and elvactr/work/recipes/ADDR.env.
3. Capture entry -> first exit reached (header of scripts/lua/capture_fn.lua documents
   every variable):
   env F3_GAME=elvactr F3_FRAMEVAR=400142 F3_GFX=1 F3_SPR=1 F3_DPRAM=1 F3_EXITPC=1 \
       F3_MAXFRAMES=1500 [F3_INJECT=ADDR F3_INJECT_AT=<hook> + recipe vars] \
       scripts/capture_fn.sh ADDR <exit1,exit2,...> 20 elvactr/work/ram/fn_ADDR <state>
   (state = P_play3500, A_attract1000, ...; with injection use the state the recipe/log names).
   Each pair is then entry -> the first exit PC reached, within one frame.
4. The C: int Ea_ADDR(m, r) runs from the entry to the exit it reaches and sets
   r->pc = that exit PC (the yielding instruction's address, not executed), registers
   and SP exactly as at that point. For the final rts path, do the rts (a[7] += 4) and
   set r->pc to the popped return address.
5. Check with segment registers (PC is compared):
   SEG=1 python3 scripts/check_ea.py check ADDR elvactr/work/drafts/ea_ADDR.c
