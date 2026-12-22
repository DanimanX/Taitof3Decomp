/* ROM 0x034BC6: AI handlers 0x034BC6-0x034BE9 (targets of the weight table 0x034828), ending in 0x0337C8 */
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

int Kk_034BC6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034BE8u: goto L_034BE8;
    default: goto L_034BC6;
    }

L_034BC6:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x034BC6 tst.w ([$2c, a3], $1); 0x034BCE bmi.b $34bdc */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0337C8u); /* 0x034BD0 tst.w ([$30, a3], $1); 0x034BD8 bpl.w $337c8 */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x034BDC move.b #$ff, $67(a2) */
    push_long(m, r, 0x034BE8u);                                        /* 0x034BE2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034BE8:
    goto L_034BC6;                                                     /* 0x034BE8 bra.b $34bc6 */
}
