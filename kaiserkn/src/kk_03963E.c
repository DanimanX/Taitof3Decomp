/* ROM 0x03963E: AI projectile-response setup; compute thresholds D4.w/D5.w from Kk_02ADD8 (+0x10 if A3+0x56 == 0xA) and exit to 0x038EBA when neither projectile slot has bit 7 set. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03963E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0396F4u: goto L_0396F4;   /* entry: handler in the weight table 0x0394CC */
    case 0x039684u: goto L_039684;
    case 0x0396AEu: goto L_0396AE;
    case 0x0396C0u: goto L_0396C0;
    case 0x0396CCu: goto L_0396CC;
    case 0x0396D2u: goto L_0396D2;
    case 0x0396F0u: goto L_0396F0;
    case 0x039736u: goto L_039736;
    case 0x03975Eu: goto L_03975E;
    default: goto L_03963E;
    }

L_03963E:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_0396F4;               /* 0x03963E cmpi.w #$a, $56(a3); 0x039644 beq.w $396f4 */
    push_long(m, r, 0x03964Eu);                                        /* 0x039648 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03964E move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x039650 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x039652 subq.w #$4, d5 */
L_039654:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x039654 tst.b ([$2c, a3], $1); 0x03965C bmi.b $3966a */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x038EBAu); /* 0x03965E tst.b ([$30, a3], $1); 0x039666 bpl.w $38eba */
    }
    push_long(m, r, 0x039670u);                                        /* 0x03966A jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x03960Au); /* 0x039670 cmp.w d5, d0; 0x039672 ble.b $3960a */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_039686;           /* 0x039674 cmp.w d4, d0; 0x039676 ble.b $39686 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x039678 move.w #$1, $58(a2) */
    push_long(m, r, 0x039684u);                                        /* 0x03967E jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_039684:
    goto L_039654;                                                     /* 0x039684 bra.b $39654 */
L_039686:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_0396C4;               /* 0x039686 cmpi.w #$a, $56(a3); 0x03968C beq.b $396c4 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x03968E move.b #$fd, $67(a2) */
    r->d[0] = 0x24u;                                                   /* 0x039694 moveq #$24, d0 */
    r->d[0] = r->d[0] | 0x40000u;                                      /* 0x039696 ori.l #$40000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03969C move.l #$900030, d1 */
    r->d[4] = 0x800050u;                                               /* 0x0396A2 move.l #$800050, d4 */
    push_long(m, r, 0x0396AEu);                                        /* 0x0396A8 jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_0396AE:
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x038EBAu);         /* 0x0396AE cmpi.w #$40, d2; 0x0396B2 bhi.w $38eba */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x0396B6 move.w #$2e, d0 */
    push_long(m, r, 0x0396C0u);                                        /* 0x0396BA jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0396C0:
    return leave(r, 0x038EBAu);                                        /* 0x0396C0 bra.w $38eba */
L_0396C4:
    r->d[0] = 4u;                                                      /* 0x0396C4 moveq #$4, d0 */
    push_long(m, r, 0x0396CCu);                                        /* 0x0396C6 jsr $2aa22.l */
    return leave(r, 0x02AA22u);
L_0396CC:
    push_long(m, r, 0x0396D2u);                                        /* 0x0396CC jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0396D2:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x038EBAu);             /* 0x0396D2 tst.l d7; 0x0396D4 bpl.w $38eba */
    if (rd16(m, r->a[3] + 0x5Cu) != 9u) {                              /* 0x0396D8 cmpi.w #$9, $5c(a3); 0x0396DE beq.b $396e6 */
        if ((uint16_t)r->d[2] > 0x70u) goto L_0396CC;                  /* 0x0396E0 cmpi.w #$70, d2; 0x0396E4 bhi.b $396cc */
    }
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x0396E6 move.w #$23, d0 */
    push_long(m, r, 0x0396F0u);                                        /* 0x0396EA jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_0396F0:
    return leave(r, 0x038EBAu);                                        /* 0x0396F0 bra.w $38eba */
L_0396F4:
    push_long(m, r, 0x0396FAu);                                        /* 0x0396F4 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x0396FA move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x10u));          /* 0x0396FC addi.w #$10, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x039700 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x039702 subq.w #$4, d5 */
L_039704:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x039704 tst.b ([$2c, a3], $1); 0x03970C bmi.b $3971a */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x038EBAu); /* 0x03970E tst.b ([$30, a3], $1); 0x039716 bpl.w $38eba */
    }
    push_long(m, r, 0x039720u);                                        /* 0x03971A jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x03960Au); /* 0x039720 cmp.w d5, d0; 0x039722 ble.w $3960a */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_039738;           /* 0x039726 cmp.w d4, d0; 0x039728 ble.b $39738 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03972A move.w #$1, $58(a2) */
    push_long(m, r, 0x039736u);                                        /* 0x039730 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_039736:
    goto L_039704;                                                     /* 0x039736 bra.b $39704 */
L_039738:
    push_long(m, r, 0x03973Cu);                                        /* 0x039738 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x03973C andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x039742 addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x039746 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03974C move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x039752 move.l #$900050, d4 */
    push_long(m, r, 0x03975Eu);                                        /* 0x039758 jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_03975E:
    return leave(r, 0x038EBAu);                                        /* 0x03975E bra.w $38eba */
}
