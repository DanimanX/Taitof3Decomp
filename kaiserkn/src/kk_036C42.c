/* ROM 0x036C42: wait until the opponent is down (A3+0x5A = 0xF), go to its side and attack; back to 0x0367D6 */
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

/* ROM 0x02AC20: done (D0 = -1) when |D2.w| >= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC20(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC20 tst.w d2; 0x02AC24 neg.w d2 */
    if ((uint16_t)r->d[2] >= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC26 cmp.w d0, d2; 0x02AC28 bcc.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC2C bra.b $2abb0 */
}

int Kk_036C42(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036C54u: goto L_036C54;
    case 0x036C72u: goto L_036C72;
    case 0x036C82u: goto L_036C82;
    case 0x036CA2u: goto L_036CA2;
    case 0x036CACu: goto L_036CAC;
    case 0x036CBAu: goto L_036CBA;
    case 0x036CCAu: goto L_036CCA;
    case 0x036CDAu: goto L_036CDA;
    case 0x036CF8u: goto L_036CF8;
    default: goto L_036C42;
    }

L_036C42:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_036C56;               /* 0x036C42 cmpi.w #$f, $5a(a3); 0x036C48 beq.b $36c56 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x036C4A clr.w $58(a2) */
    push_long(m, r, 0x036C54u);                                        /* 0x036C4E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_036C54:
    goto L_036C42;                                                     /* 0x036C54 bra.b $36c42 */
L_036C56:
    push_long(m, r, 0x036C5Cu);                                        /* 0x036C56 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_036CBE;                        /* 0x036C5C beq.b $36cbe */
    if ((uint16_t)r->d[2] == 0x88u) goto L_036C82;                     /* 0x036C5E cmpi.w #$88, d2; 0x036C62 beq.b $36c82 */
    if ((int16_t)r->d[2] < 0x88) goto L_036C76;                        /* 0x036C64 blt.b $36c76 */
    r->d[0] = 0x1000080u;                                              /* 0x036C66 move.l #$1000080, d0 */
    push_long(m, r, 0x036C72u);                                        /* 0x036C6C jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036C72:
    goto L_036C82;                                                     /* 0x036C72 bra.w $36c82 */
L_036C76:
    r->d[0] = 0x1000080u;                                              /* 0x036C76 move.l #$1000080, d0 */
    push_long(m, r, 0x036C82u);                                        /* 0x036C7C jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036C82:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x0367D6u);  /* 0x036C82 cmpi.w #$f, $5a(a3); 0x036C88 bne.w $367d6 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x036C8C move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036C90 swap d0 */
    r->d[0] = set_word(r->d[0], 0x15u);                                /* 0x036C92 move.w #$15, d0 */
    r->d[1] = 0x600038u;                                               /* 0x036C96 move.l #$600038, d1 */
    push_long(m, r, 0x036CA2u);                                        /* 0x036C9C jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036CA2:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x036CA2 move.w #$9, d0 */
    push_long(m, r, 0x036CACu);                                        /* 0x036CA6 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036CAC:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0367D6u);                /* 0x036CAC beq.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x30u);                                /* 0x036CB0 move.w #$30, d0 */
    push_long(m, r, 0x036CBAu);                                        /* 0x036CB4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036CBA:
    return leave(r, 0x0367D6u);                                        /* 0x036CBA bra.w $367d6 */
L_036CBE:
    r->d[0] = 0x1000040u;                                              /* 0x036CBE move.l #$1000040, d0 */
    push_long(m, r, 0x036CCAu);                                        /* 0x036CC4 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036CCA:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_036CDC;                   /* 0x036CCA btst.b #$1a, d6; 0x036CCE beq.b $36cdc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x036CD0 clr.w $58(a2) */
    push_long(m, r, 0x036CDAu);                                        /* 0x036CD4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_036CDA:
    goto L_036CCA;                                                     /* 0x036CDA bra.b $36cca */
L_036CDC:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x036CDC move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x036CE0 btst.b #$0, $c(a2); 0x036CE6 beq.b $36cec */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x036CE8 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036CEC swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x036CEE move.w #$9, d0 */
    push_long(m, r, 0x036CF8u);                                        /* 0x036CF2 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036CF8:
    return leave(r, 0x0367D6u);                                        /* 0x036CF8 bra.w $367d6 */
}
