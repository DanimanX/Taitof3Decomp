/* ROM 0x030230: wait until the opponent is down (A3+0x5A = 0xF), then a grab (close), or one of two long moves (0x39) at 0xB0..0xC8; back to 0x02FDDE */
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

int Kk_030230(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030242u: goto L_030242;
    case 0x03025Eu: goto L_03025E;
    case 0x03026Eu: goto L_03026E;
    case 0x03028Eu: goto L_03028E;
    case 0x030298u: goto L_030298;
    case 0x0302A6u: goto L_0302A6;
    case 0x0302BCu: goto L_0302BC;
    case 0x0302D2u: goto L_0302D2;
    case 0x0302DCu: goto L_0302DC;
    default: goto L_030230;
    }

L_030230:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_030244;               /* 0x030230 cmpi.w #$f, $5a(a3); 0x030236 beq.b $30244 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030238 clr.w $58(a2) */
    push_long(m, r, 0x030242u);                                        /* 0x03023C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030242:
    goto L_030230;                                                     /* 0x030242 bra.b $30230 */
L_030244:
    if ((uint16_t)r->d[2] > 0x80u) goto L_0302AA;                      /* 0x030244 cmpi.w #$80, d2; 0x030248 bhi.b $302aa */
    if ((uint16_t)r->d[2] == 0x48u) goto L_03026E;                     /* 0x03024A cmpi.w #$48, d2; 0x03024E beq.b $3026e */
    if ((int16_t)r->d[2] < 0x48) goto L_030262;                        /* 0x030250 blt.b $30262 */
    r->d[0] = 0x1000048u;                                              /* 0x030252 move.l #$1000048, d0 */
    push_long(m, r, 0x03025Eu);                                        /* 0x030258 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03025E:
    goto L_03026E;                                                     /* 0x03025E bra.w $3026e */
L_030262:
    r->d[0] = 0x1000048u;                                              /* 0x030262 move.l #$1000048, d0 */
    push_long(m, r, 0x03026Eu);                                        /* 0x030268 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03026E:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x02FDDEu);  /* 0x03026E cmpi.w #$f, $5a(a3); 0x030274 bne.w $2fdde */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x030278 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03027C swap d0 */
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x03027E move.w #$23, d0 */
    r->d[1] = 0x600028u;                                               /* 0x030282 move.l #$600028, d1 */
    push_long(m, r, 0x03028Eu);                                        /* 0x030288 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03028E:
    r->d[0] = set_word(r->d[0], 0x19u);                                /* 0x03028E move.w #$19, d0 */
    push_long(m, r, 0x030298u);                                        /* 0x030292 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030298:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02FDDEu);                /* 0x030298 beq.w $2fdde */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x03029C move.w #$37, d0 */
    push_long(m, r, 0x0302A6u);                                        /* 0x0302A0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0302A6:
    return leave(r, 0x02FDDEu);                                        /* 0x0302A6 bra.w $2fdde */
L_0302AA:
    if ((uint16_t)r->d[2] >= 0xB0u) goto L_0302C0;                     /* 0x0302AA cmpi.w #$b0, d2; 0x0302AE bcc.b $302c0 */
    r->d[0] = 0x12000B0u;                                              /* 0x0302B0 move.l #$12000b0, d0 */
    push_long(m, r, 0x0302BCu);                                        /* 0x0302B6 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0302BC:
    goto L_0302D2;                                                     /* 0x0302BC bra.w $302d2 */
L_0302C0:
    if ((uint16_t)r->d[2] > 0xC8u) {                                   /* 0x0302C0 cmpi.w #$c8, d2; 0x0302C4 bls.b $302d2 */
        r->d[0] = 0x12000C8u;                                          /* 0x0302C6 move.l #$12000c8, d0 */
        push_long(m, r, 0x0302D2u);                                    /* 0x0302CC jsr $2ac2e.l */
        if (s_02AC2E(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
    }
L_0302D2:
    r->d[0] = set_word(r->d[0], 0x39u);                                /* 0x0302D2 move.w #$39, d0 */
    push_long(m, r, 0x0302DCu);                                        /* 0x0302D6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0302DC:
    return leave(r, 0x02FDDEu);                                        /* 0x0302DC bra.w $2fdde */
}
