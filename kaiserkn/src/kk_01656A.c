/* ROM 0x01656A: task segment; spawns child task 0x1F, plays SFX 0x8E, and steps animation coroutine 0x0066DE until yield at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x03C558: record active hitbox entry into A5+0x40F8 list. */
static void sKk_01656A_03C558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u) {
        d0 = (d0 & 0xFFFF0000u) | 2u;
    }
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);
    r->d[1] = d1;
    if (d1 == 0u) {
        r->a[7] += 4u;
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    d2 = rd16(m, a2 + 4u);
    d3 = rd16(m, a2 + 8u);
    a0 = d1;
    a1 = rd32(m, a5 + 0x40F8u);
    wr16(m, a1 + 0u, (uint16_t)d0);
    wr32(m, a1 + 2u, a2);
    a1 += 6u;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {
        for (;;) {
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2));
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu) {
                break;
            }
        }
    } else {
        for (;;) {
            uint16_t w = (uint16_t)(-(int16_t)rd16(m, a0));
            a0 += 2u;
            w = (uint16_t)(w - rd16(m, a0));
            w = (uint16_t)(w + d2);
            d0 = (d0 & 0xFFFF0000u) | w;
            d0 = (d0 << 16) | (d0 >> 16);
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);
            a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu) {
                break;
            }
        }
    }
    wr32(m, a5 + 0x40F8u, a1);
    wr8(m, a1, 0xFFu);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);
    r->a[7] += 8u;
}

/* 0x03C5DE (no capture reaches it yet, not counted): record active attackbox entry into A5+0x42FC list. */
static void sKk_01656A_03C5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u) {
        d0 = 1u;
    }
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
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u));
        for (;;) {
            a3 += 0x0Cu;
            if (a1 == a3) {
                break;
            }
            if ((uint16_t)d1 <= rd16(m, a3 + 2u)) {
                continue;
            }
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

/* ROM 0x0066DE: advance fighter animation script (A4) and yield to task scheduler at 0x006906. */
static int sKk_01656A_0066DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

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
            d0 = 0u;
            a4 = rd32(m, a4 + 2u);
            if (rd8(m, a4 + 0x10u) & 4u) {
                wr16(m, a2 + 0x54u, 0u);
            }
            goto L_66E4;
        }
        if ((int16_t)nd1 > 2) {                    /* 0x0066F4 bgt.b $6714 */
            d0 = (d0 & 0xFFFF0000u) | 0x01F4u;
            d2 = rd32(m, a4 - 4u);
            if (d2 != 0u) {
                a4 -= 0x1Au;
            } else {
                a4 -= 0x10u;
            }
            if (rd8(m, a4 + 0x10u) & 4u) {
                wr16(m, a2 + 0x54u, 0u);
            }
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);              /* 0x0066F6 move.w #$ffff, $5e(a2) */
        goto L_69D0;
    }

    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d1) { /* 0x006742..0x006744 */
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 != 0u) {
            a4 += 0x1Au;
            if ((int16_t)rd16(m, a4) < 0) {
                goto L_66E8;
            }
            if (rd8(m, a4 + 0x10u) & 4u) {
                wr16(m, a2 + 0x54u, 0u);
            }
            goto L_66E8;
        }
        a4 += 0x10u;
        if ((int16_t)rd16(m, a4) < 0) {
            goto L_66E8;
        }
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 == 0u) {
            goto L_66E8;
        }
        if (rd8(m, a4 + 0x10u) & 4u) {
            wr16(m, a2 + 0x54u, 0u);
        }
        goto L_66E8;
    }

    wr8(m, a2 + 0u, rd8(m, a4 + 7u));              /* 0x006786 move.b $7(a4), $0(a2) */
    if (rd16(m, a2 + 0x64u) == 0u) {               /* 0x00678C..0x006790 */
        d2 = rd32(m, a2 + 0x7Cu);                  /* 0x006794 move.l $7c(a2), d2 */
        if (d2 != 0u) {                            /* 0x006798 beq.b $67ec */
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
            if (Kk_007A12(m, r) < 0) {
                return -1;
            }
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            if (d2 != 0u) {
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    uint8_t fl = (rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u;
                    d0 = (d0 & 0xFFFF0000u) | fl;
                    w = (uint16_t)(fl - 3u);
                    d0 = (d0 & 0xFFFF0000u) | w;
                    if (w != 0u) {
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + d2);
                    }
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
            if ((int32_t)y < 0) {                  /* 0x006804 bpl.b $680a */
                wr32(m, a2 + 8u, 0u);              /* 0x006806 clr.l $8(a2) */
            }
        }
    }

    d1 = rd32(m, a2 + 0x40u);                      /* 0x00680A */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1); /* 0x00680E */
    r->d[6] = 0u;                                  /* 0x006812 moveq #$0, d6 */

    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);      /* 0x006814 */
    r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
    push_long(m, r, 0x00006824u);                  /* 0x006820 jsr $7a12(pc) */
    if (Kk_007A12(m, r) < 0) {
        return -1;
    }
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
    if (d2 != 0u) {                                /* 0x006824 beq.b $682a */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);   /* 0x006826 */
    }

    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u)); /* 0x00682A..0x00682E */
    d0 = (d0 & 0xFFFF0000u) | w;
    wr16(m, a2 + 0x18u, w);                        /* 0x006832 move.w d0, $18(a2) */

    push_long(m, r, r->d[7]);                      /* 0x006836 movem.l d7, -(a7) */
    a3 = rd32(m, a2 + 0xAAu);                      /* 0x00683A movea.l $aa(a2), a3 */
    r->d[7] = 3u;                                  /* 0x00683E moveq #$3, d7 */
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) == 0u ||
        (rd8(m, a5 + 0x13A9u) & 1u) == 0u) {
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
                if (Kk_003E34(m, r) < 0) {
                    return -1;
                }
                d0 = r->d[0];
            }
            a3 += 0x0Au;                           /* 0x006874 adda.l #$a, a3 */
            w = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x00687A dbra d7, $6852 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
            if (w == 0xFFFFu) {
                break;
            }
        }
    }
    r->d[7] = rd32(m, r->a[7]);                    /* 0x00687E movem.l (a7)+, d7 */
    r->a[7] += 4u;

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x18u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2 + 4u) + (uint16_t)r->d[6]);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2 + 8u);
    r->d[4] = rd16(m, a2 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u));
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, a4 + 4u);
    r->a[3] = a3;
    push_long(m, r, 0x000068A8u);                  /* 0x0068A4 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) {
        return -1;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x56u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x0Cu);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 4u);
    push_long(m, r, 0x000068B8u);                  /* 0x0068B4 jsr $75cc(pc) */
    if (Kk_0075CC(m, r) < 0) {
        return -1;
    }

    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) {
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, opp + 0x56u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, opp + 0x0Cu);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0xAEu);
        push_long(m, r, 0x000068DEu);              /* 0x0068DA jsr $75cc(pc) */
        if (Kk_0075CC(m, r) < 0) {
            return -1;
        }
    }

    if ((rd8(m, a2) & 4u) == 0u) {                 /* 0x0068DE..0x0068E4 */
        r->a[0] = a4;
        push_long(m, r, 0x000068EEu);              /* 0x0068E8 jsr $3c558.l */
        sKk_01656A_03C558(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {              /* 0x0068EE..0x0068F4 */
        r->a[0] = a4;
        push_long(m, r, 0x000068FEu);              /* 0x0068F8 jsr $3c5de.l */
        sKk_01656A_03C5DE(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                   /* 0x0068FE st.b $3c24(a5) */

    push_word(m, r, 1u);                           /* 0x006902 move.w #$1, -(a7) */
    push_long(m, r, 0x0000690Au);                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;                                      /* yielded */

L_69D0:
    /* 0x0069D0..0x0069E8 (no capture reaches it yet, not counted) */
    a3 = rd32(m, a2 + 0xAAu);
    if ((int8_t)rd8(m, a5 - 0x1E92u) == 0) {
        wr16(m, a3, 0u);
    }
    wr16(m, a3 + 0x0Au, 0u);
    wr16(m, a3 + 0x14u, 0u);
    wr16(m, a3 + 0x1Eu, 0u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;
    return 0;
}

int Kk_01656A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    int rc;

    switch (r->pc) {
    case 0x01656Au:
        goto L_01656A;
    default:
        return -1;
    }

L_01656A:
    wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));                      /* 0x01656A move.w $12(a2),$12(a0) */
    wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);                        /* 0x016570 move.w d6,$56(a0) */
    wr16(m, a0 + 0x14u, 0x001Fu);                                  /* 0x016574 move.w #$1f,$14(a0) */
    wr16(m, a0 + 0x1Au, 0u);                                       /* 0x01657A clr.w $1a(a0) */
    push_long(m, r, a0);                                           /* 0x01657E move.l a0,-(a7) */
    push_word(m, r, 0x001Fu);                                      /* 0x016580 move.w #$1f,-(a7) */
    push_long(m, r, 0x00016588u);                                  /* 0x016584 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x016588 addq.l #$6,a7 */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x08u));           /* 0x01658A bset.b #$3,$2(a2) */
    push_long(m, r, r->d[0]);                                      /* 0x016590 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x008Eu);                          /* 0x016594 move.w #$8e,d0 */
    push_long(m, r, 0x0001659Eu);                                  /* 0x016598 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01659E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    /* 0x0165A2 bra.b $16612 */
    push_long(m, r, r->d[6]);                                      /* 0x016612 movem.l d6,-(a7) */
    push_long(m, r, 0x0001661Au);                                  /* 0x016616 jsr $66de.w */
    rc = sKk_01656A_0066DE(m, r);
    if (rc < 0) {
        return -1;
    }
    if (rc > 0) {
        return 0;                                                  /* yielded at 0x000A86 */
    }
    /* 0x01661A..0x01661E (no capture reaches it yet, not counted) */
    return -1;
}
