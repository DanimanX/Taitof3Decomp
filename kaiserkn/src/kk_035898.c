/* ROM 0x035898: AI handlers 0x035898-0x0358B5 (reached by call 0x035898), ending in 0x0358B6, 0x0358E2 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_035898(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0358A8u: goto L_0358A8;
    default: goto L_035898;
    }

L_035898:
    push_long(m, r, 0x03589Eu);                                        /* 0x035898 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03589E clr.w $58(a2) */
    push_long(m, r, 0x0358A8u);                                        /* 0x0358A2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0358A8:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) < 0x1C) return leave(r, 0x0358B6u); /* 0x0358A8 cmpi.w #$1c, $62(a3); 0x0358AE blt.w $358b6 */
    return leave(r, 0x0358E2u);                                        /* 0x0358B2 bra.w $358e2 */
}
