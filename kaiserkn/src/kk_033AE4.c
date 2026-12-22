/* ROM 0x033AE4: AI close-in and attack trigger; approach to distance 0x3F via 0x02AC2E, then trigger action 9 via 0x02A902 (yields at 0x000A86). */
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

int Kk_033AE4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033B22u: goto L_033B22;   /* other entry of this span */
    case 0x033B68u: goto L_033B68;   /* other entry of this span */
    case 0x033BAEu: goto L_033BAE;   /* other entry of this span */
    case 0x033AF8u: goto L_033AF8;
    case 0x033B1Eu: goto L_033B1E;
    case 0x033B3Eu: goto L_033B3E;
    case 0x033B64u: goto L_033B64;
    case 0x033B84u: goto L_033B84;
    case 0x033BAAu: goto L_033BAA;
    case 0x033BC8u: goto L_033BC8;
    case 0x033BDAu: goto L_033BDA;
    case 0x033BFCu: goto L_033BFC;
    default: goto L_033AE4;
    }

L_033AE4:
    if ((uint16_t)r->d[2] < 0x3Fu) goto L_033B00;                      /* 0x033AE4 cmpi.w #$3f, d2; 0x033AE8 bcs.w $33b00 */
L_033AEC:
    r->d[0] = 0x30003Fu;                                               /* 0x033AEC move.l #$30003f, d0 */
    push_long(m, r, 0x033AF8u);                                        /* 0x033AF2 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033AF8:
    if ((r->sr & 8u) == 0u) {                                          /* 0x033AF8 bmi.w $33b00 */
        goto L_033AEC;                                                 /* 0x033AFC bra.w $33aec */
    }
L_033B00:
    r->d[0] = 0xFBFB0000u;                                             /* 0x033B00 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x033B06 btst.b #$0, $d(a2); 0x033B0C beq.b $33b14 */
        r->d[0] = 0xF7F70000u;                                         /* 0x033B0E move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x033B14 move.w #$9, d0 */
    push_long(m, r, 0x033B1Eu);                                        /* 0x033B18 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033B1E:
    return leave(r, 0x0337C8u);                                        /* 0x033B1E bra.w $337c8 */
L_033B22:
    if ((uint16_t)r->d[2] > 0x64u) return leave(r, 0x0337C8u);         /* 0x033B22 cmpi.w #$64, d2; 0x033B26 bhi.w $337c8 */
    if ((uint16_t)r->d[2] < 0x3Cu) goto L_033B46;                      /* 0x033B2A cmpi.w #$3c, d2; 0x033B2E bcs.w $33b46 */
L_033B32:
    r->d[0] = 0xC0003Cu;                                               /* 0x033B32 move.l #$c0003c, d0 */
    push_long(m, r, 0x033B3Eu);                                        /* 0x033B38 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033B3E:
    if ((r->sr & 8u) == 0u) {                                          /* 0x033B3E bmi.w $33b46 */
        goto L_033B32;                                                 /* 0x033B42 bra.w $33b32 */
    }
L_033B46:
    r->d[0] = 0xFBFB0000u;                                             /* 0x033B46 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x033B4C btst.b #$0, $d(a2); 0x033B52 beq.b $33b5a */
        r->d[0] = 0xF7F70000u;                                         /* 0x033B54 move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x033B5A move.w #$8, d0 */
    push_long(m, r, 0x033B64u);                                        /* 0x033B5E jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033B64:
    return leave(r, 0x0337C8u);                                        /* 0x033B64 bra.w $337c8 */
L_033B68:
    if ((uint16_t)r->d[2] > 0x64u) return leave(r, 0x0337C8u);         /* 0x033B68 cmpi.w #$64, d2; 0x033B6C bhi.w $337c8 */
    if ((uint16_t)r->d[2] < 0x3Cu) goto L_033B8C;                      /* 0x033B70 cmpi.w #$3c, d2; 0x033B74 bcs.w $33b8c */
L_033B78:
    r->d[0] = 0xC0003Cu;                                               /* 0x033B78 move.l #$c0003c, d0 */
    push_long(m, r, 0x033B84u);                                        /* 0x033B7E jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033B84:
    if ((r->sr & 8u) == 0u) {                                          /* 0x033B84 bmi.w $33b8c */
        goto L_033B78;                                                 /* 0x033B88 bra.w $33b78 */
    }
L_033B8C:
    r->d[0] = 0xFBFB0000u;                                             /* 0x033B8C move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x033B92 btst.b #$0, $d(a2); 0x033B98 beq.b $33ba0 */
        r->d[0] = 0xF7F70000u;                                         /* 0x033B9A move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x033BA0 move.w #$17, d0 */
    push_long(m, r, 0x033BAAu);                                        /* 0x033BA4 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033BAA:
    return leave(r, 0x0337C8u);                                        /* 0x033BAA bra.w $337c8 */
L_033BAE:
    if ((uint16_t)r->d[2] > 0xA0u) goto L_033BEA;                      /* 0x033BAE cmpi.w #$a0, d2; 0x033BB2 bhi.w $33bea */
    if ((uint16_t)r->d[2] >= 0x58u) {                                  /* 0x033BB6 cmpi.w #$58, d2; 0x033BBA bcs.b $33bbe */
        goto L_033BCC;                                                 /* 0x033BBC bra.b $33bcc */
    }
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x033BBE move.w #$6, d0 */
    push_long(m, r, 0x033BC8u);                                        /* 0x033BC2 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_033BC8:
    goto L_033BEA;                                                     /* 0x033BC8 bra.w $33bea */
L_033BCC:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x033BCC clr.w $58(a2) */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x033BD0 move.w #$8, d0 */
    push_long(m, r, 0x033BDAu);                                        /* 0x033BD4 jsr $2ab66.l */
    return leave(r, 0x02AB66u);
L_033BDA:
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x033BDA cmpi.w #$a0, d2; 0x033BDE bhi.w $33bea */
        if ((r->d[6] & 0x4000000u) != 0u) goto L_033BCC;               /* 0x033BE2 btst.b #$1a, d6; 0x033BE6 bne.w $33bcc */
    }
L_033BEA:
    if ((r->d[6] & 0x4000000u) == 0u) return leave(r, 0x0337C8u);      /* 0x033BEA btst.b #$1a, d6; 0x033BEE beq.w $337c8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x033BF2 clr.w $58(a2) */
    push_long(m, r, 0x033BFCu);                                        /* 0x033BF6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_033BFC:
    goto L_033BEA;                                                     /* 0x033BFC bra.w $33bea */
}
