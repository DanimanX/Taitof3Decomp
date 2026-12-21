/* ROM 0x00CF62: initialize the airborne fighter reaction and advance it to the next frame wait. */
#include "kk_auto.h"

/* 0x03C558 (no capture reaches it yet, not counted): record active hitbox entry into A5+0x40F8 list. */
static void sKk_03C558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;                              /* 0x03C558 move.w #$1, d0 */
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)                   /* 0x03C55C btst.b #$6, $1(a2) */
        d0 = (d0 & 0xFFFF0000u) | 2u;                                   /* 0x03C564 move.w #$2, d0 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);                         /* 0x03C568 move.l $8(a0), d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                /* 0x03C56C beq.b $3c5ca */
        r->a[7] += 4u;                             /* 0x03C5CA rts */
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);            /* 0x03C56E move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);            /* 0x03C570 move.w d2, -(a7) */
    d2 = rd16(m, a2 + 4u);                         /* 0x03C572 move.w $4(a2), d2 */
    d3 = rd16(m, a2 + 8u);                         /* 0x03C576 move.w $8(a2), d3 */
    a0 = d1;                                       /* 0x03C57A movea.l d1, a0 */
    a1 = rd32(m, a5 + 0x40F8u);                    /* 0x03C57C movea.l $40f8(a5), a1 */
    wr16(m, a1 + 0u, (uint16_t)d0);                          /* 0x03C580 move.w d0, (a1) */
    wr32(m, a1 + 2u, a2);                          /* 0x03C582 move.l a2, $2(a1) */
    a1 += 6u;                                      /* 0x03C586 lea.l $6(a1), a1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0);         /* 0x03C58A move.w (a0)+, d1 */
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);                     /* 0x03C58C move.w d1, (a1)+ */
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {                 /* 0x03C58E btst.b #$0, $c(a2) */
        for (;;) {
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u; /* 0x03C596 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2)); /* 0x03C598 */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u; /* 0x03C59C */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3)); /* 0x03C59E */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    } else {
        for (;;) {
            uint16_t w = (uint16_t)(-(int16_t)rd16(m, a0)); /* 0x03C5A8..0x03C5AA */
            a0 += 2u;
            w = (uint16_t)(w - rd16(m, a0));       /* 0x03C5AC sub.w (a0), d0 */
            w = (uint16_t)(w + d2);                /* 0x03C5AE add.w d2, d0 */
            d0 = (d0 & 0xFFFF0000u) | w;
            d0 = (d0 << 16) | (d0 >> 16);          /* 0x03C5B0 swap d0 */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a0); /* 0x03C5B2 move.w (a0)+, d0 */
            a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;             /* 0x03C5B4 move.l d0, (a1)+ */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u; /* 0x03C5B6 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3)); /* 0x03C5B8 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    }
    wr32(m, a5 + 0x40F8u, a1);                     /* 0x03C5C0 move.l a1, $40f8(a5) */
    wr8(m, a1, 0xFFu);                             /* 0x03C5C4 st.b (a1) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u); /* 0x03C5C6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u); /* 0x03C5C8 */
    r->a[7] += 8u;                                 /* pop d2/d3 + rts */
}

/* 0x03C5DE (no capture reaches it yet, not counted): record active attackbox entry into A5+0x42FC list. */
static void sKk_03C5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;                              /* 0x03C5DE move.w #$2, d0 */
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u)                   /* 0x03C5E2 btst.b #$6, $1(a2) */
        d0 = 1u;                                   /* 0x03C5EA move.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x54u); /* 0x03C5EE move.w $54(a2), d1 */
    d0 ^= (uint16_t)d1;                            /* 0x03C5F2 eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    if (d0 == 0u) {                                /* 0x03C5F4 beq.b $3c652 */
        r->a[7] += 4u;
        return;
    }
    d1 = rd32(m, a0 + 0x0Cu);                      /* 0x03C5F6 move.l $c(a0), d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                /* 0x03C5FA beq.b $3c652 */
        r->a[7] += 4u;
        return;
    }
    d1 = 0u;                                       /* 0x03C5FC moveq #$0, d1 */
    a1 = rd32(m, a5 + 0x42FCu);                    /* 0x03C5FE movea.l $42fc(a5), a1 */
    push_long(m, r, a1);                           /* 0x03C602 move.l a1, -(a7) */
    saved_a1 = a1;
    if (rd8(m, a0 + 0x12u) & 0x40u) {              /* 0x03C604 btst.b #$e, $12(a0) (byte at +0x12 bit 6) */
        uint32_t a3;
        push_long(m, r, r->a[3]);                  /* 0x03C60C move.l a3, -(a7) */
        a3 = a5 + 0x42F4u;                         /* 0x03C60E lea.l $42f4(a5), a3 */
        d1 = 0xFFFFFFFFu;                          /* 0x03C612 moveq #$ff, d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u)); /* 0x03C614 sub.w $62(a2), d1 */
        for (;;) {
            a3 += 0x0Cu;                           /* 0x03C618 lea.l $c(a3), a3 */
            if (a1 == a3)                          /* 0x03C61C cmpa.l a3, a1 */
                break;
            if ((uint16_t)d1 <= rd16(m, a3 + 2u))   /* 0x03C620 cmp.w $2(a3), d1 ; 0x03C624 bls */
                continue;
            while (a1 != a3) {                     /* 0x03C626..0x03C634 */
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
            }
            break;
        }
        r->a[3] = rd32(m, r->a[7]);                /* 0x03C636 movea.l (a7)+, a3 */
        r->a[7] += 4u;
    }
    wr16(m, a1 + 0u, d0);                          /* 0x03C638 move.w d0, (a1) */
    wr16(m, a1 + 2u, (uint16_t)d1);                /* 0x03C63A move.w d1, $2(a1) */
    wr32(m, a1 + 4u, a2);                          /* 0x03C63E move.l a2, $4(a1) */
    wr32(m, a1 + 8u, a0);                          /* 0x03C642 move.l a0, $8(a1) */
    a1 = saved_a1 + 0x0Cu;                         /* 0x03C646..0x03C648 */
    r->a[7] += 4u;
    wr32(m, a5 + 0x42FCu, a1);                     /* 0x03C64C move.l a1, $42fc(a5) */
    wr8(m, a1, 0xFFu);                             /* 0x03C650 st.b (a1) */
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x03C652 rts */
}

/* ROM 0x0066DE: advance fighter animation to its return or frame wait.
 * The shared translation in kk_0066DE.c covers the returning paths.
 */
static int advance_animation(const f3mem_t *m, f3regs_t *r, int resume)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    if (resume)
        goto L_690A;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x62u); /* 0x0066DE move.w $62(a2), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u); /* 0x0066E2 addq.w #$1, d0 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);             /* 0x0066E4 move.w d0, $62(a2) */
L_66E8:
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4);         /* 0x0066E8 move.w (a4), d1 */
    if ((int16_t)(uint16_t)d1 < 0) {               /* 0x0066EA bpl.b $6742 */
        uint16_t nd1 = (uint16_t)(-(int16_t)(uint16_t)d1); /* 0x0066EC neg.w d1 */
        d1 = (d1 & 0xFFFF0000u) | nd1;
        if (nd1 == 2u) {                           /* 0x0066EE..0x0066F2 */
            d0 = 0u;                               /* 0x006700 moveq #$0, d0 */
            a4 = rd32(m, a4 + 2u);                 /* 0x006702 movea.l $2(a4), a4 */
            if (rd8(m, a4 + 0x10u) & 4u)           /* 0x006706..0x00670C */
                wr16(m, a2 + 0x54u, 0u);           /* 0x00670E clr.w $54(a2) */
            goto L_66E4;
        }
        if ((int16_t)nd1 > 2) {                    /* 0x0066F4 bgt.b $6714 */
            d0 = (d0 & 0xFFFF0000u) | 0x01F4u;     /* 0x006714 move.w #$1f4, d0 */
            d2 = rd32(m, a4 - 4u);                 /* 0x006718 move.l -$4(a4), d2 */
            if (d2 != 0u)                          /* 0x00671C beq.b $6730 */
                a4 -= 0x1Au;                       /* 0x00671E lea.l -$1a(a4), a4 */
            else
                a4 -= 0x10u;                       /* 0x006730 lea.l -$10(a4), a4 */
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);              /* 0x0066F6 move.w #$ffff, $5e(a2) */
        goto L_69D0;
    }

    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d1) { /* 0x006742..0x006744 */
        d2 = rd32(m, a4 + 0x0Cu);                  /* 0x006746 move.l $c(a4), d2 */
        if (d2 != 0u) {                            /* 0x00674A beq.b $6762 */
            a4 += 0x1Au;                           /* 0x00674C lea.l $1a(a4), a4 */
            if ((int16_t)rd16(m, a4) < 0)          /* 0x006750..0x006752 */
                goto L_66E8;
            if (rd8(m, a4 + 0x10u) & 4u)           /* 0x006754..0x00675A */
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E8;
        }
        a4 += 0x10u;                               /* 0x006762 lea.l $10(a4), a4 */
        if ((int16_t)rd16(m, a4) < 0)              /* 0x006766..0x006768 */
            goto L_66E8;
        d2 = rd32(m, a4 + 0x0Cu);                  /* 0x00676C move.l $c(a4), d2 */
        if (d2 == 0u)                              /* 0x006770 beq.w $66e8 */
            goto L_66E8;
        if (rd8(m, a4 + 0x10u) & 4u)
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E8;
    }

    wr8(m, a2 + 0u, rd8(m, a4 + 7u));              /* 0x006786 move.b $7(a4), $0(a2) */
    if (rd16(m, a2 + 0x64u) == 0u) {               /* 0x00678C..0x006790 */
        d2 = rd32(m, a2 + 0x7Cu);                  /* 0x006794 move.l $7c(a2), d2 */
        if (d2 != 0u) {                            /* 0x006798 beq.b $67ec */
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2); /* 0x00679A add.l d2, $4(a2) */
            d1 = d2 + rd32(m, a2 + 0x80u);         /* 0x00679E..0x0067A0 */
            d2 ^= d1;                               /* 0x0067A4 eor.l d1,d2 */
            if ((int32_t)d2 < 0) {                 /* 0x0067A6 bpl.b */
                d1 = 0u;                           /* 0x0067A8 moveq #$0, d1 */
                wr32(m, a2 + 0x80u, 0u);           /* 0x0067AA move.l d1, $80(a2) */
            }
            wr32(m, a2 + 0x7Cu, d1);               /* 0x0067AE move.l d1, $7c(a2) */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu); /* 0x0067B2 */
            r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2;
            r->a[4] = a4;
            push_long(m, r, 0x000067C2u);          /* 0x0067BE jsr $7a12(pc) */
            if (Kk_007A12(m, r) < 0)
                return -1;
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            if ((r->sr & 4u) == 0u) {              /* 0x0067C2 beq.b $67ec */
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2); /* 0x0067C4 */
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) { /* 0x0067C8..0x0067CE */
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    uint8_t fl = (rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u;
                    d0 = (d0 & 0xFFFF0000u) | fl;
                    w = (uint16_t)(fl - 3u);       /* 0x0067E0 subq.w #$3, d0 */
                    d0 = (d0 & 0xFFFF0000u) | w;
                    if (w != 0u)                   /* 0x0067E2 beq.b $67ec */
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + d2); /* 0x0067E4 */
                }
            }
        }
        d1 = rd32(m, a2 + 0x34u);                  /* 0x0067EC */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);   /* 0x0067F0 */
        d1 = rd32(m, a2 + 0x38u);                  /* 0x0067F4 */
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1); /* 0x0067F8 */
        d1 = rd32(m, a2 + 0x3Cu);                  /* 0x0067FC */
        {
            uint32_t y = rd32(m, a2 + 8u) + d1;    /* 0x006800 add.l d1, $8(a2) */
            wr32(m, a2 + 8u, y);
            if ((int32_t)y < 0)                    /* 0x006804 bpl.b $680a */
                wr32(m, a2 + 8u, 0u);              /* 0x006806 clr.l $8(a2) */
        }
    }

    d1 = rd32(m, a2 + 0x40u);                      /* 0x00680A */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1); /* 0x00680E */
    r->d[6] = 0u;                                  /* 0x006812 moveq #$0, d6 */

L_6814: /* frame loop */
    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);      /* 0x006814 */
    r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
    push_long(m, r, 0x00006824u);                  /* 0x006820 jsr $7a12(pc) */
    if (Kk_007A12(m, r) < 0)
        return -1;
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
    if ((r->sr & 4u) == 0u)                        /* 0x006824 beq.b $682a */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);   /* 0x006826 */

    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u)); /* 0x00682A..0x00682E */
    d0 = (d0 & 0xFFFF0000u) | w;
    wr16(m, a2 + 0x18u, w);                        /* 0x006832 move.w d0, $18(a2) */

    push_long(m, r, r->d[7]);                      /* 0x006836 movem.l d7, -(a7) */
    a3 = rd32(m, a2 + 0xAAu);                      /* 0x00683A movea.l $aa(a2), a3 */
    r->d[7] = 3u;                                  /* 0x00683E moveq #$3, d7 */
    {
        if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) != 0u && /* 0x006840 */
            (rd8(m, a5 + 0x13A9u) & 1u) != 0u) {         /* 0x00684A..0x006850 */
            a3 += 0x0Au;                                  /* 0x006874 */
            r->d[7] = 2u;                                 /* 0x00687A */
        }
        for (;;) {
            w = rd16(m, a3);                       /* 0x006852 move.w (a3), d0 */
            d0 = (d0 & 0xFFFF0000u) | w;
            if (w != 0u) {                         /* 0x006854 beq.b $6874 */
                r->d[0] = d0;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 2u) + rd16(m, a2 + 4u));
                r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 4u) + rd16(m, a2 + 8u));
                r->d[4] = rd16(m, a3 + 6u);
                r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 8u);
                r->a[3] = a3;
                push_long(m, r, 0x00006874u);      /* 0x006870 jsr $3e34.w */
                if (Kk_003E34(m, r) < 0)
                    return -1;
                d0 = r->d[0];
            }
            a3 += 0x0Au;                           /* 0x006874 adda.l #$a, a3 */
            w = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x00687A dbra d7, $6852 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);                    /* 0x00687E movem.l (a7)+, d7 */
    r->a[7] += 4u;

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x18u); /* 0x006882 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2 + 4u) + (uint16_t)r->d[6]); /* 0x006886..0x00688A */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2 + 8u); /* 0x00688C */
    r->d[4] = rd16(m, a2 + 0x10u);                 /* 0x006890..0x006892 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u)); /* 0x006896..0x0068A2 */
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, a4 + 4u);
    r->a[3] = a3;
    push_long(m, r, 0x000068A8u);                  /* 0x0068A4 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0)
        return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x56u); /* 0x0068A8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x0Cu); /* 0x0068AC */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 4u); /* 0x0068B0 */
    push_long(m, r, 0x000068B8u);                  /* 0x0068B4 jsr $75cc(pc) */
    if (Kk_0075CC(m, r) < 0)
        return -1;

    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) { /* 0x0068B8..0x0068C4 */
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, opp + 0x56u); /* 0x0068C6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, opp + 0x0Cu); /* 0x0068CE */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0xAEu); /* 0x0068D6 */
        push_long(m, r, 0x000068DEu);              /* 0x0068DA jsr $75cc(pc) */
        if (Kk_0075CC(m, r) < 0)
            return -1;
    }

    if ((rd8(m, a2) & 4u) == 0u) {                 /* 0x0068DE..0x0068E4 */
        r->a[0] = a4;                              /* 0x0068E6 movea.l a4, a0 */
        push_long(m, r, 0x000068EEu);              /* 0x0068E8 jsr $3c558.l */
        sKk_03C558(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {              /* 0x0068EE..0x0068F4 */
        r->a[0] = a4;                              /* 0x0068F6 movea.l a4, a0 */
        push_long(m, r, 0x000068FEu);              /* 0x0068F8 jsr $3c5de.l */
        sKk_03C5DE(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                   /* 0x0068FE st.b $3c24(a5) */

    push_word(m, r, 1u);                           /* 0x006902 */
    push_long(m, r, 0x00690Au);                    /* 0x006906 */
    r->pc = 0x000A86u;
    return 1;

L_690A: /* resume within the animation callee (no capture reaches it yet) */
    r->a[7] += 2u;                                /* 0x00690A */
    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u)        /* 0x00690C..0x006912 */
        goto L_6814;
    if (rd16(m, a2 + 0x1Au) == 0u) {              /* 0x006916..0x00691A */
        w = rd16(m, a2 + 0x64u);                  /* 0x00691C */
        if (w == 0u)                             /* 0x006920 */
            goto L_69B4;
        wr16(m, a2 + 0x64u, (uint16_t)(w - 1u));  /* 0x006924 */
        if ((rd8(m, a2 + 1u) & 0x20u) == 0u &&    /* 0x006928..0x00692E */
            (rd8(m, a2) & 1u) != 0u) {            /* 0x006932..0x006938 */
            push_long(m, r, r->d[7]);              /* 0x00693C */
            push_long(m, r, 0x006944u);            /* 0x006940 */
            if (Kk_006A32(m, r) < 0)
                return -1;
            push_long(m, r, 0x006948u);            /* 0x006944 */
            if (Kk_0074EE(m, r) < 0)
                return -1;
            r->d[7] = rd32(m, r->a[7]);            /* 0x006948 */
            r->a[7] += 4u;
            d0 = r->d[0];
            d2 = r->d[2];
        }
        goto L_6814;                              /* 0x00694C */
    }
    if ((rd8(m, a2 + 3u) & 0x20u) == 0u &&        /* 0x006950..0x006956 */
        (rd8(m, a2) & 0x80u) != 0u) {             /* 0x006958..0x00695E */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x34u)); /* 0x006960 */
        push_long(m, r, 0x00696Au);                /* 0x006964 */
        if (Kk_048A9C(m, r) < 0)
            return -1;
        if ((r->sr & 1u) != 0u) {                 /* 0x00696A */
            wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 0x20u); /* 0x00696C */
            push_long(m, r, r->d[0]);              /* 0x006972 */
            r->d[0] = set_word(r->d[0], 0xB4u);    /* 0x006976 */
            push_long(m, r, 0x006980u);            /* 0x00697A */
            if (Kk_007C16(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, r->a[7]);            /* 0x006980 */
            r->a[7] += 4u;
            if (rd16(m, a2 + 0x64u) == 0u)         /* 0x006984..0x006988 */
                wr16(m, a2 + 0x64u, 0xCu);         /* 0x00698A */
        }
        d0 = r->d[0];
        d2 = r->d[2];
    }
    w = rd16(m, a2 + 0x64u);                      /* 0x006990 */
    d0 = set_word(d0, w);
    if (w != 0u) {                               /* 0x006994 */
        w--;                                     /* 0x006996 */
        wr16(m, a2 + 0x64u, w);                   /* 0x006998 */
        d0 = set_word(d0, w);
        if ((rd8(m, a2) & 0x80u) != 0u) {         /* 0x00699C..0x0069A2 */
            r->d[6] = 0u;                         /* 0x0069A4 */
        } else {
            d0 = set_word(d0, (uint16_t)(w + w)); /* 0x0069AA */
            r->d[6] = set_word(r->d[6], rd16(m, 0x0069EAu + (int16_t)d0)); /* 0x0069AC */
        }
        goto L_6814;                              /* 0x0069A6 / 0x0069B0 */
    }

L_69B4:
    w = rd16(m, a2 + 0x86u);                      /* 0x0069B4 */
    if ((int16_t)w < 0)                          /* 0x0069B8 */
        wr16(m, a2 + 0x86u, (uint16_t)(w + 1u));  /* 0x0069C2 */
    else if (w != 0u)                            /* 0x0069BA */
        wr16(m, a2 + 0x86u, (uint16_t)(w - 1u));  /* 0x0069BC */
    w = rd16(m, a2 + 0xA6u);                      /* 0x0069C6 */
    if ((int16_t)w > 0)                          /* 0x0069CA */
        wr16(m, a2 + 0xA6u, (uint16_t)(w - 1u));  /* 0x0069CC */
    d1 = r->d[1];

L_69D0:
    a3 = rd32(m, a2 + 0xAAu);                      /* 0x0069D0 movea.l $aa(a2), a3 */
    if ((int8_t)rd8(m, a5 - 0x1E92u) == 0)         /* 0x0069D4..0x0069D8 */
        wr16(m, a3, 0u);                           /* 0x0069DA clr.w (a3) */
    wr16(m, a3 + 0x0Au, 0u);                       /* 0x0069DC clr.w $a(a3) */
    wr16(m, a3 + 0x14u, 0u);                       /* 0x0069E0 clr.w $14(a3) */
    wr16(m, a3 + 0x1Eu, 0u);                       /* 0x0069E4 clr.w $1e(a3) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x0069E8 rts */
    return 0;
}

/* 0x096D0A (no capture reaches it yet, not counted): dispatch a sound command. */
static int play_sound(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    if (((rd8(m, a5 + 0x1398u) & 0x80u) == 0u && /* 0x096D0A..0x096D16 */
         (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) ||
        rd8(m, a5 + 0x13C6u) != 0u) {             /* 0x096D1A..0x096D20 */
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, r->a[2]);                     /* 0x096D22 movem.l */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    const int16_t command = (int16_t)rd16(m, sp + 4u);
    if (rd8(m, a5 + 0x7620u) == 0u &&             /* 0x096D26..0x096D2A */
        command >= 0 &&                          /* 0x096D2C..0x096D30 */
        command <= (int16_t)rd16(m, 0x10DCB8u))  /* 0x096D32..0x096D3A */
        return -1; /* 0x096D3C sound hardware dispatch (no capture reaches it yet) */

    r->a[7] = sp + 4u;                            /* 0x096D66..0x096D6A */
    return 0;
}

/* 0x00E684 / 0x005B2A (no capture reaches them yet, not counted): select a fighter sound. */
static int fighter_sound(const f3mem_t *m, f3regs_t *r, uint32_t table,
                         uint32_t return_pc)
{
    const uint32_t a2 = r->a[2];
    r->a[0] = table;                              /* 0x005B2A / 0x00E68A */
    uint16_t index = rd16(m, a2 + 0x56u);          /* 0x005B2E / 0x00E6A0 */
    uint16_t sound = rd16(m, table + (int16_t)(uint16_t)(index + index)); /* 0x005B32..0x005B34 / 0x00E6A4..0x00E6A6 */
    r->d[0] = set_word(r->d[0], sound);
    if ((int16_t)sound >= 0) {                    /* 0x005B38 / 0x00E6AA */
        uint16_t type = (uint16_t)(rd16(m, a2 + 0x14u) - 6u); /* 0x005B3A..0x005B40 / 0x00E6AC..0x00E6B2 */
        r->d[1] = set_word(r->d[1], type);
        if (type != 0u)                           /* 0x005B42 / 0x00E6B4 */
            sound = (uint16_t)(sound + 0xF0u);
        r->d[0] = set_word(r->d[0], sound);
        push_word(m, r, sound);                   /* 0x005B46 / 0x00E6B8 */
        push_long(m, r, return_pc);               /* 0x005B48 / 0x00E6BA */
        if (play_sound(m, r) < 0)
            return -1;
        r->a[7] += 2u;                            /* 0x005B4E / 0x00E6C0 */
    }
    r->a[7] += 4u;                                /* 0x005B50 / 0x00E6C2 */
    return 0;
}

static void dispatch_reaction(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const uint16_t index = (uint16_t)(r->d[0] - 1u); /* 0x00CD84 */
    wr16(m, a2 + 0x5Eu, 0u);                      /* 0x00CD80 */
    uint32_t table = rd32(m, a2 + 0x28u);          /* 0x00CD86 */
    r->a[4] = rd32(m, table + (int16_t)index * 4);  /* 0x00CD8A */
    uint16_t offset = rd16(m, 0x00CD98u + (int16_t)(uint16_t)(index + index)); /* 0x00CD8E..0x00CD90 */
    r->d[0] = set_word(r->d[0], offset);
    r->pc = 0x00CD98u + (int16_t)offset;           /* 0x00CD94 */
}

int Kk_00CF62(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const uint32_t a5 = r->a[5];
    int animation;

    switch (r->pc) {
    case 0x00CF62u: goto L_CF62;
    case 0x00CF84u: goto L_CF84;
    case 0x00690Au: goto L_690A;
    default: return -1;
    }

L_CF62:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x60u)); /* 0x00CF62 */
    if ((int16_t)r->d[0] < 0) {                   /* 0x00CF66 */
        wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 0x40u); /* 0x00CF68 */
        r->d[0] = set_word(r->d[0], 0x12u);        /* 0x00CF6E */
        dispatch_reaction(m, r);                  /* 0x00CF72 */
        return 0;
    }
    if (rd8(m, a5 + 0x3C25u) != 0u) {            /* 0x00CF76..0x00CF7A */
        push_word(m, r, 1u);                       /* 0x00CF7C */
        push_long(m, r, 0x00CF84u);                /* 0x00CF80 */
        r->pc = 0x000A86u;
        return 0;
    }
    goto L_CF86;

L_CF84:
    r->a[7] += 2u;                                /* 0x00CF84 */
L_CF86:
    if ((rd8(m, a2 + 3u) & 0x80u) != 0u) {        /* 0x00CF86..0x00CF8C */
        r->d[0] = set_word(r->d[0], 0x10u);        /* 0x00CF8E */
        dispatch_reaction(m, r);                  /* 0x00CF92 */
        return 0;
    }
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 0x80u);     /* 0x00CF96 */
    if (rd16(m, a2 + 0x64u) != 0u) {              /* 0x00CF9C..0x00CFA0 */
        push_long(m, r, 0x00CFA6u);                /* 0x00CFA2 */
        if ((int16_t)rd16(m, a2 + 0x60u) < 0)     /* 0x00E684..0x00E688 */
            r->a[7] += 4u;                        /* 0x00E6C2 */
        else if (fighter_sound(m, r, 0x00E70Cu, 0x00E6C0u) < 0)
            return -1;
    }
    if ((rd8(m, a2 + 1u) & 0x10u) != 0u)          /* 0x00CFA6..0x00CFAC */
        wr16(m, a5 + 0x13A8u, 0x28u);              /* 0x00CFAE */
    wr32(m, a2 + 0x38u, 0u);                      /* 0x00CFB4 */
    wr32(m, a2 + 0x3Cu, 0x00060000u);             /* 0x00CFB8 */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);             /* 0x00CFC0 */
    wr32(m, a2 + 0x7Cu, 0u);                      /* 0x00CFC8 */
    wr32(m, a2 + 0x80u, 0u);                      /* 0x00CFCC */
    wr16(m, a2 + 0x62u, 0u);                      /* 0x00CFD0 */
    wr16(m, a2 + 0x1Eu, 0u);                      /* 0x00CFD4 */
    if ((int32_t)rd32(m, a2 + 8u) < 0x10000)      /* 0x00CFD8..0x00CFE0 */
        wr32(m, a2 + 8u, 0x10000u);               /* 0x00CFE2 */
    wr32(m, a2 + 0x34u, (rd8(m, a2 + 0x84u) & 1u) != 0u ?
         0x00028000u : 0xFFFD8000u);              /* 0x00CFEA..0x00CFFC */
    goto L_D004;

L_690A:
    animation = advance_animation(m, r, 1);
    if (animation != 0)
        return animation < 0 ? -1 : 0;

L_D004:
    while ((int32_t)rd32(m, a2 + 8u) > 0) {       /* 0x00D004..0x00D008 */
        if (rd8(m, r->a[4] + 6u) == 0u) {         /* 0x00D00A..0x00D00E */
            push_long(m, r, 0x00D014u);            /* 0x00D010 jsr to rts at 0x007C74 */
            r->a[7] += 4u;
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFBu); /* 0x00D014 */
            int16_t move = (int16_t)rd16(m, a2 + 0x58u); /* 0x00D01A */
            r->d[0] = set_word(r->d[0], (uint16_t)move);
            if ((move >= 0x11 && move <= 0x15) || /* 0x00D01E..0x00D028 */
                (move >= 0x20 && move <= 0x24) || /* 0x00D02A..0x00D034 */
                move == 0x2C)                    /* 0x00D036..0x00D03A */
                goto L_D096;
            if (move > 0x24) {
                push_long(m, r, 0x00D040u);        /* 0x00D03C */
                if (Kk_0074EE(m, r) < 0)
                    return -1;
                if ((rd8(m, a2 + 1u) & 0x20u) != 0u) /* 0x00D040..0x00D046 */
                    goto L_D096;
            }
        }
        if ((int16_t)rd16(m, a2 + 8u) <= 2)       /* 0x00D048..0x00D04E */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFBu); /* 0x00D050 */
        push_long(m, r, 0x00D05Au);                /* 0x00D056 */
        animation = advance_animation(m, r, 0);
        if (animation != 0)
            return animation < 0 ? -1 : 0;
    }
    push_long(m, r, 0x00D060u);                    /* 0x00D05C */
    if (fighter_sound(m, r, 0x005B52u, 0x005B4Eu) < 0)
        return -1;
    wr8(m, a2, rd8(m, a2) & 0x7Fu);               /* 0x00D060 */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & 0x5Bu);     /* 0x00D066..0x00D072 */
    wr32(m, a2 + 8u, 0u);                        /* 0x00D078 */
    wr32(m, a2 + 0x3Cu, 0u);                      /* 0x00D07C */
    wr32(m, a2 + 0x40u, 0u);                      /* 0x00D080 */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));     /* 0x00D084 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));     /* 0x00D08A */
    wr16(m, a2 + 0xA6u, 0x14u);                   /* 0x00D090 */

L_D096:
    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xDFu);     /* 0x00D096 */
    r->a[0] = rd32(m, a2 + 0x78u);                /* 0x00D09C */
    r->pc = r->a[0];                               /* 0x00D0A0 */
    return 0;
}
