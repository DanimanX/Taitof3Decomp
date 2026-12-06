/* ROM 0x0B9382: boss screen-shake countdown: tick 0x0B9486, wobble A5-0x7D60 by +-2 while +0x64 >= 0, then restore A5-0x7D60 from A5+0x6CB0 and transition via 0x0B93DA / 0x0B922C. */
/* Stack fidelity: 0x0D1788 helper (jsr return 0x0D179C, handler D0/A0/A1 at the
 * 0x01B434 movem save) and 0x0B9E0E's per-iteration D0 load (0x0174B2 movem). */
#include "bb_auto.h"

/* ROM 0x0B090E: request player reselection if current target is inactive. */
static void h_0B090E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t p = rd8(m, a5 + 0x6D0Au);                    /* 0x0B090E */

    r->d[0] = p;
    if (rd8(m, a5 - 0x3280u + p) != 2u)                  /* 0x0B0914-0x0B091C */
        wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) | 8u)); /* 0x0B091E */
    r->a[7] += 4u;                                       /* 0x0B0924 */
}

/* ROM 0x0B0926: rotate target player and save previous target. */
static void h_0B0926(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t p = rd8(m, a5 + 0x6D09u);

    wr8(m, a5 + 0x6D0Au, p);                             /* 0x0B0926 */
    wr32(m, a5 + 0x6D00u, rd32(m, a5 + 0x6CFCu));        /* 0x0B092C */
    p ^= 1u;
    wr8(m, a5 + 0x6D09u, p);                             /* 0x0B0932 */
    if (rd8(m, a5 - 0x3280u + p) != 2u) {                /* 0x0B0938-0x0B0946 */
        p ^= 1u;                                         /* 0x0B0948 */
        if (rd8(m, a5 - 0x3280u + p) != 2u) {            /* 0x0B094C-0x0B0954 */
            r->d[0] = p;
            wr32(m, a5 + 0x6CFCu, 0xFFFFFFFFu);          /* 0x0B0964 */
            r->a[7] += 4u;                               /* 0x0B096C */
            return;
        }
        wr8(m, a5 + 0x6D09u, p);                         /* 0x0B0956 */
    }
    r->d[0] = p;
    wr32(m, a5 + 0x6CFCu, rd32(m, 0x000B089Cu + (uint32_t)p * 4u)); /* 0x0B095A */
    r->a[7] += 4u;                                       /* 0x0B0962 */
}

/* ROM 0x0B096E: rebuild eligible-player bits in A5+0x6D08. */
static void h_0B096E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) & 0xFCu)); /* 0x0B096E */
    for (int p = 1; p >= 0; p--) {                       /* 0x0B0974, 0x0B0994 */
        r->a[0] = rd32(m, 0x000B089Cu + (uint32_t)p * 4u); /* 0x0B0978 */
        if (rd8(m, a5 - 0x3280u + (uint32_t)p) == 2u &&  /* 0x0B097E-0x0B0986 */
            (rd8(m, r->a[0] + 1u) & 0x80u) == 0u)        /* 0x0B0988-0x0B098E */
            wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) | (1u << p))); /* 0x0B0990 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[7] += 4u;                                       /* 0x0B0998 */
}

/* ROM 0x0B08D0: update player selection and eligible-player mask. */
static void h_0B08D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint8_t mode;

    push_long(m, r, sv_a0);                              /* 0x0B08D0 movem.l d0/a0,-(a7) */
    push_long(m, r, sv_d0);
    push_long(m, r, 0x000B08D8u);                        /* 0x0B08D4 */
    h_0B090E(m, r);
    mode = (uint8_t)((rd8(m, a5 + 0x6D08u) >> 2) & 3u);  /* 0x0B08D8 */
    r->d[0] = mode;
    push_long(m, r, 0x000B08E4u);                        /* 0x0B08DE */
    if (mode == 1u) {
        uint16_t t = rd16(m, a5 + 0x6D04u);
        wr16(m, a5 + 0x6D04u, (uint16_t)(t - 1u));       /* 0x0B08F0 */
        if (t == 0u) {                                   /* 0x0B08F4 */
            push_long(m, r, 0x000B08FAu);                /* 0x0B08F6 */
            h_0B0926(m, r);
            wr16(m, a5 + 0x6D04u, rd16(m, a5 + 0x6D06u)); /* 0x0B08FA */
        }
    } else if (mode != 0u) {
        wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) & ~8u)); /* 0x0B0902 */
        push_long(m, r, 0x000B090Cu);                    /* 0x0B0908 */
        h_0B0926(m, r);
    }
    r->a[7] += 4u;
    push_long(m, r, 0x000B08E8u);                        /* 0x0B08E4 */
    h_0B096E(m, r);
    r->d[0] = sv_d0;                                     /* 0x0B08E8 */
    r->a[0] = sv_a0;
    r->a[7] += 12u;                                      /* 0x0B08E8-0x0B08EC */
}

/* ROM 0x0D1788: update the boss HP bar tilemap display. */
static int h_0D1788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[11];
    uint16_t d4, d0;
    uint8_t state;

    for (int i = 0; i < 6; i++) sv[i] = r->d[i];
    for (int i = 0; i < 5; i++) sv[6 + i] = r->a[i];
    r->a[7] -= 44u;                                      /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
    for (int i = 0; i < 11; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);
    d4 = rd8(m, a5 + 0x6F1Au);                           /* 0x0D17B0-0x0D17B6 */
    state = rd8(m, a5 + 0x6F0Eu);                        /* 0x0D1792 */
    push_long(m, r, 0x000D179Cu);                        /* 0x0D1796 */
    if (state == 0u) {                                   /* 0x0D17D4 */
        uint8_t cnt = rd8(m, a5 + 0x6F0Fu);
        wr8(m, a5 + 0x6F0Fu, (uint8_t)(cnt - 1u));       /* 0x0D17D4 */
        if (((uint8_t)(cnt - 1u) & 0x80u) != 0u) {       /* 0x0D17D8 bpl */
            wr8(m, a5 + 0x6F0Fu, 8u);                    /* 0x0D17DC */
            d0 = rd8(m, a5 + 0x6F16u);                   /* 0x0D17E4 */
            if (d4 != 0u)                                /* 0x0D17E8 */
                d0 = (d4 >= 16u) ? 0u : (uint16_t)(d0 << d4); /* 0x0D17EC */
            r->d[0] = d0;                                /* moveq #0,d0 ; move.b */
            if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x6F0Cu)) { /* 0x0D17EE-0x0D17F2 */
                if (rd8(m, a5 + 0x6F14u) == 0u)          /* 0x0D17F4 */
                    wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) - 4u); /* 0x0D17FA */
                wr8(m, a5 + 0x6F0Eu, (uint8_t)(rd8(m, a5 + 0x6F0Eu) + 1u)); /* 0x0D1802 */
            } else {
                uint32_t dest = rd32(m, a5 + 0x6F10u);
                uint32_t src = (rd8(m, a5 + 0x6F14u) == 0u) ? 0x00084C22u : 0x00084C1Eu; /* 0x0D1808-0x0D183A */
                r->a[0] = dest;                          /* 0x0D180E/0x0D1836 movea.l (a5),a0 */
                r->a[1] = src;                           /* 0x0D1812/0x0D183A movea.l #src,a1 */
                push_long(m, r, src);
                push_word(m, r, 0x0056u);
                push_long(m, r, dest);
                push_long(m, r, (src == 0x00084C22u) ? 0x000D1826u : 0x000D184Eu);
                Bb_01B434_copy(m, r);
                r->a[7] += 10u;
                wr8(m, a5 + 0x6F14u, (uint8_t)(rd8(m, a5 + 0x6F14u) ^ 1u)); /* 0x0D182A/0x0D1852 */
                wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) + 1u)); /* 0x0D1830/0x0D1858 */
                if (src == 0x00084C1Eu)
                    wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) + 4u); /* 0x0D185C */
            }
        }
    } else if (state == 2u) {                            /* 0x0D18D6 */
        wr8(m, a5 + 0x6F14u, 0u);
    } else {
        return -1; /* 0x0D1866 (no capture reaches it yet, not counted) */
    }
    for (int i = 0; i < 6; i++) r->d[i] = sv[i];         /* 0x0D179E */
    for (int i = 0; i < 5; i++) r->a[i] = sv[6 + i];
    r->a[7] = sp + 4u;                                   /* 0x0D17A2 rts */
    return 0;
}

/* ROM 0x0B9486: common boss tick: update player target, HP bar, color flash, and hit flag. */
static int h_0B9486(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int16_t flash;

    push_long(m, r, 0x000B948Cu);                        /* 0x0B9486 jsr 0x0B08D0 */
    h_0B08D0(m, r);
    push_long(m, r, 0x000B9492u);                        /* 0x0B948C jsr 0x0D1788 */
    if (h_0D1788(m, r) < 0)
        return -1;
    flash = (int16_t)rd16(m, a6 + 0x66u);                /* 0x0B9492 */
    if (flash == 0) {
        wr8(m, a6 + 0x0Eu, rd8(m, a5 + 0x6E3Bu));        /* 0x0B94A6 */
    } else if (flash > 0) {                              /* 0x0B9498 bmi */
        wr8(m, a6 + 0x0Eu, 0xB2u);                       /* 0x0B949A */
        wr16(m, a6 + 0x66u, (uint16_t)(flash - 1));      /* 0x0B94A0 */
    }
    if ((rd8(m, a6 + 3u) & 0x10u) != 0u) {               /* 0x0B94AC bclr #4,$3(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u));
        return -1; /* 0x0B94B6 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                       /* 0x0B94B4 rts */
    return 0;
}

/* ROM 0x0B9E0E: spawn up to 8 sparkle items (0x134) around the boss. */
static int h_0B9E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    for (int i = 7; i >= 0; i--) {                       /* 0x0B9E0E, 0x0B9E4C */
        uint16_t x = (uint16_t)(rd16(m, 0x000B9E52u + (uint32_t)i * 2u) + rd16(m, a6 + 6u)); /* 0x0B9E12, 0x0B9E1E */
        uint16_t y = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, 0x000B9E62u + (uint32_t)i * 2u)); /* 0x0B9E18, 0x0B9E22-0x0B9E26 */

        r->d[7] = set_word(r->d[7], (uint16_t)i);
        r->d[0] = set_word(r->d[0], rd16(m, 0x000B9E62u + (uint32_t)i * 2u)); /* 0x0B9E18 */
        r->d[5] = set_word(r->d[5], x);
        r->d[1] = set_word(r->d[1], y);
        push_word(m, r, 0x0134u);                        /* 0x0B9E28 */
        push_word(m, r, x);                              /* 0x0B9E2C */
        push_word(m, r, y);                              /* 0x0B9E2E */
        push_long(m, r, 0x000B9E36u);                    /* 0x0B9E30 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0B9E36 */
        if ((r->sr & 1u) == 0u) {                        /* 0x0B9E3A bcs */
            uint32_t a3 = r->a[3];
            uint16_t sc = (uint16_t)(rd16(m, a5 + 0x6E36u) - (uint16_t)i); /* 0x0B9E42-0x0B9E46 */

            r->d[0] = set_word(r->d[0], sc);
            wr16(m, a3 + 0x2Cu, 8u);                     /* 0x0B9E3C */
            wr16(m, a3 + 0x12u, sc);                     /* 0x0B9E48 */
        }
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                                       /* 0x0B9E50 rts */
    return 0;
}

/* ROM 0x0B922C: boss post-attack wait state (entered from 0x0B93F4). */
static int h_0B922C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t f;

    push_long(m, r, 0x000B9230u);                        /* 0x0B922C bsr.w 0x0B9486 */
    if (h_0B9486(m, r) < 0)
        return -1;
    f = rd8(m, a6 + 2u);                                 /* 0x0B9230 bclr #7,$2(a6) */
    wr8(m, a6 + 2u, (uint8_t)(f & ~0x80u));
    if ((f & 0x80u) != 0u) {                             /* 0x0B9236 bne */
        wr8(m, a5 + 0x6E3Bu, rd8(m, a5 + 0x6E3Cu));      /* 0x0B923A */
        push_long(m, r, 0x000B9244u);                    /* 0x0B9240 bsr.w 0x0B9E0E */
        if (h_0B9E0E(m, r) < 0)
            return -1;
        wr32(m, r->a[4], rd32(m, a5 + 0x6E24u));         /* 0x0B9244 */
    }
    r->a[7] += 4u;                                       /* 0x0B9238/0x0B9248 rts */
    return 0;
}

int Bb_0B9382(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t;

    push_long(m, r, 0x000B9386u);                        /* 0x0B9382 bsr.w 0x0B9486 */
    if (h_0B9486(m, r) < 0)
        return -1;
    t = rd16(m, a6 + 0x64u);
    wr16(m, a6 + 0x64u, (uint16_t)(t - 1u));             /* 0x0B9386 */
    if (t != 0u) {                                       /* 0x0B938A bcs */
        if (rd8(m, a6 + 0x65u) & 1u)                     /* 0x0B938C */
            wr16(m, a5 - 0x7D60u, (uint16_t)(rd16(m, a5 - 0x7D60u) + 2u)); /* 0x0B9394 */
        else
            wr16(m, a5 - 0x7D60u, (uint16_t)(rd16(m, a5 - 0x7D60u) - 2u)); /* 0x0B939A */
        r->a[7] += 4u;                                   /* 0x0B9398/0x0B939E rts */
        return 0;
    }
    wr16(m, a5 - 0x7D60u, rd16(m, a5 + 0x6CB0u));        /* 0x0B93A0 */
    for (int i = 1; i >= 0; i--) {                       /* 0x0B93A6, 0x0B93BC */
        r->d[0] = set_word(r->d[0], (uint16_t)i);
        if (rd8(m, a5 - 0x3280u + (uint32_t)i) == 2u &&  /* 0x0B93AA-0x0B93B2 */
            (rd8(m, a5 + 0x6D08u) & (1u << i)) == 0u) {  /* 0x0B93B4-0x0B93B8 */
            wr8(m, a5 + 0x6E3Bu, rd8(m, a5 + 0x6E3Cu));  /* 0x0B923A */
            push_long(m, r, 0x000B9244u);                /* 0x0B9240 bsr.w 0x0B9E0E */
            if (h_0B9E0E(m, r) < 0)
                return -1;
            wr32(m, r->a[4], rd32(m, a5 + 0x6E24u));     /* 0x0B9244 */
            r->a[7] += 4u;                               /* 0x0B9248 rts */
            return 0;
        }
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    wr32(m, a6 + 0x26u, 0x000B8A50u);                    /* 0x0B93C0 */
    wr32(m, a6 + 0x2Au, 0x000B8A50u);                    /* 0x0B93C8 */
    wr16(m, a6 + 0x2Eu, 0u);                             /* 0x0B93D0 */
    wr32(m, r->a[4], 0x000B93DAu);                       /* 0x0B93D4 */
    for (int i = 1; i >= 0; i--) {                       /* 0x0B93DA, 0x0B93F0 */
        r->d[0] = set_word(r->d[0], (uint16_t)i);
        if (rd8(m, a5 - 0x3280u + (uint32_t)i) == 2u &&  /* 0x0B93DE-0x0B93E6 */
            (rd8(m, a5 + 0x6D08u) & (1u << i)) == 0u) {  /* 0x0B93E8-0x0B93EC */
            wr32(m, a5 + 0x6E24u, 0x000B8DEEu);          /* 0x0B93F8 */
            wr8(m, a5 + 0x6E3Bu, rd8(m, a5 + 0x6E3Cu));  /* 0x0B923A */
            push_long(m, r, 0x000B9244u);                /* 0x0B9240 bsr.w 0x0B9E0E */
            if (h_0B9E0E(m, r) < 0)
                return -1;
            wr32(m, r->a[4], rd32(m, a5 + 0x6E24u));     /* 0x0B9244 */
            r->a[7] += 4u;                               /* 0x0B9248 rts */
            return 0;
        }
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    return h_0B922C(m, r);                               /* 0x0B93F4 bra.w 0x0B922C */
}
