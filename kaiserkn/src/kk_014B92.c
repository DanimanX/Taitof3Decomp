/* ROM 0x014B92, 0x014BA2: fighter jump-attack move task (entry segment up to the first yield; sibling entries 0x014B78 and
   0x014BAC load other speeds): D5/D6/D7 = 0x40000/-0x2000/0x60000, animation 0x51, sounds 0x15 and 0xAD, reset the
   motion fields, then wait in 0x0066DE until the animation flag 6(a4) is set (yields at 0x006906 to 0x000A86).
   0x014BA2 is Ghidra's bogus entry in the middle of the move.l #$60000,d7 at 0x014B9E; covered here. */
#include "kk_auto.h"

/* 0x03C558 (helper copied from kk_00DE50.c): record active hitbox entry into A5+0x40F8 list. */
static void sKk_03C558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;                    /* 0x03C558 move.w #$1,d0 */
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)                                   /* 0x03C55C btst.b #$6,$1(a2) */
        d0 = (d0 & 0xFFFF0000u) | 2u;                              /* 0x03C564 move.w #$2,d0 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);                                         /* 0x03C568 move.l $8(a0),d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                /* 0x03C56C beq.b $3c5ca */
        r->a[7] += 4u;                                             /* 0x03C5CA rts */
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);                            /* 0x03C56E move.w d3,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                            /* 0x03C570 move.w d2,-(a7) */
    d2 = rd16(m, a2 + 4u);                                         /* 0x03C572 move.w $4(a2),d2 */
    d3 = rd16(m, a2 + 8u);                                         /* 0x03C576 move.w $8(a2),d3 */
    a0 = d1;                                                       /* 0x03C57A movea.l d1,a0 */
    a1 = rd32(m, a5 + 0x40F8u);                                    /* 0x03C57C movea.l $40f8(a5),a1 */
    wr16(m, a1 + 0u, (uint16_t)d0);                                /* 0x03C580 move.w d0,(a1) */
    wr32(m, a1 + 2u, a2);                                          /* 0x03C582 move.l a2,$2(a1) */
    a1 += 6u;                                                      /* 0x03C586 lea.l $6(a1),a1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0);                         /* 0x03C58A move.w (a0)+,d1 */
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);                                     /* 0x03C58C move.w d1,(a1)+ */
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {                                 /* 0x03C58E btst.b #$0,$c(a2) */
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
            w = (uint16_t)(w - rd16(m, a0));                       /* 0x03C5AC sub.w (a0),d0 */
            w = (uint16_t)(w + d2);                                /* 0x03C5AE add.w d2,d0 */
            d0 = (d0 & 0xFFFF0000u) | w;
            d0 = (d0 << 16) | (d0 >> 16);                          /* 0x03C5B0 swap d0 */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);                 /* 0x03C5B2 move.w (a0)+,d0 */
            a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;                             /* 0x03C5B4 move.l d0,(a1)+ */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;          /* 0x03C5B6 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));   /* 0x03C5B8 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    }
    wr32(m, a5 + 0x40F8u, a1);                                     /* 0x03C5C0 move.l a1,$40f8(a5) */
    wr8(m, a1, 0xFFu);                                             /* 0x03C5C4 st.b (a1) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u);     /* 0x03C5C6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);     /* 0x03C5C8 */
    r->a[7] += 8u;                                                 /* pop d2/d3 + rts */
}

/* 0x03C5DE (helper, fixed copy of kk_00DE50.c): record active attackbox entry into A5+0x42FC list. */
static void sKk_03C5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u)
        d0 = 1u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x54u);
    d0 ^= (uint16_t)d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    if (d0 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = rd32(m, a0 + 0x0Cu);
    r->d[1] = d1;
    if (d1 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = 0u;
    a1 = rd32(m, a5 + 0x42FCu);
    push_long(m, r, a1);
    saved_a1 = a1;
    if (rd8(m, a0 + 0x12u) & 0x40u) {
        uint32_t a3;
        push_long(m, r, r->a[3]);
        a3 = a5 + 0x42F4u;
        d1 = 0xFFFFFFFFu;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u)); /* 0x03C612 moveq #$ff,d1 ; sub.w $62(a2),d1 */
        for (;;) {
            a3 += 0x0Cu;
            if (a1 == a3)
                break;
            if ((uint16_t)d1 <= rd16(m, a3 + 2u))                  /* 0x03C620 cmp.w $2(a3),d1 ; bls.b $3c618 */
                continue;
            while (a1 != a3) {
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
            }
            break;
        }
        r->a[3] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    wr16(m, a1 + 0u, d0);
    wr16(m, a1 + 2u, (uint16_t)d1);
    wr32(m, a1 + 4u, a2);
    wr32(m, a1 + 8u, a0);
    a1 = saved_a1 + 0x0Cu;
    r->a[7] += 4u;
    wr32(m, a5 + 0x42FCu, a1);
    wr8(m, a1, 0xFFu);
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* 0x0066DE (helper copied from kk_00DE50.c): advance fighter animation script (A4) and yield to task scheduler at 0x006906. */
static int sKk_0066DE_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x62u);                 /* 0x0066DE move.w $62(a2),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);       /* 0x0066E2 addq.w #$1,d0 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);                             /* 0x0066E4 move.w d0,$62(a2) */
L_66E8:
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4);                         /* 0x0066E8 move.w (a4),d1 */
    if ((int16_t)(uint16_t)d1 < 0) {                               /* 0x0066EA bpl.b $6742 */
        uint16_t nd1 = (uint16_t)(-(int16_t)(uint16_t)d1);
        d1 = (d1 & 0xFFFF0000u) | nd1;
        if (nd1 == 2u) {
            d0 = 0u;
            a4 = rd32(m, a4 + 2u);
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        if ((int16_t)nd1 > 2) {
            d0 = (d0 & 0xFFFF0000u) | 0x01F4u;
            d2 = rd32(m, a4 - 4u);
            if (d2 != 0u)
                a4 -= 0x1Au;
            else
                a4 -= 0x10u;
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);
        goto L_69D0;
    }

    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d1) {           /* 0x006742..0x006744 */
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 != 0u) {
            a4 += 0x1Au;
            if ((int16_t)rd16(m, a4) < 0)
                goto L_66E8;
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E8;
        }
        a4 += 0x10u;
        if ((int16_t)rd16(m, a4) < 0)
            goto L_66E8;
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 == 0u)
            goto L_66E8;
        if (rd8(m, a4 + 0x10u) & 4u)
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E8;
    }

    wr8(m, a2 + 0u, rd8(m, a4 + 7u));                              /* 0x006786 move.b $7(a4),$0(a2) */
    if (rd16(m, a2 + 0x64u) == 0u) {                               /* 0x00678C..0x006790 */
        d2 = rd32(m, a2 + 0x7Cu);                                  /* 0x006794 */
        if (d2 != 0u) {
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);
            d1 = d2 + rd32(m, a2 + 0x80u);
            if ((int32_t)(d1 ^ d2) < 0) {
                d1 = 0u;
                wr32(m, a2 + 0x80u, 0u);
            }
            wr32(m, a2 + 0x7Cu, d1);
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);
            r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2;
            r->a[4] = a4;
            push_long(m, r, 0x000067C2u);
            if (Kk_007A12(m, r) < 0)
                return -1;
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            if (d2 != 0u) {
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    uint8_t fl = (rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u;
                    d0 = (d0 & 0xFFFF0000u) | fl;
                    w = (uint16_t)(fl - 3u);
                    d0 = (d0 & 0xFFFF0000u) | w;
                    if (w != 0u)
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + d2);
                }
            }
        }
        d1 = rd32(m, a2 + 0x34u);                                  /* 0x0067EC */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                   /* 0x0067F0 */
        d1 = rd32(m, a2 + 0x38u);                                  /* 0x0067F4 */
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1);             /* 0x0067F8 */
        d1 = rd32(m, a2 + 0x3Cu);                                  /* 0x0067FC */
        {
            uint32_t y = rd32(m, a2 + 8u) + d1;                    /* 0x006800 add.l d1,$8(a2) */
            wr32(m, a2 + 8u, y);
            if ((int32_t)y < 0)                                    /* 0x006804 bpl.b $680a */
                wr32(m, a2 + 8u, 0u);                              /* 0x006806 clr.l $8(a2) */
        }
    }

    d1 = rd32(m, a2 + 0x40u);                                      /* 0x00680A */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1);                 /* 0x00680E */
    r->d[6] = 0u;                                                  /* 0x006812 moveq #$0,d6 */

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
    wr16(m, a2 + 0x18u, w);                                        /* 0x006832 move.w d0,$18(a2) */

    push_long(m, r, r->d[7]);                                      /* 0x006836 movem.l d7,-(a7) */
    a3 = rd32(m, a2 + 0xAAu);                                      /* 0x00683A movea.l $aa(a2),a3 */
    r->d[7] = 3u;                                                  /* 0x00683E moveq #$3,d7 */
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) == 0u ||
        (rd8(m, a5 + 0x13A9u) & 1u) == 0u) {
        for (;;) {
            w = rd16(m, a3);                                       /* 0x006852 move.w (a3),d0 */
            d0 = (d0 & 0xFFFF0000u) | w;
            if (w != 0u) {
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
            a3 += 0x0Au;                                           /* 0x006874 adda.l #$a,a3 */
            w = (uint16_t)((uint16_t)r->d[7] - 1u);                /* 0x00687A dbra d7,$6852 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x00687E movem.l (a7)+,d7 */
    r->a[7] += 4u;

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x18u);            /* 0x006882 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2 + 4u) + (uint16_t)r->d[6]);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2 + 8u);
    r->d[4] = rd16(m, a2 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u));
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, a4 + 4u);
    r->a[3] = a3;
    push_long(m, r, 0x000068A8u);                                  /* 0x0068A4 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0)
        return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x56u);       /* 0x0068A8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x0Cu);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 4u);
    push_long(m, r, 0x000068B8u);                                  /* 0x0068B4 jsr $75cc(pc) */
    if (Kk_0075CC(m, r) < 0)
        return -1;

    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) {
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, opp + 0x56u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, opp + 0x0Cu);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0xAEu);
        push_long(m, r, 0x000068DEu);
        if (Kk_0075CC(m, r) < 0)
            return -1;
    }

    if ((rd8(m, a2) & 4u) == 0u) {                                 /* 0x0068DE..0x0068E4 */
        r->a[0] = a4;
        push_long(m, r, 0x000068EEu);
        sKk_03C558(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {                              /* 0x0068EE..0x0068F4 */
        r->a[0] = a4;
        push_long(m, r, 0x000068FEu);
        sKk_03C5DE(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                                   /* 0x0068FE st.b $3c24(a5) */

    push_word(m, r, 0x0001u);                                      /* 0x006902 move.w #$1,-(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_69D0:
    /* 0x0069D0 (no capture reaches it yet, not counted) */
    return -1;
}


int Kk_014B92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x014BACu) {                                      /* the strong version of the move */
        r->d[5] = 0x00060000u;                                     /* 0x014BAC move.l #$60000,d5 */
        r->d[6] = 0xFFFFE000u;                                     /* 0x014BB2 move.l #$ffffe000,d6 */
        r->d[7] = 0x00080000u;                                     /* 0x014BB8 move.l #$80000,d7 */
        wr16(m, a2 + 0x5Au, 0x0052u);                              /* 0x014BBE move.w #$52,$5a(a2) */
        goto L_014BC4;
    }
    r->d[5] = 0x00040000u;                                         /* 0x014B92 move.l #$40000,d5 */
    r->d[6] = 0xFFFFE000u;                                         /* 0x014B98 move.l #$ffffe000,d6 */
    r->d[7] = 0x00060000u;                                         /* 0x014B9E move.l #$60000,d7 */
    wr16(m, a2 + 0x5Au, 0x0051u);                                  /* 0x014BA4 move.w #$51,$5a(a2) ; 0x014BAA bra.b $14bc4 */

L_014BC4:
    push_long(m, r, 0x00014BC8u);                                  /* 0x014BC4 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, r->d[0]);                                      /* 0x014BC8 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0015u);                          /* 0x014BCC move.w #$15,d0 */
    push_long(m, r, 0x00014BD6u);                                  /* 0x014BD0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014BD6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                      /* 0x014BDA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x014BDE move.w #$ad,d0 */
    push_long(m, r, 0x00014BE8u);                                  /* 0x014BE2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014BE8 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x014BEC bclr.b #$2,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x014BF2 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x014BF6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x014BFA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x014BFE clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                  /* 0x014C02 move.w #$2,$5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x014C08 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x014C0C clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x014C10 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x014C14 move.w #$b,$10(a2) */
    push_long(m, r, 0x00014C1Eu);                                  /* 0x014C1A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;

    if (rd8(m, r->a[4] + 6u) == 0u) {                              /* 0x014C1E tst.b $6(a4) ; 0x014C22 bne.b $14c32 */
        push_long(m, r, r->d[6]);                                  /* 0x014C24 movem.l d5-d6,-(a7) */
        push_long(m, r, r->d[5]);
        push_long(m, r, 0x00014C2Cu);                              /* 0x014C28 jsr $66de.w (yields; the task resumes inside it) */
        return sKk_0066DE_yield(m, r);
    }

    /* 0x014C32 (no capture reaches it yet, not counted): launch velocities d5/d6/d7, then the 0x014C62/0x014C82/0x014CBE
       wait loops; they run only after yields on later frames. */
    return -1;
}
