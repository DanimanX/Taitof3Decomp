/* ROM 0x032652: AI handlers 0x032652-0x03268B (targets of the weight table 0x032504), ending in 0x030FBC, 0x032636 */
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

int Kk_032652(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032676u: goto L_032676;   /* other entry of this span */
    case 0x032674u: goto L_032674;
    default: goto L_032652;
    }

L_032652:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x032652 tst.w ([$2c, a3], $1); 0x03265A bmi.b $32668 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x030FBCu); /* 0x03265C tst.w ([$30, a3], $1); 0x032664 bpl.w $30fbc */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x032668 move.b #$ff, $67(a2) */
    push_long(m, r, 0x032674u);                                        /* 0x03266E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032674:
    goto L_032652;                                                     /* 0x032674 bra.b $32652 */
L_032676:
    push_long(m, r, 0x03267Cu);                                        /* 0x032676 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[1] < 0) return leave(r, 0x032636u);              /* 0x03267C bmi.w $32636 */
    if ((uint16_t)r->d[0] < 0xA0u) return leave(r, 0x030FBCu);         /* 0x032680 cmpi.w #$a0, d0; 0x032684 bcs.w $30fbc */
    return leave(r, 0x032636u);                                        /* 0x032688 bra.w $32636 */
}
