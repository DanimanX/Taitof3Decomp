/* ROM 0x039C32: AI handlers 0x039C32-0x039D83 (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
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

int Kk_039C32(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039C86u: goto L_039C86;   /* other entry of this span */
    case 0x039D54u: goto L_039D54;   /* other entry of this span */
    case 0x039C50u: goto L_039C50;
    case 0x039C74u: goto L_039C74;
    case 0x039C82u: goto L_039C82;
    case 0x039D04u: goto L_039D04;
    case 0x039D16u: goto L_039D16;
    case 0x039D24u: goto L_039D24;
    case 0x039D4Au: goto L_039D4A;
    case 0x039D72u: goto L_039D72;
    case 0x039D80u: goto L_039D80;
    default: goto L_039C32;
    }

L_039C32:
    push_long(m, r, 0x039C38u);                                        /* 0x039C32 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039C38 beq.w $39fb0 */
    push_long(m, r, 0x039C40u);                                        /* 0x039C3C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039C40 bmi.w $39fb0 */
    r->d[0] = 0x1000078u;                                              /* 0x039C44 move.l #$1000078, d0 */
    push_long(m, r, 0x039C50u);                                        /* 0x039C4A jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039C50:
    if ((r->sr & 4u) != 0u) return leave(r, 0x038EBAu);                /* 0x039C50 beq.w $38eba */
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x038EBAu);    /* 0x039C54 cmpi.w #$5, $5c(a3); 0x039C5A bne.w $38eba */
    push_long(m, r, 0x039C62u);                                        /* 0x039C5E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_039C78;                        /* 0x039C62 beq.b $39c78 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x039C64 move.b #$fb, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039C68 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x039C6A move.w #$18, d0 */
    push_long(m, r, 0x039C74u);                                        /* 0x039C6E jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039C74:
    return leave(r, 0x038EBAu);                                        /* 0x039C74 bra.w $38eba */
L_039C78:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039C78 move.w #$2e, d0 */
    push_long(m, r, 0x039C82u);                                        /* 0x039C7C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039C82:
    return leave(r, 0x038EBAu);                                        /* 0x039C82 bra.w $38eba */
L_039C86:
    push_long(m, r, 0x039C8Cu);                                        /* 0x039C86 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039C8C beq.w $39fb0 */
    push_long(m, r, 0x039C94u);                                        /* 0x039C90 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039C94 bmi.w $39fb0 */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x039762u);              /* 0x039C98 tst.l d6; 0x039C9A bmi.w $39762 */
    if ((uint16_t)r->d[2] <= 0x60u) goto L_039D1A;                     /* 0x039C9E cmpi.w #$60, d2; 0x039CA2 bls.w $39d1a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_039D1A; /* 0x039CA6 tst.b ([$2c, a3], $1); 0x039CAE bmi.w $39d1a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_039D1A; /* 0x039CB2 tst.b ([$30, a3], $1); 0x039CBA bmi.w $39d1a */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_039D28;                      /* 0x039CBE cmpi.w #$a0, d2; 0x039CC2 bhi.w $39d28 */
    push_long(m, r, 0x039CCAu);                                        /* 0x039CC6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039CCA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039D1A;                        /* 0x039CCE beq.b $39d1a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_039D1A;          /* 0x039CD0 cmpi.w #$6, $62(a3); 0x039CD6 bgt.b $39d1a */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x039CD8 move.b #$fd, $67(a2) */
    push_long(m, r, 0x039CE2u);                                        /* 0x039CDE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x039CE2 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x039CE8 addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x039CEC ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x039CF2 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x039CF8 move.l #$900050, d4 */
    push_long(m, r, 0x039D04u);                                        /* 0x039CFE jsr $2aab8.l */
    return s_02AAB8(m, r);
L_039D04:
    if ((uint16_t)r->d[2] > 0x68u) return leave(r, 0x038EBAu);         /* 0x039D04 cmpi.w #$68, d2; 0x039D08 bhi.w $38eba */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x039D0C move.w #$e, d0 */
    push_long(m, r, 0x039D16u);                                        /* 0x039D10 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D16:
    return leave(r, 0x038EBAu);                                        /* 0x039D16 bra.w $38eba */
L_039D1A:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039D1A move.w #$2e, d0 */
    push_long(m, r, 0x039D24u);                                        /* 0x039D1E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D24:
    return leave(r, 0x038EBAu);                                        /* 0x039D24 bra.w $38eba */
L_039D28:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) return leave(r, 0x0395A4u); /* 0x039D28 tst.b ([$2c, a3], $1); 0x039D30 bmi.w $395a4 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) return leave(r, 0x0395A4u); /* 0x039D34 tst.b ([$30, a3], $1); 0x039D3C bmi.w $395a4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039D40 clr.w $58(a2) */
    push_long(m, r, 0x039D4Au);                                        /* 0x039D44 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039D4A:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x038EBAu);    /* 0x039D4A tst.w $5c(a3); 0x039D4E beq.w $38eba */
    goto L_039D28;                                                     /* 0x039D52 bra.b $39d28 */
L_039D54:
    push_long(m, r, 0x039D58u);                                        /* 0x039D54 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039D58 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039D76;                        /* 0x039D5C beq.b $39d76 */
    if ((uint16_t)r->d[0] == 3u) goto L_039D76;                        /* 0x039D5E cmpi.w #$3, d0; 0x039D62 beq.b $39d76 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x039D64 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));          /* 0x039D68 addi.w #$1c, d0 */
    push_long(m, r, 0x039D72u);                                        /* 0x039D6C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D72:
    return leave(r, 0x038EBAu);                                        /* 0x039D72 bra.w $38eba */
L_039D76:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039D76 move.w #$2e, d0 */
    push_long(m, r, 0x039D80u);                                        /* 0x039D7A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D80:
    return leave(r, 0x038EBAu);                                        /* 0x039D80 bra.w $38eba */
}
