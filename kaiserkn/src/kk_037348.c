/* ROM 0x037348: AI handlers 0x037348-0x03735F (targets of the weight table 0x03723C), ending in 0x0367D6 */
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

int Kk_037348(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03735Eu: goto L_03735E;
    default: goto L_037348;
    }

L_037348:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x037348 tst.l d6; 0x03734A bpl.w $367d6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03734E clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x037352 move.b #$ff, $67(a2) */
    push_long(m, r, 0x03735Eu);                                        /* 0x037358 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03735E:
    goto L_037348;                                                     /* 0x03735E bra.b $37348 */
}
