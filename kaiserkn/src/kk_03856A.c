/* ROM 0x03856A: AI handlers 0x03856A-0x038641 (targets of the jump table 0x038304), ending in 0x037B98 */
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

/* ROM 0x02AAB8 up to its first yield: save D0.w/D1/D4 and start the action in D0's high word. */
static int s_02AAB8(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                          /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                          /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02AABE swap d0 */
    push_long(m, r, 0x02AAC4u);                                        /* 0x02AAC0 jsr $2aa22(pc) */
    return s_02AA22(m, r);
}

int Kk_03856A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0385D2u: goto L_0385D2;   /* other entry of this span */
    case 0x038604u: goto L_038604;   /* other entry of this span */
    case 0x0385A6u: goto L_0385A6;
    case 0x0385CEu: goto L_0385CE;
    case 0x038600u: goto L_038600;
    case 0x038614u: goto L_038614;
    case 0x038622u: goto L_038622;
    case 0x038634u: goto L_038634;
    case 0x038640u: goto L_038640;
    default: goto L_03856A;
    }

L_03856A:
    push_long(m, r, 0x038570u);                                        /* 0x03856A jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x038570 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x1Cu));          /* 0x038572 addi.w #$1c, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x038576 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x038578 subq.w #$4, d5 */
L_03857A:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x03857A tst.b ([$2c, a3], $1); 0x038582 bmi.b $38590 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x037B98u); /* 0x038584 tst.b ([$30, a3], $1); 0x03858C bpl.w $37b98 */
    }
    push_long(m, r, 0x038596u);                                        /* 0x038590 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x038464u); /* 0x038596 cmp.w d5, d0; 0x038598 ble.w $38464 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_0385A8;           /* 0x03859C cmp.w d4, d0; 0x03859E ble.b $385a8 */
    push_long(m, r, 0x0385A6u);                                        /* 0x0385A0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0385A6:
    goto L_03857A;                                                     /* 0x0385A6 bra.b $3857a */
L_0385A8:
    push_long(m, r, 0x0385ACu);                                        /* 0x0385A8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x0385AC andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x0385B2 addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x0385B6 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x0385BC move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x0385C2 move.l #$900050, d4 */
    push_long(m, r, 0x0385CEu);                                        /* 0x0385C8 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_0385CE:
    return leave(r, 0x037B98u);                                        /* 0x0385CE bra.w $37b98 */
L_0385D2:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x0385D2 tst.b ([$2c, a3], $1); 0x0385DA bmi.b $385e8 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x037B98u); /* 0x0385DC tst.b ([$30, a3], $1); 0x0385E4 bpl.w $37b98 */
    }
    push_long(m, r, 0x0385EEu);                                        /* 0x0385E8 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] <= 0xA8u) return leave(r, 0x038496u);        /* 0x0385EE cmpi.w #$a8, d0; 0x0385F2 bls.w $38496 */
    r->d[0] = set_word(r->d[0], 0x3Fu);                                /* 0x0385F6 move.w #$3f, d0 */
    push_long(m, r, 0x038600u);                                        /* 0x0385FA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038600:
    return leave(r, 0x037B98u);                                        /* 0x038600 bra.w $37b98 */
L_038604:
    push_long(m, r, 0x038608u);                                        /* 0x038604 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x038608 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x03860C addq.w #$4, d0 */
    push_long(m, r, 0x038614u);                                        /* 0x03860E jsr $2aa22.l */
    return s_02AA22(m, r);
L_038614:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x50) goto L_03862A;         /* 0x038614 cmpi.w #$50, $8(a2); 0x03861A bge.b $3862a */
    push_long(m, r, 0x038622u);                                        /* 0x03861C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038622:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x037B98u);             /* 0x038622 tst.l d7; 0x038624 bpl.w $37b98 */
    goto L_038614;                                                     /* 0x038628 bra.b $38614 */
L_03862A:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x03862A move.w #$2c, d0 */
    push_long(m, r, 0x038634u);                                        /* 0x03862E jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_038634:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x037B98u);             /* 0x038634 tst.l d7; 0x038636 bpl.w $37b98 */
    push_long(m, r, 0x038640u);                                        /* 0x03863A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038640:
    goto L_038634;                                                     /* 0x038640 bra.b $38634 */
}
