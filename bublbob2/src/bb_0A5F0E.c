/* ROM 0x0A5F0E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0A5F0E: head of the one-frame yield loop used by 8 `bsr` callers:
 * push the frame count 1 and yield through Line-A $A010. The resume point
 * 0x0A5F16 (addq.l #2,a7 ; dbra d6 ; rts) is translated in bb_0A5F16.c.
 *
 *   0A5F0E 3F3C 0001   move.w #$1,-(a7)
 *   0A5F12 A010        dc.w $a010            (yield one frame)
 *   0A5F14 4E71        nop
 *   0A5F16 548F        addq.l #$2,a7         (resume: bb_0A5F16.c)
 *
 * Capture: F3_INJECT=0A5F0E F3_INJECT_AT=01B6E0 F3_EXIT=0A5F12 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: post at the $A010 opcode. */
#include "bb_auto.h"

int Bb_0A5F0E(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0001u);                  /* 0x0A5F0E move.w #$1,-(a7) */
    r->pc = 0x000A5F12u;                       /* 0x0A5F12 dc.w $a010: yield (post PC) */
    return 0;
}
