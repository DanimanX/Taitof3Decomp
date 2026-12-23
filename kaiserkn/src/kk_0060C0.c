/* ROM 0x0060C0: fighter stun/recovery loop updating A2+0x1C/0x1E and A2+0x88 timer, exiting at 0x0060FA or yielding inside 0x0066DE (at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x03C558: record active hitbox entry into A5+0x40F8 list. */
static void sKk_03C558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;                    /* 0x03C558 move.w #$1, d0 */
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)                                   /* 0x03C55C btst.b #$6, $1(a2) */
        d0 = (d0 & 0xFFFF0000u) | 2u;                              /* 0x03C564 move.w #$2, d0 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);                                         /* 0x03C568 move.l $8(a0), d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                /* 0x03C56C beq.b $3c5ca */
        r->a[7] += 4u;                                             /* 0x03C5CA rts */
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);                            /* 0x03C56E move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                            /* 0x03C570 move.w d2, -(a7) */
    d2 = rd16(m, a2 + 4u);                                         /* 0x03C572 move.w $4(a2), d2 */
    d3 = rd16(m, a2 + 8u);                                         /* 0x03C576 move.w $8(a2), d3 */
    a0 = d1;                                                       /* 0x03C57A movea.l d1, a0 */
    a1 = rd32(m, a5 + 0x40F8u);                                    /* 0x03C57C movea.l $40f8(a5), a1 */
    wr16(m, a1 + 0u, (uint16_t)d0);                                /* 0x03C580 move.w d0, (a1) */
    wr32(m, a1 + 2u, a2);                                          /* 0x03C582 move.l a2, $2(a1) */
    a1 += 6u;                                                      /* 0x03C586 lea.l $6(a1), a1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0);                         /* 0x03C58A move.w (a0)+, d1 */
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);                                     /* 0x03C58C move.w d1, (a1)+ */
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {                                 /* 0x03C58E btst.b #$0, $c(a2) */
        for (;;) {
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;          /* 0x03C596 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2));   /* 0x03C598 */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;          /* 0x03C59C */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));   /* 0x03C59E */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    } else {
        for (;;) {
            uint16_t w = (uint16_t)(-(int16_t)rd16(m, a0));        /* 0x03C5A8..0x03C5AA */
            a0 += 2u;
            w = (uint16_t)(w - rd16(m, a0));                       /* 0x03C5AC sub.w (a0), d0 */
            w = (uint16_t)(w + d2);                                /* 0x03C5AE add.w d2, d0 */
            d0 = (d0 & 0xFFFF0000u) | w;
            d0 = (d0 << 16) | (d0 >> 16);                          /* 0x03C5B0 swap d0 */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);                 /* 0x03C5B2 move.w (a0)+, d0 */
            a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;                             /* 0x03C5B4 move.l d0, (a1)+ */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;          /* 0x03C5B6 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));   /* 0x03C5B8 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    }
    wr32(m, a5 + 0x40F8u, a1);                                     /* 0x03C5C0 move.l a1, $40f8(a5) */
    wr8(m, a1, 0xFFu);                                             /* 0x03C5C4 st.b (a1) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u);     /* 0x03C5C6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);     /* 0x03C5C8 */
    r->a[7] += 8u;                                                 /* pop d2/d3 + rts */
}

/* ROM 0x03C5DE: record active attackbox entry into A5+0x42FC list. */
static void sKk_03C5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;                                              /* 0x03C5DE move.w #$2, d0 */
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u)                                   /* 0x03C5E2 btst.b #$6, $1(a2) */
        d0 = 1u;                                                   /* 0x03C5EA move.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x54u);            /* 0x03C5EE move.w $54(a2), d1 */
    d0 ^= (uint16_t)d1;                                            /* 0x03C5F2 eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    if (d0 == 0u) {                                                /* 0x03C5F4 beq.b $3c652 */
        r->a[7] += 4u;
        return;
    }
    d1 = rd32(m, a0 + 0x0Cu);                                      /* 0x03C5F6 move.l $c(a0), d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                /* 0x03C5FA beq.b $3c652 */
        r->a[7] += 4u;
        return;
    }
    d1 = 0u;                                                       /* 0x03C5FC moveq #$0, d1 */
    a1 = rd32(m, a5 + 0x42FCu);                                    /* 0x03C5FE movea.l $42fc(a5), a1 */
    push_long(m, r, a1);                                           /* 0x03C602 move.l a1, -(a7) */
    saved_a1 = a1;
    if (rd8(m, a0 + 0x12u) & 0x40u) {                              /* 0x03C604 btst.b #$e, $12(a0) */
        uint32_t a3;
        push_long(m, r, r->a[3]);                                  /* 0x03C60C move.l a3, -(a7) */
        a3 = a5 + 0x42F4u;                                         /* 0x03C60E lea.l $42f4(a5), a3 */
        d1 = 0xFFFFFFFFu;                                          /* 0x03C612 moveq #$ff, d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u));
        for (;;) {
            a3 += 0x0Cu;                                           /* 0x03C618 lea.l $c(a3), a3 */
            if (a1 == a3)                                          /* 0x03C61C cmpa.l a3, a1 */
                break;
            if ((uint16_t)d1 <= rd16(m, a3 + 2u))                   /* 0x03C620 cmp.w $2(a3), d1 ; 0x03C624 bls */
                continue;
            while (a1 != a3) {                                     /* 0x03C626..0x03C634 */
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
            }
            break;
        }
        r->a[3] = rd32(m, r->a[7]);                                /* 0x03C636 movea.l (a7)+, a3 */
        r->a[7] += 4u;
    }
    wr16(m, a1 + 0u, d0);                                          /* 0x03C638 move.w d0, (a1) */
    wr16(m, a1 + 2u, (uint16_t)d1);                                /* 0x03C63A move.w d1, $2(a1) */
    wr32(m, a1 + 4u, a2);                                          /* 0x03C63E move.l a2, $4(a1) */
    wr32(m, a1 + 8u, a0);                                          /* 0x03C642 move.l a0, $8(a1) */
    a1 = saved_a1 + 0x0Cu;                                         /* 0x03C646..0x03C648 */
    r->a[7] += 4u;
    wr32(m, a5 + 0x42FCu, a1);                                     /* 0x03C64C move.l a1, $42fc(a5) */
    wr8(m, a1, 0xFFu);                                             /* 0x03C650 st.b (a1) */
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x03C652 rts */
}

/* ROM 0x0066DE: advance fighter animation script (A4) up to yield at 0x006906 (returns 1 with r->pc=0x000A86) or end at 0x0069E8 (returns 0). */
static int sKk_0066DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x62u);                 /* 0x0066DE move.w $62(a2), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);       /* 0x0066E2 addq.w #$1, d0 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);                             /* 0x0066E4 move.w d0, $62(a2) */
L_66E8:
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4);                         /* 0x0066E8 move.w (a4), d1 */
    if ((int16_t)(uint16_t)d1 < 0) {                               /* 0x0066EA bpl.b $6742 */
        uint16_t nd1 = (uint16_t)(-(int16_t)(uint16_t)d1);         /* 0x0066EC neg.w d1 */
        d1 = (d1 & 0xFFFF0000u) | nd1;
        if (nd1 == 2u) {                                           /* 0x0066EE..0x0066F2 */
            d0 = 0u;                                               /* 0x006700 moveq #$0, d0 */
            a4 = rd32(m, a4 + 2u);                                 /* 0x006702 movea.l $2(a4), a4 */
            if (rd8(m, a4 + 0x10u) & 4u)                           /* 0x006706..0x00670C */
                wr16(m, a2 + 0x54u, 0u);                           /* 0x00670E clr.w $54(a2) */
            goto L_66E4;
        }
        if ((int16_t)nd1 > 2) {                                    /* 0x0066F4 bgt.b $6714 */
            d0 = (d0 & 0xFFFF0000u) | 0x01F4u;                     /* 0x006714 move.w #$1f4, d0 */
            d2 = rd32(m, a4 - 4u);                                 /* 0x006718 move.l -$4(a4), d2 */
            if (d2 != 0u)                                          /* 0x00671C beq.b $6730 */
                a4 -= 0x1Au;                                       /* 0x00671E lea.l -$1a(a4), a4 */
            else
                a4 -= 0x10u;                                       /* 0x006730 lea.l -$10(a4), a4 */
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);                              /* 0x0066F6 move.w #$ffff, $5e(a2) */
        goto L_69D0;
    }

    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d1) {           /* 0x006742..0x006744 */
        d2 = rd32(m, a4 + 0x0Cu);                                  /* 0x006746 move.l $c(a4), d2 */
        if (d2 != 0u) {                                            /* 0x00674A beq.b $6762 */
            a4 += 0x1Au;                                           /* 0x00674C lea.l $1a(a4), a4 */
            if ((int16_t)rd16(m, a4) < 0)                          /* 0x006750..0x006752 */
                goto L_66E8;
            if (rd8(m, a4 + 0x10u) & 4u)                           /* 0x006754..0x00675A */
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E8;
        }
        a4 += 0x10u;                                               /* 0x006762 lea.l $10(a4), a4 */
        if ((int16_t)rd16(m, a4) < 0)                              /* 0x006766..0x006768 */
            goto L_66E8;
        d2 = rd32(m, a4 + 0x0Cu);                                  /* 0x00676C move.l $c(a4), d2 */
        if (d2 == 0u)                                              /* 0x006770 beq.w $66e8 */
            goto L_66E8;
        if (rd8(m, a4 + 0x10u) & 4u)
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E8;
    }

    wr8(m, a2 + 0u, rd8(m, a4 + 7u));                              /* 0x006786 move.b $7(a4), $0(a2) */
    if (rd16(m, a2 + 0x64u) == 0u) {                               /* 0x00678C..0x006790 */
        d2 = rd32(m, a2 + 0x7Cu);                                  /* 0x006794 move.l $7c(a2), d2 */
        if (d2 != 0u) {                                            /* 0x006798 beq.b $67ec */
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);               /* 0x00679A add.l d2, $4(a2) */
            d1 = d2 + rd32(m, a2 + 0x80u);                         /* 0x00679E..0x0067A0 */
            if ((int32_t)(d1 ^ d2) < 0) {                          /* 0x0067A4..0x0067A6 */
                d1 = 0u;                                           /* 0x0067A8 moveq #$0, d1 */
                wr32(m, a2 + 0x80u, 0u);                           /* 0x0067AA move.l d1, $80(a2) */
            }
            wr32(m, a2 + 0x7Cu, d1);                               /* 0x0067AE move.l d1, $7c(a2) */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);              /* 0x0067B2 */
            r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2;
            r->a[4] = a4;
            push_long(m, r, 0x000067C2u);                          /* 0x0067BE jsr $7a12(pc) */
            if (Kk_007A12(m, r) < 0)
                return -1;
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            if (d2 != 0u) {                                        /* 0x0067C2 beq.b $67ec */
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);           /* 0x0067C4 */
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {             /* 0x0067C8..0x0067CE */
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    uint8_t fl = (rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u;
                    d0 = (d0 & 0xFFFF0000u) | fl;
                    w = (uint16_t)(fl - 3u);                       /* 0x0067E0 subq.w #$3, d0 */
                    d0 = (d0 & 0xFFFF0000u) | w;
                    if (w != 0u)                                   /* 0x0067E2 beq.b $67ec */
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + d2); /* 0x0067E4 */
                }
            }
        }
        d1 = rd32(m, a2 + 0x34u);                                  /* 0x0067EC */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                   /* 0x0067F0 */
        d1 = rd32(m, a2 + 0x38u);                                  /* 0x0067F4 */
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1);             /* 0x0067F8 */
        d1 = rd32(m, a2 + 0x3Cu);                                  /* 0x0067FC */
        {
            uint32_t y = rd32(m, a2 + 8u) + d1;                    /* 0x006800 add.l d1, $8(a2) */
            wr32(m, a2 + 8u, y);
            if ((int32_t)y < 0)                                    /* 0x006804 bpl.b $680a */
                wr32(m, a2 + 8u, 0u);                              /* 0x006806 clr.l $8(a2) */
        }
    }

    d1 = rd32(m, a2 + 0x40u);                                      /* 0x00680A */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1);                 /* 0x00680E */
    r->d[6] = 0u;                                                  /* 0x006812 moveq #$0, d6 */

    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);                      /* 0x006814 */
    r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
    push_long(m, r, 0x00006824u);                                  /* 0x006820 jsr $7a12(pc) */
    if (Kk_007A12(m, r) < 0)
        return -1;
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
    if (d2 != 0u)                                                  /* 0x006824 beq.b $682a */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);                   /* 0x006826 */

    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u));        /* 0x00682A..0x00682E */
    d0 = (d0 & 0xFFFF0000u) | w;
    wr16(m, a2 + 0x18u, w);                                        /* 0x006832 move.w d0, $18(a2) */

    push_long(m, r, r->d[7]);                                      /* 0x006836 movem.l d7, -(a7) */
    a3 = rd32(m, a2 + 0xAAu);                                      /* 0x00683A movea.l $aa(a2), a3 */
    r->d[7] = 3u;                                                  /* 0x00683E moveq #$3, d7 */
    {
        if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) != 0u && /* 0x006840 */
            (rd8(m, a5 + 0x13A9u) & 1u) != 0u) {       /* 0x00684A..0x006850 bne.b $6874: skip the first entry only */
            a3 += 0x0Au;                           /* 0x006874 */
            r->d[7] = 2u;                          /* 0x00687A */
        }
        for (;;) {
            w = rd16(m, a3);                                       /* 0x006852 move.w (a3), d0 */
            d0 = (d0 & 0xFFFF0000u) | w;
            if (w != 0u) {                                         /* 0x006854 beq.b $6874 */
                r->d[0] = d0;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 2u) + rd16(m, a2 + 4u));
                r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 4u) + rd16(m, a2 + 8u));
                r->d[4] = rd16(m, a3 + 6u);
                r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 8u);
                r->a[3] = a3;
                push_long(m, r, 0x00006874u);                      /* 0x006870 jsr $3e34.w */
                if (Kk_003E34(m, r) < 0)
                    return -1;
                d0 = r->d[0];
            }
            a3 += 0x0Au;                                           /* 0x006874 adda.l #$a, a3 */
            w = (uint16_t)((uint16_t)r->d[7] - 1u);                /* 0x00687A dbra d7, $6852 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x00687E movem.l (a7)+, d7 */
    r->a[7] += 4u;

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x18u);            /* 0x006882 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2 + 4u) + (uint16_t)r->d[6]);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2 + 8u);          /* 0x00688C */
    r->d[4] = rd16(m, a2 + 0x10u);                                 /* 0x006890..0x006892 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u));
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, a4 + 4u);
    r->a[3] = a3;
    push_long(m, r, 0x000068A8u);                                  /* 0x0068A4 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0)
        return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x56u);       /* 0x0068A8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x0Cu);       /* 0x0068AC */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 4u);          /* 0x0068B0 */
    push_long(m, r, 0x000068B8u);                                  /* 0x0068B4 jsr $75cc(pc) */
    if (Kk_0075CC(m, r) < 0)
        return -1;

    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) {
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, opp + 0x56u);  /* 0x0068C6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, opp + 0x0Cu);  /* 0x0068CE */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0xAEu);   /* 0x0068D6 */
        push_long(m, r, 0x000068DEu);                              /* 0x0068DA jsr $75cc(pc) */
        if (Kk_0075CC(m, r) < 0)
            return -1;
    }

    if ((rd8(m, a2) & 4u) == 0u) {                                 /* 0x0068DE..0x0068E4 */
        r->a[0] = a4;                                              /* 0x0068E6 movea.l a4, a0 */
        push_long(m, r, 0x000068EEu);                              /* 0x0068E8 jsr $3c558.l */
        sKk_03C558(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {                              /* 0x0068EE..0x0068F4 */
        r->a[0] = a4;                                              /* 0x0068F6 movea.l a4, a0 */
        push_long(m, r, 0x000068FEu);                              /* 0x0068F8 jsr $3c5de.l */
        sKk_03C5DE(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                                   /* 0x0068FE st.b $3c24(a5) */

    push_word(m, r, 1u);                                           /* 0x006902 move.w #$1, -(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;

L_69D0:
    a3 = rd32(m, a2 + 0xAAu);                                      /* 0x0069D0 movea.l $aa(a2), a3 */
    if ((int8_t)rd8(m, a5 - 0x1E92u) == 0)                         /* 0x0069D4..0x0069D8 */
        wr16(m, a3, 0u);                                           /* 0x0069DA clr.w (a3) */
    wr16(m, a3 + 0x0Au, 0u);                                       /* 0x0069DC clr.w $a(a3) */
    wr16(m, a3 + 0x14u, 0u);                                       /* 0x0069E0 clr.w $14(a3) */
    wr16(m, a3 + 0x1Eu, 0u);                                       /* 0x0069E4 clr.w $1e(a3) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x0069E8 rts */
    return 0;
}

int Kk_0060C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    if (r->pc == 0x0000690Au) {                                    /* resumed inside 0x0066DE: finish it, then loop */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x0000614Cu) return 0;                        /* rts to another caller of 0x0066DE */
        goto L_614C;                                               /* 0x00614C bra.w $60cc */
    }
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x0060C0 move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0060C6 move.w $20(a2), $1e(a2) */

    for (;;) {
        if ((rd8(m, a2 + 3u) & 0x10u) == 0u) {                     /* 0x0060CC..0x0060D2 btst.b #$4, $3(a2) ; bne.w $6148 */
            if (rd8(m, a5 + 0x139Au) != 0u) {                      /* 0x0060D6..0x0060DA tst.b $139a(a5) ; bne.b $60e4 */
                wr16(m, a2 + 0x58u, 0u);                           /* 0x0060E4 clr.w $58(a2) */
            } else {
                uint16_t w = (uint16_t)(rd16(m, a2 + 0x88u) - 2u); /* 0x0060DC subq.w #$2, $88(a2) */
                wr16(m, a2 + 0x88u, w);
                if ((int16_t)(w + 2u) > 2) {                              /* 0x0060E0 bgt.b $60fc */
                    uint8_t d0b, d1b;

                    d0b = (uint8_t)(rd8(m, a2 + 0x66u) & 0x0Fu);   /* 0x0060FC..0x006104 */
                    d1b = (uint8_t)(rd8(m, a2 + 0x67u) & 0x0Fu);   /* 0x006100..0x006108 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (d0b != d1b) {                              /* 0x00610C..0x00610E */
                        wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006110 */
                        wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006114 */
                    }

                    d0b = (uint8_t)(rd8(m, a2 + 0x66u) & 0x70u);   /* 0x006118..0x006120 */
                    d1b = (uint8_t)(rd8(m, a2 + 0x67u) & 0x70u);   /* 0x00611C..0x006124 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (d0b != d1b) {                              /* 0x006128..0x00612A */
                        wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x00612C */
                        wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006130 */
                    }

                    d0b = rd8(m, a2 + 0x68u);                      /* 0x006134 */
                    d1b = rd8(m, a2 + 0x69u);                      /* 0x006138 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (d0b != d1b) {                              /* 0x00613C..0x00613E */
                        wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006140 */
                        wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006144 */
                    }
                    goto L_6148;
                }
            }
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));  /* 0x0060E8 bclr.b #$4, $2(a2) */
            wr16(m, a2 + 0x88u, 0u);                               /* 0x0060EE clr.w $88(a2) */
            wr16(m, a2 + 0x86u, 0u);                               /* 0x0060F2 clr.w $86(a2) */
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x0060F6 movea.l $78(a2), a0 */
            r->pc = r->a[0];                                           /* 0x0060FA jmp (a0) */
            return 0;
        }
L_6148:
        push_long(m, r, 0x0000614Cu);                              /* 0x006148 jsr $66de(pc) */
        {
            int q = sKk_0066DE(m, r);
            if (q < 0)
                return -1;
            if (q > 0)
                return 0;                                          /* yielded at 0x000A86 */
        }
L_614C:
        continue;                                                  /* 0x00614C bra.w $60cc */
    }
}
