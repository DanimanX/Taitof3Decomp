/* ROM 0x039762: AI handlers 0x039762-0x0397ED (targets of the weight table 0x0394CC), ending in 0x038EBA */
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

int Kk_039762(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0397A0u: goto L_0397A0;   /* other entry of this span */
    case 0x039772u: goto L_039772;
    case 0x039780u: goto L_039780;
    case 0x039792u: goto L_039792;
    case 0x03979Eu: goto L_03979E;
    case 0x0397DEu: goto L_0397DE;
    case 0x0397EAu: goto L_0397EA;
    default: goto L_039762;
    }

L_039762:
    push_long(m, r, 0x039766u);                                        /* 0x039762 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x039766 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x03976A addq.w #$4, d0 */
    push_long(m, r, 0x039772u);                                        /* 0x03976C jsr $2aa22.l */
    return s_02AA22(m, r);
L_039772:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_039788;         /* 0x039772 cmpi.w #$4c, $8(a2); 0x039778 bge.b $39788 */
    push_long(m, r, 0x039780u);                                        /* 0x03977A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039780:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x038EBAu);             /* 0x039780 tst.l d7; 0x039782 bpl.w $38eba */
    goto L_039772;                                                     /* 0x039786 bra.b $39772 */
L_039788:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x039788 move.w #$2c, d0 */
    push_long(m, r, 0x039792u);                                        /* 0x03978C jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_039792:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x038EBAu);             /* 0x039792 tst.l d7; 0x039794 bpl.w $38eba */
    push_long(m, r, 0x03979Eu);                                        /* 0x039798 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03979E:
    goto L_039792;                                                     /* 0x03979E bra.b $39792 */
L_0397A0:
    push_long(m, r, 0x0397A6u);                                        /* 0x0397A0 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x0397A6 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x10u));          /* 0x0397A8 addi.w #$10, d4 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x0397AC tst.b ([$2c, a3], $1); 0x0397B4 bmi.b $397c2 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x038EBAu); /* 0x0397B6 tst.b ([$30, a3], $1); 0x0397BE bpl.w $38eba */
    }
L_0397C2:
    push_long(m, r, 0x0397C8u);                                        /* 0x0397C2 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] <= (uint16_t)r->d[4]) goto L_0397E0;         /* 0x0397C8 cmp.w d4, d0; 0x0397CA bls.b $397e0 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x0397CC move.w #$1, $58(a2) */
    push_long(m, r, 0x0397D8u);                                        /* 0x0397D2 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0397DEu);                                        /* 0x0397D8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0397DE:
    goto L_0397C2;                                                     /* 0x0397DE bra.b $397c2 */
L_0397E0:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x0397E0 move.w #$2e, d0 */
    push_long(m, r, 0x0397EAu);                                        /* 0x0397E4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0397EA:
    return leave(r, 0x038EBAu);                                        /* 0x0397EA bra.w $38eba */
}
