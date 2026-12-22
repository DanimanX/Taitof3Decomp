/* ROM 0x03592C: set action D0=4 and call 0x02AA22 (stores A2+0x58=4, D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86). */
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

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

int Kk_03592C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035936u: goto L_035936;
    case 0x035940u: goto L_035940;
    case 0x03595Au: goto L_03595A;
    default: goto L_03592C;
    }

L_03592C:
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x03592C move.w #$4, d0 */
    push_long(m, r, 0x035936u);                                        /* 0x035930 jsr $2aa22.l */
    return s_02AA22(m, r);
L_035936:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x035936 beq.w $337c8 */
L_03593A:
    push_long(m, r, 0x035940u);                                        /* 0x03593A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035940:
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x44) {                       /* 0x035940 cmpi.w #$44, $8(a2); 0x035946 bge.b $35950 */
        if ((int32_t)r->d[7] >= 0) return leave(r, 0x0337C8u);         /* 0x035948 tst.l d7; 0x03594A bpl.w $337c8 */
        goto L_03593A;                                                 /* 0x03594E bra.b $3593a */
    }
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x035950 move.w #$2c, d0 */
    push_long(m, r, 0x03595Au);                                        /* 0x035954 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03595A:
    return leave(r, 0x0337C8u);                                        /* 0x03595A bra.w $337c8 */
}
