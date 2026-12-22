/* ROM 0x039252: wait until the opponent is down (A3+0x5A = 0xF), go to its side and attack; back to 0x038EBA */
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

int Kk_039252(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039264u: goto L_039264;
    case 0x039280u: goto L_039280;
    case 0x03929Au: goto L_03929A;
    case 0x0392AAu: goto L_0392AA;
    case 0x0392BAu: goto L_0392BA;
    case 0x0392D8u: goto L_0392D8;
    default: goto L_039252;
    }

L_039252:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_039266;               /* 0x039252 cmpi.w #$f, $5a(a3); 0x039258 beq.b $39266 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03925A clr.w $58(a2) */
    push_long(m, r, 0x039264u);                                        /* 0x03925E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039264:
    goto L_039252;                                                     /* 0x039264 bra.b $39252 */
L_039266:
    push_long(m, r, 0x03926Cu);                                        /* 0x039266 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03929E;                        /* 0x03926C beq.b $3929e */
    if ((int16_t)r->d[2] >= 0x78) {                                    /* 0x03926E cmpi.w #$78, d2; 0x039272 blt.b $39280 */
        r->d[0] = 0x1000080u;                                          /* 0x039274 move.l #$1000080, d0 */
        push_long(m, r, 0x039280u);                                    /* 0x03927A jsr $2ac2e.l */
        if (s_02AC2E(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
    }
L_039280:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x038EBAu);  /* 0x039280 cmpi.w #$f, $5a(a3); 0x039286 bne.w $38eba */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03928A move.b #$fb, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03928E swap d0 */
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x039290 move.w #$17, d0 */
    push_long(m, r, 0x03929Au);                                        /* 0x039294 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03929A:
    return leave(r, 0x038EBAu);                                        /* 0x03929A bra.w $38eba */
L_03929E:
    r->d[0] = 0x1000044u;                                              /* 0x03929E move.l #$1000044, d0 */
    push_long(m, r, 0x0392AAu);                                        /* 0x0392A4 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0392AA:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_0392BC;                   /* 0x0392AA btst.b #$1a, d6; 0x0392AE beq.b $392bc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0392B0 clr.w $58(a2) */
    push_long(m, r, 0x0392BAu);                                        /* 0x0392B4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0392BA:
    goto L_0392AA;                                                     /* 0x0392BA bra.b $392aa */
L_0392BC:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x0392BC move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0392C0 btst.b #$0, $c(a2); 0x0392C6 beq.b $392cc */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x0392C8 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0392CC swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0392CE move.w #$9, d0 */
    push_long(m, r, 0x0392D8u);                                        /* 0x0392D2 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0392D8:
    return leave(r, 0x038EBAu);                                        /* 0x0392D8 bra.w $38eba */
}
