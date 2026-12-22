/* ROM 0x03BAC8: wait until the opponent is down (A3+0x5A = 0xF), go to its side and attack; back to 0x03B6E0 (AI of this fighter) */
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

int Kk_03BAC8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03BADAu: goto L_03BADA;
    case 0x03BAF8u: goto L_03BAF8;
    case 0x03BB08u: goto L_03BB08;
    case 0x03BB28u: goto L_03BB28;
    case 0x03BB32u: goto L_03BB32;
    case 0x03BB40u: goto L_03BB40;
    case 0x03BB50u: goto L_03BB50;
    case 0x03BB60u: goto L_03BB60;
    case 0x03BB7Eu: goto L_03BB7E;
    default: goto L_03BAC8;
    }

L_03BAC8:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_03BADC;               /* 0x03BAC8 cmpi.w #$f, $5a(a3); 0x03BACE beq.b $3badc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03BAD0 clr.w $58(a2) */
    push_long(m, r, 0x03BADAu);                                        /* 0x03BAD4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BADA:
    goto L_03BAC8;                                                     /* 0x03BADA bra.b $3bac8 */
L_03BADC:
    push_long(m, r, 0x03BAE2u);                                        /* 0x03BADC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03BB44;                        /* 0x03BAE2 beq.b $3bb44 */
    if ((uint16_t)r->d[2] == 0x88u) goto L_03BB08;                     /* 0x03BAE4 cmpi.w #$88, d2; 0x03BAE8 beq.b $3bb08 */
    if ((int16_t)r->d[2] < 0x88) goto L_03BAFC;                        /* 0x03BAEA blt.b $3bafc */
    r->d[0] = 0x1000090u;                                              /* 0x03BAEC move.l #$1000090, d0 */
    push_long(m, r, 0x03BAF8u);                                        /* 0x03BAF2 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BAF8:
    goto L_03BB08;                                                     /* 0x03BAF8 bra.w $3bb08 */
L_03BAFC:
    r->d[0] = 0x1000090u;                                              /* 0x03BAFC move.l #$1000090, d0 */
    push_long(m, r, 0x03BB08u);                                        /* 0x03BB02 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BB08:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x03B6E0u);  /* 0x03BB08 cmpi.w #$f, $5a(a3); 0x03BB0E bne.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x03BB12 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03BB16 swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x03BB18 move.w #$22, d0 */
    r->d[1] = 0x600038u;                                               /* 0x03BB1C move.l #$600038, d1 */
    push_long(m, r, 0x03BB28u);                                        /* 0x03BB22 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BB28:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03BB28 move.w #$9, d0 */
    push_long(m, r, 0x03BB32u);                                        /* 0x03BB2C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BB32:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03BB32 beq.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03BB36 move.w #$1d, d0 */
    push_long(m, r, 0x03BB40u);                                        /* 0x03BB3A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BB40:
    return leave(r, 0x03B6E0u);                                        /* 0x03BB40 bra.w $3b6e0 */
L_03BB44:
    r->d[0] = 0x1000048u;                                              /* 0x03BB44 move.l #$1000048, d0 */
    push_long(m, r, 0x03BB50u);                                        /* 0x03BB4A jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BB50:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_03BB62;                   /* 0x03BB50 btst.b #$1a, d6; 0x03BB54 beq.b $3bb62 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03BB56 clr.w $58(a2) */
    push_long(m, r, 0x03BB60u);                                        /* 0x03BB5A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BB60:
    goto L_03BB50;                                                     /* 0x03BB60 bra.b $3bb50 */
L_03BB62:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03BB62 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x03BB66 btst.b #$0, $c(a2); 0x03BB6C beq.b $3bb72 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x03BB6E move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03BB72 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03BB74 move.w #$9, d0 */
    push_long(m, r, 0x03BB7Eu);                                        /* 0x03BB78 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BB7E:
    return leave(r, 0x03B6E0u);                                        /* 0x03BB7E bra.w $3b6e0 */
}
