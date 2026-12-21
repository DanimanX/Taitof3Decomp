/* ROM 0x00E48A, 0x00E53E: fighter hop-back reaction task (entry segment up to the first yield): clear the
   hit flags, optionally freeze both fighters (A2+0x60 < 0), walk toward the opponent's X (yield per step),
   then start a sine hop (A2+0xC4 angle, A5+0x615A = 0x10) and wait in 0x0066DE (yields at 0x006906 to
   0x000A86). 0x00E53E is Ghidra's bogus entry on the beq.b of the facing test at 0x00E538; covered here.
   No pointer or branch in the ROM names 0x00E48A directly (it is the next block after 0x00E44C). */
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


/* 0x000DCE (helper copied from kk_0203EC.c): 256-step sine lookup ((D0.b + 0xC0) & 0xFF) in ROM table at 0x000DF6. */
static int sKk_000DCE(const f3mem_t *m, f3regs_t *r)
{
    uint8_t idx = (uint8_t)((uint8_t)r->d[0] + 0xC0u);              /* 0x000DCE..0x000DD2 addi.b #$c0,d0 ; andi.w #$ff,d0 */
    uint16_t val = rd16(m, 0x00000DF6u + (uint32_t)idx * 2u);      /* 0x000DD6 move.w $1e(pc,d0.w*2),d0 */

    r->d[0] = set_word(r->d[0], val);
    r->a[7] += 4u;                                                 /* 0x000DDC rts */
    return 0;
}

int Kk_00E48A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a5 = r->a[5];
    uint32_t opp, d0;
    uint16_t w, d1w;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & 0x7Fu));           /* 0x00E48A bclr.b #$7,$3(a2) */
    if (rd16(m, a2 + 0x60u) & 0x8000u) {                           /* 0x00E490 tst.w $60(a2) ; 0x00E494 bpl.b $e4aa */
        wr8(m, a5 + 0x139Au, 0xFFu);                               /* 0x00E496 st.b $139a(a5) */
        wr16(m, a2 + 0x64u, 0x001Eu);                              /* 0x00E49A move.w #$1e,$64(a2) */
        wr16(m, rd32(m, a2 + 0x6Cu) + 0x64u, 0x001Eu);             /* 0x00E4A0 move.w #$1e,([$6c,a2],$64) */
    }
    push_long(m, r, 0x0000E4AEu);                                  /* 0x00E4AA jsr $7c74.w */
    if (Kk_007C74(m, r) < 0)
        return -1;
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x00E4AE clr.w $1e(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00E4B2 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00E4B6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00E4BA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00E4BE clr.l $40(a2) */
    r->a[3] = r->a[4];                                             /* 0x00E4C2 movea.l a4,a3 */
    opp = rd32(m, a2 + 0x6Cu);
    r->d[7] = rd32(m, opp + 4u);                                   /* 0x00E4C4 move.l ([$6c,a2],$4),d7 */
    d0 = r->d[7] - rd32(m, a2 + 4u);                               /* 0x00E4CC move.l d7,d0 ; 0x00E4CE sub.l $4(a2),d0 */
    r->d[0] = d0;
    if (d0 != 0u)                                                  /* 0x00E4D2 beq.b $e4e8 */
        wr32(m, a2 + 0x34u, (d0 & 0x80000000u) ? 0xFFFB0000u : 0x00050000u); /* 0x00E4D4 bmi ; 0x00E4D6 / 0x00E4E0 move.l #..,$34(a2) */

    /* 0x00E4E8 tst.l $34(a2) ; bmi ; move.l d7,d0 ; sub.l $4(a2),d0 ; ble/bpl $e50e */
    d0 = r->d[7] - rd32(m, a2 + 4u);
    r->d[0] = d0;
    if ((rd32(m, a2 + 0x34u) & 0x80000000u) ? ((int32_t)d0 < 0) : ((int32_t)d0 > 0)) {
        /* 0x00E500 (no capture reaches it yet, not counted): walk toward the opponent one frame per loop */
        push_long(m, r, r->a[3]);                                  /* 0x00E500 movem.l a3,-(a7) */
        push_long(m, r, 0x0000E508u);                              /* 0x00E504 jsr $66de.w (yields; the task resumes inside it) */
        if (sKk_0066DE_yield(m, r) < 0)
            return -1;
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00E50E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00E512 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x00030000u);                              /* 0x00E516 move.l #$30000,$3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00E51E clr.l $40(a2) */
    r->d[6] = set_word(r->d[6], rd16(m, a2 + 4u));                 /* 0x00E522 move.w $4(a2),d6 */
    r->d[7] = set_word(r->d[7], 0x001Eu);                          /* 0x00E526 move.w #$1e,d7 */
    wr16(m, a2 + 0xC4u, 0x0040u);                                  /* 0x00E52A move.w #$40,$c4(a2) */
    wr32(m, a5 + 0x615Au, 0x00000010u);                            /* 0x00E530 move.l #$10,$615a(a5) */
    if (rd8(m, a2 + 0x0Cu) & 1u)                                   /* 0x00E538 btst.b #$0,$c(a2) ; 0x00E53E beq.b $e546 */
        wr16(m, a2 + 0xC4u, 0x00C0u);                              /* 0x00E540 move.w #$c0,$c4(a2) */

    /* 0x00E546: hop loop, one iteration per frame */
    if (rd8(m, a2 + 0x0Cu) & 1u)                                   /* 0x00E546 btst.b #$0,$c(a2) ; 0x00E54C beq.b $e554 */
        wr16(m, a2 + 0xC4u, (uint16_t)(rd16(m, a2 + 0xC4u) + 8u)); /* 0x00E54E addq.w #$8,$c4(a2) */
    else
        wr16(m, a2 + 0xC4u, (uint16_t)(rd16(m, a2 + 0xC4u) - 8u)); /* 0x00E554 subq.w #$8,$c4(a2) */
    wr16(m, a2 + 0xC4u, (uint16_t)(rd16(m, a2 + 0xC4u) & 0x00FFu)); /* 0x00E558 andi.w #$ff,$c4(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC4u));              /* 0x00E55E move.w $c4(a2),d0 */
    push_long(m, r, 0x0000E566u);                                  /* 0x00E562 jsr $dce.w */
    sKk_000DCE(m, r);
    w = (uint16_t)((int16_t)(uint16_t)r->d[0] >> 10);              /* 0x00E566 asr.w #$8,d0 ; 0x00E568 asr.w #$2,d0 */
    d1w = w;                                                       /* 0x00E56A move.w d0,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    w = (uint16_t)(w + (uint16_t)r->d[6]);                         /* 0x00E56C add.w d6,d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a2 + 4u, w);                                           /* 0x00E56E move.w d0,$4(a2) */
    if ((int16_t)rd16(m, a2 + 8u) >= 0x90)                         /* 0x00E572 cmpi.w #$90,$8(a2) ; 0x00E578 blt.b $e57e */
        wr32(m, a2 + 0x3Cu, 0u);                                   /* 0x00E57A clr.l $3c(a2) */
    /* 0x00E57E btst.b #$0,$c(a2) ; tst.w d1 ; bmi/bpl: both facings reach 0x00E590 exactly when d1 < 0 */
    if (d1w & 0x8000u) {
        w = (uint16_t)((uint16_t)r->d[7] - 1u);                    /* 0x00E590 subq.w #$1,d7 */
        r->d[7] = set_word(r->d[7], w);
        if (w & 0x8000u)                                           /* 0x00E592 bmi.b $e5a2 */
            return -1;                                             /* 0x00E5A2 (no capture reaches it yet, not counted) */
    }
    push_long(m, r, r->a[3]);                                      /* 0x00E594 movem.l d6/a3,-(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0000E59Cu);                                  /* 0x00E598 jsr $66de.w (yields; the task resumes inside it) */
    return sKk_0066DE_yield(m, r);
}
