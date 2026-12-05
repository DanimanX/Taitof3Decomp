/* ROM 0x09B9E8: task-chunk tail after a Line-A $A01F service: discard the
 * four long-word arguments (0x10 bytes), push the suspend count 1 and yield
 * through Line-A $A010.
 *
 *   09B9E8  adda.w #$10,SP
 *   09B9EC  move.w #$1,-(a7)
 *   09B9F0  dc.w $A010      <- capture exit (post SP = entry+0x10-2)
 *
 * After the yield resumes at 0x09B9F4 the ROM does `addq.l #2,SP`,
 * `movem.l (a7)+,{D0 D1 D2 A0}` and `rts`; that half needs a VBlank and no
 * capture reaches it (0x09B9FE onwards is data). */
#include "bb_auto.h"

int Bb_09B9E8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                          /* 0x09B9E8 adda.w #$10,SP */
    push_word(m, r, 1u);                       /* 0x09B9EC move.w #$1,-(a7) */
    /* 0x09B9F0 dc.w $A010: task yield; capture exit. */
    return 0;
}
