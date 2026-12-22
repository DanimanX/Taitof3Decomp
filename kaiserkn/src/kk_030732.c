/* ROM 0x030732: AI handlers 0x030732-0x0307F1 (targets of the weight table 0x0304F4), ending in 0x02FDDE, 0x030632 */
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

int Kk_030732(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030770u: goto L_030770;   /* other entry of this span */
    case 0x03076Cu: goto L_03076C;
    case 0x0307B2u: goto L_0307B2;
    case 0x0307C4u: goto L_0307C4;
    case 0x0307D2u: goto L_0307D2;
    case 0x0307E4u: goto L_0307E4;
    case 0x0307F0u: goto L_0307F0;
    default: goto L_030732;
    }

L_030732:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x030732 tst.b ([$2c, a3], $1); 0x03073A bmi.b $30748 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x02FDDEu); /* 0x03073C tst.b ([$30, a3], $1); 0x030744 bpl.w $2fdde */
    }
    push_long(m, r, 0x03074Eu);                                        /* 0x030748 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA4) return leave(r, 0x030632u);          /* 0x03074E cmpi.w #$a4, d0; 0x030752 ble.w $30632 */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) return leave(r, 0x02FDDEu); /* 0x030756 tst.b ([$2c, a2], $1); 0x03075E bmi.w $2fdde */
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x030762 move.w #$32, d0 */
    push_long(m, r, 0x03076Cu);                                        /* 0x030766 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03076C:
    return leave(r, 0x02FDDEu);                                        /* 0x03076C bra.w $2fdde */
L_030770:
    push_long(m, r, 0x030776u);                                        /* 0x030770 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x030776 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x40u));          /* 0x030778 addi.w #$40, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x03077C move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 0x10u));          /* 0x03077E subi.w #$10, d5 */
L_030782:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x030782 tst.b ([$2c, a3], $1); 0x03078A bmi.b $30798 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x02FDDEu); /* 0x03078C tst.b ([$30, a3], $1); 0x030794 bpl.w $2fdde */
    }
    push_long(m, r, 0x03079Eu);                                        /* 0x030798 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x030632u); /* 0x03079E cmp.w d5, d0; 0x0307A0 ble.w $30632 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_0307B4;           /* 0x0307A4 cmp.w d4, d0; 0x0307A6 ble.b $307b4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0307A8 clr.w $58(a2) */
    push_long(m, r, 0x0307B2u);                                        /* 0x0307AC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0307B2:
    goto L_030782;                                                     /* 0x0307B2 bra.b $30782 */
L_0307B4:
    push_long(m, r, 0x0307B8u);                                        /* 0x0307B4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x0307B8 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x0307BC addq.w #$4, d0 */
    push_long(m, r, 0x0307C4u);                                        /* 0x0307BE jsr $2aa22.l */
    return s_02AA22(m, r);
L_0307C4:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x35) goto L_0307DA;         /* 0x0307C4 cmpi.w #$35, $8(a2); 0x0307CA bge.b $307da */
    push_long(m, r, 0x0307D2u);                                        /* 0x0307CC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0307D2:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x02FDDEu);             /* 0x0307D2 tst.l d7; 0x0307D4 bpl.w $2fdde */
    goto L_0307C4;                                                     /* 0x0307D8 bra.b $307c4 */
L_0307DA:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x0307DA move.w #$2c, d0 */
    push_long(m, r, 0x0307E4u);                                        /* 0x0307DE jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_0307E4:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x02FDDEu);             /* 0x0307E4 tst.l d7; 0x0307E6 bpl.w $2fdde */
    push_long(m, r, 0x0307F0u);                                        /* 0x0307EA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0307F0:
    goto L_0307E4;                                                     /* 0x0307F0 bra.b $307e4 */
}
