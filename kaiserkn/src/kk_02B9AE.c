/* ROM 0x02B9AE: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02B9AE(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x0002B9E2u: goto L_02B9E2;   /* other entry of this span */
    case 0x0002B9FAu: goto L_02B9FA;   /* other entry of this span */
    case 0x0002BA12u: goto L_02BA12;   /* other entry of this span */
    case 0x0002BA32u: goto L_02BA32;   /* other entry of this span */
    case 0x0002BA52u: goto L_02BA52;   /* other entry of this span */
    case 0x0002BA96u: goto L_02BA96;   /* other entry of this span */
    case 0x0002BADCu: goto L_02BADC;   /* other entry of this span */
    case 0x0002BB1Cu: goto L_02BB1C;   /* other entry of this span */
    case 0x0002B9F8u: goto L_02B9F8;
    case 0x0002BA10u: goto L_02BA10;
    case 0x0002BA2Eu: goto L_02BA2E;
    case 0x0002BA4Eu: goto L_02BA4E;
    case 0x0002BA62u: goto L_02BA62;
    case 0x0002BA74u: goto L_02BA74;
    case 0x0002BA92u: goto L_02BA92;
    case 0x0002BAACu: goto L_02BAAC;
    case 0x0002BAC4u: goto L_02BAC4;
    case 0x0002BAD8u: goto L_02BAD8;
    case 0x0002BAF2u: goto L_02BAF2;
    case 0x0002BB0Au: goto L_02BB0A;
    case 0x0002BB18u: goto L_02BB18;
    case 0x0002BB40u: goto L_02BB40;
    case 0x0002BB4Cu: goto L_02BB4C;
    default: goto L_02B9AE;
    }

L_02B9AE:
    push_long(m, r, 0x0002B9B2u);                                        /* 0x02B9AE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x02B9B2 andi.w #$ff, d0 */
    r->a[0] = 0x0002B88Eu;                                               /* 0x02B9B6 lea.l $2b88e(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x02B9BA move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x02B9BE asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x02B9C0 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x02B9C4 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x02B9C8 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x02B9CA add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x02B9CC add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x02B9CE add.w d1, d1 */
L_02B9D0:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x02B9D0 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x02B9D4 bcs.b $2b9dc */
        r->a[0] += 0x24u;                                              /* 0x02B9D6 lea.l $24(a0), a0 */
        goto L_02B9D0;                                                 /* 0x02B9DA bra.b $2b9d0 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x02B9DC movea.l $20(a0), a0 */
    switch (r->a[0]) {                                          /* 0x02B9E0 jmp (a0) */
    case 0x0002B9E2u: goto L_02B9E2;
    case 0x0002B9FAu: goto L_02B9FA;
    case 0x0002BA12u: goto L_02BA12;
    case 0x0002BA32u: goto L_02BA32;
    case 0x0002BA52u: goto L_02BA52;
    case 0x0002BA96u: goto L_02BA96;
    case 0x0002BADCu: goto L_02BADC;
    case 0x0002BB1Cu: goto L_02BB1C;
    default: return leave(r, r->a[0]);
    }
L_02B9E2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02B9E2 tst.l d6; 0x02B9E4 bpl.w $2ae64 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02B9E8 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x02B9EC move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002B9F8u);                                        /* 0x02B9F2 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02B9F8:
    goto L_02B9E2;                                                     /* 0x02B9F8 bra.b $2b9e2 */
L_02B9FA:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02B9FA tst.l d6; 0x02B9FC bpl.w $2ae64 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BA00 clr.w $58(a2) */
    push_long(m, r, 0x0002BA0Au);                                        /* 0x02BA04 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0002BA10u);                                        /* 0x02BA0A jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BA10:
    goto L_02B9FA;                                                     /* 0x02BA10 bra.b $2b9fa */
L_02BA12:
    r->d[0] = 4u;                                                      /* 0x02BA12 moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x68u) {                                   /* 0x02BA14 cmpi.w #$68, d2; 0x02BA18 bls.b $2ba1c */
        r->d[0] = 5u;                                                  /* 0x02BA1A moveq #$5, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02BA1C swap d0 */
    r->d[0] = set_word(r->d[0], 0x20u);                                /* 0x02BA1E move.w #$20, d0 */
    r->d[1] = 0x00580100u;                                               /* 0x02BA22 move.l #$580100, d1 */
    push_long(m, r, 0x0002BA2Eu);                                        /* 0x02BA28 jsr $2aa50.l */
    return leave(r, 0x0002AA50u);
L_02BA2E:
    return leave(r, 0x0002AE64u);                                        /* 0x02BA2E bra.w $2ae64 */
L_02BA32:
    r->d[0] = 4u;                                                      /* 0x02BA32 moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x68u) {                                   /* 0x02BA34 cmpi.w #$68, d2; 0x02BA38 bls.b $2ba3c */
        r->d[0] = 5u;                                                  /* 0x02BA3A moveq #$5, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02BA3C swap d0 */
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x02BA3E move.w #$23, d0 */
    r->d[1] = 0x005C0050u;                                               /* 0x02BA42 move.l #$5c0050, d1 */
    push_long(m, r, 0x0002BA4Eu);                                        /* 0x02BA48 jsr $2aa50.l */
    return leave(r, 0x0002AA50u);
L_02BA4E:
    return leave(r, 0x0002AE64u);                                        /* 0x02BA4E bra.w $2ae64 */
L_02BA52:
    r->d[0] = 4u;                                                      /* 0x02BA52 moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x46u) {                                   /* 0x02BA54 cmpi.w #$46, d2; 0x02BA58 bls.b $2ba5c */
        r->d[0] = 5u;                                                  /* 0x02BA5A moveq #$5, d0 */
    }
    push_long(m, r, 0x0002BA62u);                                        /* 0x02BA5C jsr $2aa22.l */
    return leave(r, 0x0002AA22u);
L_02BA62:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0002AE64u);             /* 0x02BA62 tst.l d7; 0x02BA64 bpl.w $2ae64 */
    if ((uint16_t)r->d[2] <= 0x46u) goto L_02BA76;                     /* 0x02BA68 cmpi.w #$46, d2; 0x02BA6C bls.b $2ba76 */
    push_long(m, r, 0x0002BA74u);                                        /* 0x02BA6E jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BA74:
    goto L_02BA62;                                                     /* 0x02BA74 bra.b $2ba62 */
L_02BA76:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x02BA76 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02BA7A btst.b #$0, $c(a2); 0x02BA80 beq.b $2ba86 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02BA82 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02BA86 swap d0 */
    r->d[0] = set_word(r->d[0], 0x13u);                                /* 0x02BA88 move.w #$13, d0 */
    push_long(m, r, 0x0002BA92u);                                        /* 0x02BA8C jsr $2a902.l */
    return leave(r, 0x0002A902u);
L_02BA92:
    return leave(r, 0x0002AE64u);                                        /* 0x02BA92 bra.w $2ae64 */
L_02BA96:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02BA96 tst.l d6; 0x02BA98 bpl.w $2ae64 */
    if ((uint16_t)r->d[2] <= 0x4Eu) goto L_02BAAE;                     /* 0x02BA9C cmpi.w #$4e, d2; 0x02BAA0 bls.b $2baae */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BAA2 clr.w $58(a2) */
    push_long(m, r, 0x0002BAACu);                                        /* 0x02BAA6 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BAAC:
    goto L_02BA96;                                                     /* 0x02BAAC bra.b $2ba96 */
L_02BAAE:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02BAAE tst.l d6; 0x02BAB0 bpl.w $2ae64 */
    if ((int16_t)r->d[3] <= 0x54) goto L_02BAC6;                       /* 0x02BAB4 cmpi.w #$54, d3; 0x02BAB8 ble.b $2bac6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BABA clr.w $58(a2) */
    push_long(m, r, 0x0002BAC4u);                                        /* 0x02BABE jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BAC4:
    goto L_02BAAE;                                                     /* 0x02BAC4 bra.b $2baae */
L_02BAC6:
    r->d[1] = 9u;                                                      /* 0x02BAC6 moveq #$9, d1 */
    push_long(m, r, 0x0002BACCu);                                        /* 0x02BAC8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) {                                        /* 0x02BACC bpl.b $2bad0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 6u));         /* 0x02BACE addq.w #$6, d1 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x02BAD0 move.w d1, d0 */
    push_long(m, r, 0x0002BAD8u);                                        /* 0x02BAD2 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BAD8:
    return leave(r, 0x0002AE64u);                                        /* 0x02BAD8 bra.w $2ae64 */
L_02BADC:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02BADC tst.l d6; 0x02BADE bpl.w $2ae64 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_02BAF4;                     /* 0x02BAE2 cmpi.w #$50, d2; 0x02BAE6 bls.b $2baf4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BAE8 clr.w $58(a2) */
    push_long(m, r, 0x0002BAF2u);                                        /* 0x02BAEC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BAF2:
    goto L_02BADC;                                                     /* 0x02BAF2 bra.b $2badc */
L_02BAF4:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02BAF4 tst.l d6; 0x02BAF6 bpl.w $2ae64 */
    if ((int16_t)r->d[3] <= 0x54) goto L_02BB0C;                       /* 0x02BAFA cmpi.w #$54, d3; 0x02BAFE ble.b $2bb0c */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BB00 clr.w $58(a2) */
    push_long(m, r, 0x0002BB0Au);                                        /* 0x02BB04 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BB0A:
    goto L_02BAF4;                                                     /* 0x02BB0A bra.b $2baf4 */
L_02BB0C:
    r->d[1] = set_word(r->d[1], 0x18u);                                /* 0x02BB0C move.w #$18, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x02BB10 move.w d1, d0 */
    push_long(m, r, 0x0002BB18u);                                        /* 0x02BB12 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BB18:
    return leave(r, 0x0002AE64u);                                        /* 0x02BB18 bra.w $2ae64 */
L_02BB1C:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02BB1C tst.l d6; 0x02BB1E bpl.w $2ae64 */
    if ((int16_t)r->d[3] <= 0x50) goto L_02BB42;                       /* 0x02BB22 cmpi.w #$50, d3; 0x02BB26 ble.b $2bb42 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BB28 clr.w $58(a2) */
    if (rd16(m, r->a[3] + 0x56u) != 0xAu) {                            /* 0x02BB2C cmpi.w #$a, $56(a3); 0x02BB32 beq.b $2bb3a */
        wr16(m, r->a[2] + 0x58u, 3u);                                  /* 0x02BB34 move.w #$3, $58(a2) */
    }
    push_long(m, r, 0x0002BB40u);                                        /* 0x02BB3A jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BB40:
    goto L_02BB1C;                                                     /* 0x02BB40 bra.b $2bb1c */
L_02BB42:
    r->d[0] = set_word(r->d[0], 0x40u);                                /* 0x02BB42 move.w #$40, d0 */
    push_long(m, r, 0x0002BB4Cu);                                        /* 0x02BB46 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BB4C:
    return leave(r, 0x0002AE64u);                                        /* 0x02BB4C bra.w $2ae64 */
}
