/* ROM 0x030664: AI projectile defense check; computes range threshold via Kk_02ADD8 into D4/D5 (D5=D0, D4=D0+0x20), exits to 0x02FDDE if neither projectile A3+0x2C nor A3+0x30 is active, otherwise queries Kk_02ACB4 and exits to 0x030632 (D0<=D5), yields via 0x02AA22->0x02A8A2 (D5<D0<=D4), or clears A2+0x58 and yields via 0x02A8A2 (D0>D4). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 gives the frame back to the scheduler: the segment ends at its entry */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    return leave(r, 0x02A8A2u);
}

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

int Kk_030664(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0306A0u: goto L_0306A0;
    case 0x0306AAu: goto L_0306AA;
    case 0x0306B0u: goto L_0306B0;
    case 0x0306CAu: goto L_0306CA;
    case 0x0306DEu: goto L_0306DE;
    default: goto L_030664;
    }

L_030664:
    push_long(m, r, 0x03066Au);                                        /* 0x030664 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03066A move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x20u));          /* 0x03066C addi.w #$20, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);                    /* 0x030670 move.w d0, d5 */
L_030672:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x030672 tst.b ([$2c, a3], $1); 0x03067A bmi.b $30688 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x02FDDEu); /* 0x03067C tst.b ([$30, a3], $1); 0x030684 bpl.w $2fdde */
    }
    push_long(m, r, 0x03068Eu);                                        /* 0x030688 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x030632u); /* 0x03068E cmp.w d5, d0; 0x030690 ble.b $30632 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_0306A2;           /* 0x030692 cmp.w d4, d0; 0x030694 ble.b $306a2 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030696 clr.w $58(a2) */
    push_long(m, r, 0x0306A0u);                                        /* 0x03069A jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0306A0:
    goto L_030672;                                                     /* 0x0306A0 bra.b $30672 */
L_0306A2:
    r->d[0] = 4u;                                                      /* 0x0306A2 moveq #$4, d0 */
    push_long(m, r, 0x0306AAu);                                        /* 0x0306A4 jsr $2aa22.l */
    return s_02AA22(m, r);
L_0306AA:
    push_long(m, r, 0x0306B0u);                                        /* 0x0306AA jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0306B0:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x02FDDEu);             /* 0x0306B0 tst.l d7; 0x0306B2 bpl.w $2fdde */
    if ((int32_t)r->d[6] < 0) goto L_0306CE;                           /* 0x0306B6 tst.l d6; 0x0306B8 bmi.b $306ce */
    if ((uint16_t)r->d[2] > 0x9Eu) goto L_0306AA;                      /* 0x0306BA cmpi.w #$9e, d2; 0x0306BE bhi.b $306aa */
    r->d[0] = set_word(r->d[0], 0x14u);                                /* 0x0306C0 move.w #$14, d0 */
    push_long(m, r, 0x0306CAu);                                        /* 0x0306C4 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_0306CA:
    return leave(r, 0x02FDDEu);                                        /* 0x0306CA bra.w $2fdde */
L_0306CE:
    if ((uint16_t)r->d[2] > 0x7Cu) goto L_0306AA;                      /* 0x0306CE cmpi.w #$7c, d2; 0x0306D2 bhi.b $306aa */
    r->d[0] = set_word(r->d[0], 0x13u);                                /* 0x0306D4 move.w #$13, d0 */
    push_long(m, r, 0x0306DEu);                                        /* 0x0306D8 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_0306DE:
    return leave(r, 0x02FDDEu);                                        /* 0x0306DE bra.w $2fdde */
}
