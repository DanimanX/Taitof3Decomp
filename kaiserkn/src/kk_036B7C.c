/* ROM 0x036B7C: AI projectile/range check via Kk_02AE04 and Kk_02ACB4, resetting SP from A2+0x120 and exiting to 0x0367D6 or yielding via 0x02A8A2/0x02A902/0x02A96A/0x02A9E0. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_036B7C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036BDEu: goto L_036BDE;
    case 0x036BECu: goto L_036BEC;
    case 0x036C0Au: goto L_036C0A;
    case 0x036C16u: goto L_036C16;
    case 0x036C2Cu: goto L_036C2C;
    case 0x036C3Eu: goto L_036C3E;
    default: goto L_036B7C;
    }

L_036B7C:
    push_long(m, r, 0x036B82u);                                        /* 0x036B7C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0367D6u);           /* 0x036B82 beq.w $367d6 */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x036B86 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_036BF0;                           /* 0x036B8A tst.l d7; 0x036B8C bmi.w $36bf0 */
    if ((int16_t)r->d[2] < 0) return leave(r, 0x0367D6u);              /* 0x036B90 tst.w d2; 0x036B92 bmi.w $367d6 */
    if ((uint16_t)r->d[2] > 0x70u) return leave(r, 0x0367D6u);         /* 0x036B96 cmpi.w #$70, d2; 0x036B9A bhi.w $367d6 */
    push_long(m, r, 0x036BA4u);                                        /* 0x036B9E jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) {                                    /* 0x036BA4 cmpi.w #$a0, d0; 0x036BA8 bgt.b $36bb0 */
        if ((int16_t)r->d[0] >= 0) return leave(r, 0x0367D6u);         /* 0x036BAA tst.w d0; 0x036BAC bpl.w $367d6 */
    }
    if ((int32_t)r->d[6] < 0) goto L_036BE2;                           /* 0x036BB0 tst.l d6; 0x036BB2 bmi.b $36be2 */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_036BE2;                   /* 0x036BB4 btst.b #$1a, d6; 0x036BB8 bne.b $36be2 */
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x0367D6u);         /* 0x036BBA cmpi.w #$40, d2; 0x036BBE bhi.w $367d6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x036BC2 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x036BC6 btst.b #$0, $c(a2); 0x036BCC beq.b $36bd2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x036BCE move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036BD2 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x036BD4 move.w #$18, d0 */
    push_long(m, r, 0x036BDEu);                                        /* 0x036BD8 jsr $2a902.l */
    return leave(r, 0x02A902u);
L_036BDE:
    return leave(r, 0x0367D6u);                                        /* 0x036BDE bra.w $367d6 */
L_036BE2:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x036BE2 move.w #$33, d0 */
    push_long(m, r, 0x036BECu);                                        /* 0x036BE6 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_036BEC:
    return leave(r, 0x0367D6u);                                        /* 0x036BEC bra.w $367d6 */
L_036BF0:
    push_long(m, r, 0x036BF4u);                                        /* 0x036BF0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_036C1A;                           /* 0x036BF4 bmi.b $36c1a */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_036C0C;         /* 0x036BF6 cmpi.w #$4c, $8(a2); 0x036BFC bge.b $36c0c */
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0367D6u);             /* 0x036BFE tst.l d7; 0x036C00 bpl.w $367d6 */
    push_long(m, r, 0x036C0Au);                                        /* 0x036C04 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_036C0A:
    goto L_036BF0;                                                     /* 0x036C0A bra.b $36bf0 */
L_036C0C:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x036C0C move.w #$2c, d0 */
    push_long(m, r, 0x036C16u);                                        /* 0x036C10 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_036C16:
    return leave(r, 0x0367D6u);                                        /* 0x036C16 bra.w $367d6 */
L_036C1A:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0367D6u);             /* 0x036C1A tst.l d7; 0x036C1C bpl.w $367d6 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_036C2E;                     /* 0x036C20 cmpi.w #$50, d2; 0x036C24 bls.b $36c2e */
L_036C26:
    push_long(m, r, 0x036C2Cu);                                        /* 0x036C26 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_036C2C:
    goto L_036C1A;                                                     /* 0x036C2C bra.b $36c1a */
L_036C2E:
    if ((uint16_t)r->d[3] > 0x30u) goto L_036C26;                      /* 0x036C2E cmpi.w #$30, d3; 0x036C32 bhi.b $36c26 */
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x036C34 move.w #$23, d0 */
    push_long(m, r, 0x036C3Eu);                                        /* 0x036C38 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_036C3E:
    return leave(r, 0x0367D6u);                                        /* 0x036C3E bra.w $367d6 */
}
