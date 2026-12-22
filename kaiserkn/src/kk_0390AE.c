/* ROM 0x0390AE: AI handlers 0x0390AE-0x039251 (targets of the weight table 0x038F18), ending in 0x038EBA, 0x039044 */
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

/* ROM 0x02ABB0: walk forward/backward until |dx| reaches D0.w; up to its first yield. */
static int s_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d2w = (uint16_t)r->d[2];
    if (d2w == d0w) return Kk_02A516(m, r);                            /* 0x02ABB0 cmp.w d0, d2; 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ABB8 / 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                          /* 0x02ABBA / 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, d2w > d0w ? 1u : 2u);                     /* 0x02ABF0 move.w #$1, $58(a2) / 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, d2w > d0w ? 0x02ABFAu : 0x02ABC6u);                /* 0x02ABF6 / 0x02ABC2 jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AC2E: done (D0 = -1) when |D2.w| <= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC2E tst.w d2; 0x02AC32 neg.w d2 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC34 cmp.w d0, d2; 0x02AC36 bls.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC3A bra.w $2abb0 */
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

int Kk_0390AE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039102u: goto L_039102;   /* other entry of this span */
    case 0x039156u: goto L_039156;   /* other entry of this span */
    case 0x039180u: goto L_039180;   /* other entry of this span */
    case 0x0390C6u: goto L_0390C6;
    case 0x0390FEu: goto L_0390FE;
    case 0x03911Au: goto L_03911A;
    case 0x039152u: goto L_039152;
    case 0x03917Cu: goto L_03917C;
    case 0x0391E2u: goto L_0391E2;
    case 0x0391FCu: goto L_0391FC;
    case 0x03921Au: goto L_03921A;
    case 0x039226u: goto L_039226;
    case 0x03923Cu: goto L_03923C;
    case 0x03924Eu: goto L_03924E;
    default: goto L_0390AE;
    }

L_0390AE:
    push_long(m, r, 0x0390B2u);                                        /* 0x0390AE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0390B2 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0390AE;                        /* 0x0390B6 beq.b $390ae */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x0390B8 lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0390BA swap d0 */
    r->d[0] = set_word(r->d[0], 0x78u);                                /* 0x0390BC move.w #$78, d0 */
    push_long(m, r, 0x0390C6u);                                        /* 0x0390C0 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0390C6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x038EBAu);                /* 0x0390C6 beq.w $38eba */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x039044u);              /* 0x0390CA tst.l d6; 0x0390CC bmi.w $39044 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x039044u);    /* 0x0390D0 tst.w $1a(a3); 0x0390D4 bne.w $39044 */
    if (rd16(m, r->a[3] + 0xA6u) != 0u) return leave(r, 0x039044u);    /* 0x0390D8 tst.w $a6(a3); 0x0390DC bne.w $39044 */
    if (rd16(m, r->a[3] + 0x5Cu) != 0u) return leave(r, 0x039044u);    /* 0x0390E0 tst.w $5c(a3); 0x0390E4 bne.w $39044 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x0390E8 move.b #$fb, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0390EC btst.b #$0, $c(a2); 0x0390F2 swap d0 */
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x0390F4 move.w #$17, d0 */
    push_long(m, r, 0x0390FEu);                                        /* 0x0390F8 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0390FE:
    return leave(r, 0x038EBAu);                                        /* 0x0390FE bra.w $38eba */
L_039102:
    push_long(m, r, 0x039106u);                                        /* 0x039102 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039106 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039102;                        /* 0x03910A beq.b $39102 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x03910C lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03910E swap d0 */
    r->d[0] = set_word(r->d[0], 0x78u);                                /* 0x039110 move.w #$78, d0 */
    push_long(m, r, 0x03911Au);                                        /* 0x039114 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03911A:
    if ((r->sr & 4u) != 0u) return leave(r, 0x038EBAu);                /* 0x03911A beq.w $38eba */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x039044u);              /* 0x03911E tst.l d6; 0x039120 bmi.w $39044 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x039044u);    /* 0x039124 tst.w $1a(a3); 0x039128 bne.w $39044 */
    if (rd16(m, r->a[3] + 0xA6u) != 0u) return leave(r, 0x039044u);    /* 0x03912C tst.w $a6(a3); 0x039130 bne.w $39044 */
    if (rd16(m, r->a[3] + 0x5Cu) != 0u) return leave(r, 0x039044u);    /* 0x039134 tst.w $5c(a3); 0x039138 bne.w $39044 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03913C move.b #$fb, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039140 btst.b #$0, $c(a2); 0x039146 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x039148 move.w #$18, d0 */
    push_long(m, r, 0x039152u);                                        /* 0x03914C jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039152:
    return leave(r, 0x038EBAu);                                        /* 0x039152 bra.w $38eba */
L_039156:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x039156 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03915A andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) return leave(r, 0x038EBAu);            /* 0x03915E bne.w $38eba */
    r->d[0] = 0x22u;                                                   /* 0x039162 moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x60000u;                                      /* 0x039164 ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03916A move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x039170 move.l #$740048, d4 */
    push_long(m, r, 0x03917Cu);                                        /* 0x039176 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_03917C:
    return leave(r, 0x038EBAu);                                        /* 0x03917C bra.w $38eba */
L_039180:
    push_long(m, r, 0x039184u);                                        /* 0x039180 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x038EBAu);              /* 0x039184 bmi.w $38eba */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x039188 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_039200;                           /* 0x03918C tst.l d7; 0x03918E bmi.w $39200 */
    if ((int16_t)r->d[2] < 0) return leave(r, 0x038EBAu);              /* 0x039192 tst.w d2; 0x039194 bmi.w $38eba */
    if ((uint16_t)r->d[2] > 0x78u) return leave(r, 0x038EBAu);         /* 0x039198 cmpi.w #$78, d2; 0x03919C bhi.w $38eba */
    push_long(m, r, 0x0391A6u);                                        /* 0x0391A0 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) {                                    /* 0x0391A6 cmpi.w #$a0, d0; 0x0391AA bgt.b $391b2 */
        if ((int16_t)r->d[0] >= 0) return leave(r, 0x038EBAu);         /* 0x0391AC tst.w d0; 0x0391AE bpl.w $38eba */
    }
    if ((int32_t)r->d[6] < 0) goto L_0391E6;                           /* 0x0391B2 tst.l d6; 0x0391B4 bmi.b $391e6 */
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x038EBAu);      /* 0x0391B6 btst.b #$1a, d6; 0x0391BA bne.w $38eba */
    if ((uint16_t)r->d[2] > 0x44u) return leave(r, 0x038EBAu);         /* 0x0391BE cmpi.w #$44, d2; 0x0391C2 bhi.w $38eba */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x0391C6 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0391CA btst.b #$0, $c(a2); 0x0391D0 beq.b $391d6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x0391D2 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0391D6 swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x0391D8 move.w #$8, d0 */
    push_long(m, r, 0x0391E2u);                                        /* 0x0391DC jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0391E2:
    return leave(r, 0x038EBAu);                                        /* 0x0391E2 bra.w $38eba */
L_0391E6:
    push_long(m, r, 0x0391EAu);                                        /* 0x0391E6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0391EA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) return leave(r, 0x038EBAu);           /* 0x0391EE bne.w $38eba */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x0391F2 move.w #$2e, d0 */
    push_long(m, r, 0x0391FCu);                                        /* 0x0391F6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0391FC:
    return leave(r, 0x038EBAu);                                        /* 0x0391FC bra.w $38eba */
L_039200:
    push_long(m, r, 0x039204u);                                        /* 0x039200 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_03922A;                           /* 0x039204 bmi.b $3922a */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_03921C;         /* 0x039206 cmpi.w #$4c, $8(a2); 0x03920C bge.b $3921c */
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x038EBAu);             /* 0x03920E tst.l d7; 0x039210 bpl.w $38eba */
    push_long(m, r, 0x03921Au);                                        /* 0x039214 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03921A:
    goto L_039200;                                                     /* 0x03921A bra.b $39200 */
L_03921C:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x03921C move.w #$2c, d0 */
    push_long(m, r, 0x039226u);                                        /* 0x039220 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_039226:
    return leave(r, 0x038EBAu);                                        /* 0x039226 bra.w $38eba */
L_03922A:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x038EBAu);             /* 0x03922A tst.l d7; 0x03922C bpl.w $38eba */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_03923E;                     /* 0x039230 cmpi.w #$50, d2; 0x039234 bls.b $3923e */
L_039236:
    push_long(m, r, 0x03923Cu);                                        /* 0x039236 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03923C:
    goto L_03922A;                                                     /* 0x03923C bra.b $3922a */
L_03923E:
    if ((uint16_t)r->d[3] > 0x30u) goto L_039236;                      /* 0x03923E cmpi.w #$30, d3; 0x039242 bhi.b $39236 */
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x039244 move.w #$23, d0 */
    push_long(m, r, 0x03924Eu);                                        /* 0x039248 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03924E:
    return leave(r, 0x038EBAu);                                        /* 0x03924E bra.w $38eba */
}
