/* ROM 0x016648: initialize the fighter's dash and advance it to the first scheduler handoff. */
#include "kk_auto.h"
#include <stdbool.h>

/* ROM 0x0066DE: advance the animation and render it up to the scheduler handoff. */
static int advance_animation(const f3mem_t *m, f3regs_t *r)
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
            d2 ^= d1;                              /* 0x0067A4 eor.l d1, d2 */
            if ((int32_t)d2 < 0) {          /* 0x0067A4..0x0067A6 */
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
            if (d2 != 0u) {                        /* 0x0067C2 beq.b $67ec */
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

    /* 0x006814: frame loop */
    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);      /* 0x006814 */
    r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
    push_long(m, r, 0x00006824u);                  /* 0x006820 jsr $7a12(pc) */
    if (Kk_007A12(m, r) < 0)
        return -1;
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
    if (d2 != 0u)                                  /* 0x006824 beq.b $682a */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);   /* 0x006826 */

    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u)); /* 0x00682A..0x00682E */
    d0 = (d0 & 0xFFFF0000u) | w;
    wr16(m, a2 + 0x18u, w);                        /* 0x006832 move.w d0, $18(a2) */

    push_long(m, r, r->d[7]);                      /* 0x006836 movem.l d7, -(a7) */
    a3 = rd32(m, a2 + 0xAAu);                      /* 0x00683A movea.l $aa(a2), a3 */
    r->d[7] = 3u;                                  /* 0x00683E moveq #$3, d7 */
    bool skip_first = rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) != 0u && /* 0x006840 */
                      (rd8(m, a5 + 0x13A9u) & 1u) != 0u;           /* 0x00684A */
    {
        for (;;) {
            w = skip_first ? 0u : rd16(m, a3);     /* 0x006850..0x006852 */
            skip_first = false;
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
        if (Kk_03C558(m, r) < 0)
            return -1;
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {              /* 0x0068EE..0x0068F4 */
        r->a[0] = a4;                              /* 0x0068F6 movea.l a4, a0 */
        push_long(m, r, 0x000068FEu);              /* 0x0068F8 jsr $3c5de.l */
        if (Kk_03C5DE(m, r) < 0)
            return -1;
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                   /* 0x0068FE st.b $3c24(a5) */

    push_word(m, r, 1u);                            /* 0x006902 */
    push_long(m, r, 0x0000690Au);                   /* 0x006906 */
    r->pc = 0x000A86u;
    return 1;                                     /* scheduler entry */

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

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t resume)
{
    push_long(m, r, r->d[0]);                       /* 0x01669A / 0x0166F0 */
    r->d[0] = set_word(r->d[0], sound);             /* 0x01669E / 0x0166F4 */
    push_long(m, r, resume);                       /* 0x0166A2 / 0x0166F8 */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x0166A8 / 0x0166FE */
    r->a[7] += 4u;
    return 0;
}

int Kk_016648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x016696u: goto L_016696;                                              /* four strengths, one entry each */
    case 0x01665Cu:
        r->d[5] = 0x40000u;                                       /* 0x01665C */
        r->d[6] = 0x80000u;                                       /* 0x016662 */
        wr16(m, a2 + 0x5Au, 0x50u);                               /* 0x016668..0x01666E */
        goto L_016696;
    case 0x016670u:
        r->d[5] = 0x48000u;                                       /* 0x016670 */
        r->d[6] = 0x90000u;                                       /* 0x016676 */
        wr16(m, a2 + 0x5Au, 0x51u);                               /* 0x01667C..0x016682 */
        goto L_016696;
    case 0x016684u:
        r->d[5] = 0x50000u;                                       /* 0x016684 */
        r->d[6] = 0xA0000u;                                       /* 0x01668A */
        wr16(m, a2 + 0x5Au, 0x52u);                               /* 0x016690 */
        goto L_016696;
    case 0x01676Au: goto L_01676A;                                /* after the frame wait */
    default: break;
    }
    r->d[5] = 0x38000u;                            /* 0x016648 */
    r->d[6] = 0x70000u;                            /* 0x01664E */
    wr16(m, a2 + 0x5Au, 0x4Fu);                   /* 0x016654..0x01665A */
L_016696:
    push_long(m, r, 0x0001669Au);                  /* 0x016696 */
    if (Kk_0066D0(m, r) < 0 || play_sound(m, r, 0x25u, 0x000166A8u) < 0)
        return -1;
    wr32(m, a2 + 0x34u, 0u);                      /* 0x0166AC */
    wr32(m, a2 + 0x38u, 0u);                      /* 0x0166B0 */
    wr32(m, a2 + 0x3Cu, 0u);                      /* 0x0166B4 */
    wr32(m, a2 + 0x40u, 0u);                      /* 0x0166B8 */
    wr16(m, a2 + 0x62u, 0u);                      /* 0x0166BC */
    wr16(m, a2 + 0x9Au, 0u);                      /* 0x0166C0 */
    wr16(m, a2 + 0x54u, 0u);                      /* 0x0166C4 */
    wr16(m, a2 + 0x10u, 0xBu);                    /* 0x0166C8 */
    wr16(m, a2 + 0x6Au, 0xC3u);                   /* 0x0166CE */
    wr16(m, a2 + 0x5Cu, 0xEu);                    /* 0x0166D4 */
    push_long(m, r, 0x000166DEu);                  /* 0x0166DA */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    r->d[7] = 0u;                                 /* 0x0166DE */

    for (;;) {
        bool spawn_effect = true;
        uint32_t speed = rd32(m, a2 + 0x34u);      /* 0x0166E4 / 0x016720 */
        if ((uint16_t)r->d[7] != 0u) {             /* 0x0166E0..0x0166E2 */
            r->d[0] = speed & 0x80000000u ? 0u - speed : speed; /* 0x016720..0x016728 */
            if ((int32_t)r->d[0] <= (int32_t)r->d[5]) {            /* 0x01672A ble.b $16772 */
                r->pc = 0x016772u;                                 /* braking part, see Kk_016772 */
                return 0;
            }
            spawn_effect = true;                                   /* 0x01672C bra.b $16748 */
        } else if (speed != 0u) {                 /* 0x0166E8 */
            if (rd16(m, a2 + 0x5Eu) != 0u) {       /* 0x01672E..0x016732 */
                wr16(m, a2 + 0x5Eu, 0u);          /* 0x016734 */
                wr16(m, a2 + 0x5Au, 0x5Eu);       /* 0x016738 */
                push_long(m, r, 0x00016742u);      /* 0x01673E */
                if (Kk_0066D0(m, r) < 0)
                    return -1;
                wr16(m, a2 + 0x62u, 0u);          /* 0x016742 */
                r->d[7] = UINT32_MAX;             /* 0x016746 */
            }
        } else if (rd8(m, r->a[4] + 6u) != 0u) {   /* 0x0166EA..0x0166EE */
            if (play_sound(m, r, 0x8Fu, 0x000166FEu) < 0)
                return -1;
            wr32(m, a2 + 0x34u, r->d[6]);         /* 0x016702 */
            wr32(m, a2 + 0x38u, 0xFFFFC000u);     /* 0x016706 */
            if (rd8(m, a2 + 0xCu) & 1u) {         /* 0x01670E..0x016714 */
                wr32(m, a2 + 0x34u, 0u - r->d[6]); /* 0x016716 */
                wr32(m, a2 + 0x38u, 0x4000u);     /* 0x01671A..0x01671E */
            }
        } else {
            spawn_effect = false;                /* 0x0166EE */
        }
        if (spawn_effect) {
            uint16_t frame = rd16(m, a2 + 0x62u) & 7u; /* 0x016748..0x01674C */
            r->d[0] = set_word(r->d[0], frame);
            if (frame == 0u) {                     /* 0x016750 */
                r->d[0] = set_word(r->d[0], rd16(m, a2 + 4u)); /* 0x016752 */
                push_long(m, r, r->d[0]);         /* 0x016756 */
                push_word(m, r, 0x26u);           /* 0x016758 */
                push_long(m, r, 0x00016760u);      /* 0x01675C */
                if (Kk_000CC4(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                     /* 0x016760 */
            }
        }
        push_long(m, r, r->d[6]);                   /* 0x016762 movem.l d5-d6,-(a7) */
        push_long(m, r, r->d[5]);
        push_long(m, r, 0x0001676Au);               /* 0x016766 */
        int result = advance_animation(m, r);
        if (result != 0)
            return result < 0 ? -1 : 0;
L_01676A:
        r->d[5] = rd32(m, r->a[7]);                /* 0x01676A */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;                             /* 0x01676E */
    }
}
