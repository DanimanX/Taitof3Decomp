/* partial 0x065294: compile 8 priority sprite buckets into flat hardware sprite entries at *(A5+0x1DE6). */
#include "pb_auto.h"

static inline uint32_t pb_swap32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

static inline uint32_t pb_ror32(uint32_t v, unsigned n)
{
    return (v >> n) | (v << (32u - n));
}

static inline uint32_t pb_rol32(uint32_t v, unsigned n)
{
    return (v << n) | (v >> (32u - n));
}

static void pb_0653E6_sub(const f3mem_t *m, uint32_t a0, uint32_t *a4p, uint32_t *a6p,
                          uint32_t *d0p, uint32_t *d1p)
{
    uint32_t a4 = *a4p, a6 = *a6p;
    uint32_t d1 = rd32(m, a0);                      /* 0x0653E6 move.l (a0), d1 */
    uint32_t d0;

    wr16(m, a6, (uint16_t)d1);                      /* 0x0653E8 */
    a6 += 2u;
    d0 = rd32(m, a4);                               /* 0x0653EA */
    a4 += 4u;
    d0 = set_word(d0, (uint16_t)(d0 << 8));         /* 0x0653EC */
    d0 >>= 8u;                                      /* 0x0653EE */
    wr16(m, a6, (uint16_t)d0);                      /* 0x0653F0 */
    a6 += 2u;
    d0 = set_word(d0, (uint16_t)(rd16(m, a4) & 0x0FFFu)); /* 0x0653F2..0x0653F4 */
    a4 += 2u;
    wr16(m, a6, (uint16_t)d0);                      /* 0x0653F8 */
    a6 += 2u;
    d0 = set_word(d0, (uint16_t)(rd16(m, a4) & 0x0FFFu)); /* 0x0653FA..0x0653FC */
    a4 += 2u;
    wr16(m, a6, (uint16_t)d0);                      /* 0x065400 */
    a6 += 2u;

    d0 = set_word(d0, rd16(m, a4));                 /* 0x065402 */
    a4 += 2u;
    d0 = pb_ror32(d0, 8u);                          /* 0x065404 */
    d0 = set_word(d0, rd16(m, a4));                 /* 0x065406 */
    a4 += 2u;
    d0 = pb_ror32(d0, 1u);                          /* 0x065408 */
    d0 = set_word(d0, rd16(m, a4));                 /* 0x06540A */
    a4 += 2u;
    d0 = pb_rol32(d0, 1u);                          /* 0x06540C */
    d0 = pb_rol32(d0, 8u);                          /* 0x06540E */
    d0 = set_word(d0, (uint16_t)(d0 & 0x03FFu));    /* 0x065410 */
    d1 = pb_swap32(d1);                             /* 0x065414 */
    d0 = set_word(d0, (uint16_t)(d0 ^ d1));         /* 0x065416 */
    wr16(m, a6, (uint16_t)d0);                      /* 0x065418 */
    a6 += 8u;                                       /* 0x06541A addq.w #$6, a6 */

    *a4p = a4;
    *a6p = a6;
    *d0p = d0;
    *d1p = d1;
}

static void pb_06541E_sub(const f3mem_t *m, f3regs_t *r, uint32_t *a0p, uint32_t *a1p,
                          uint32_t *a2p, uint32_t *a3p, uint32_t *a4p, uint32_t *a6p,
                          uint32_t *d0p, uint32_t *d1p, uint32_t *d2p, uint32_t *d3p,
                          uint32_t *d4p, uint32_t *d5p, uint32_t *d6p, uint32_t *d7p)
{
    uint32_t a0 = *a0p, a1 = *a1p, a2 = *a2p, a3 = *a3p, a4 = *a4p, a6 = *a6p;
    uint32_t d0 = *d0p, d1 = *d1p, d2 = *d2p, d3 = *d3p, d4 = *d4p, d5 = *d5p, d6, d7 = *d7p;
    uint16_t w1, w2;

    d6 = rd32(m, a4);                               /* 0x06541E */
    a4 += 4u;
    if (d6 == 0u) {                                 /* 0x065420 */
        /* 0x065424..0x065564: unscaled grid */
        d6 = pb_swap32(d7);                         /* 0x065424..0x065426 */
        d5 = rd32(m, a4);                           /* 0x065428 */
        a4 += 4u;
        d4 = 0x10u;                                 /* 0x06542A */
        d3 = set_word(d3, rd16(m, a4)); a4 += 2u;   /* 0x06542C */
        d3 = pb_ror32(d3, 8u);                      /* 0x06542E */
        w1 = rd16(m, a4); a4 += 2u;                 /* 0x065430 */
        d3 = set_word(d3, w1);
        d3 = pb_ror32(d3, 1u);                      /* 0x065436 / 0x06547E */
        w2 = rd16(m, a4); a4 += 2u;                 /* 0x065438 / 0x065480 */
        d3 = set_word(d3, w2);
        d3 = pb_rol32(d3, 1u);
        d3 = pb_rol32(d3, 8u);
        d3 = set_word(d3, (uint16_t)(d3 & 0x03FFu));

        if (w1 != 0u) {
            d0 = set_word(d0, (uint16_t)((uint16_t)d7 << 4));
            d5 = pb_swap32(d5);
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d0));
            if (w2 != 0u) {
                d0 = set_word(d0, (uint16_t)((uint16_t)d6 << 4));
                d5 = pb_swap32(d5);
                d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d0));
            } else {
                d5 = pb_swap32(d5);
            }
        } else if (w2 != 0u) {
            d0 = set_word(d0, (uint16_t)((uint16_t)d6 << 4));
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d0));
        }

        d5 &= 0x0FFF0FFFu;                          /* 0x065446 / 0x065498 / 0x0654DE / 0x06552E */
        do {
            d1 = set_word(d1, (uint16_t)d6);
            d2 = set_word(d2, (uint16_t)d5);
            d5 = pb_swap32(d5);
            do {
                d0 = rd32(m, a0); a0 += 4u;
                if (d0 != 0u) {
                    wr16(m, a6, (uint16_t)d0); a6 += 2u;
                    wr16(m, a6, 0u); a6 += 2u;
                    wr16(m, a6, (uint16_t)d5); a6 += 2u;
                    wr16(m, a6, (uint16_t)d2); a6 += 2u;
                    d0 = pb_swap32(d0);
                    d0 = set_word(d0, (uint16_t)(d0 ^ d3));
                    wr16(m, a6, (uint16_t)d0); a6 += 2u;
                    a6 += 6u;
                }
                d2 = set_word(d2, (uint16_t)((w2 != 0u ? (uint16_t)d2 - (uint16_t)d4
                                                       : (uint16_t)d2 + (uint16_t)d4) & 0x0FFFu));
                d1 = set_word(d1, (uint16_t)d1 - 1u);
            } while ((uint16_t)d1 != 0xFFFFu);
            d5 = set_word(d5, (uint16_t)((w1 != 0u ? (uint16_t)d5 - (uint16_t)d4
                                                   : (uint16_t)d5 + (uint16_t)d4) & 0x0FFFu));
            d5 = pb_swap32(d5);
            d7 = set_word(d7, (uint16_t)d7 - 1u);
        } while ((uint16_t)d7 != 0xFFFFu);
    } else {
        /* 0x065566..0x065790: scaled grid */
        d5 = d6;                                    /* 0x065566 */
        d6 = set_word(d6, (uint16_t)(d6 << 8));     /* 0x065568 */
        d6 >>= 8u;                                  /* 0x06556A */
        d6 = set_word(d6, (uint16_t)(d6 & 0xFFF0u)); /* 0x06556C */
        a3 = (uint32_t)(int32_t)(int16_t)d6;        /* 0x065570 movea.w d6, a3 */
        d5 &= 0x00FF00FFu;                          /* 0x065572 */
        d4 = pb_swap32(d5);                         /* 0x065578..0x06557A */
        d5 = (uint32_t)(int32_t)(int16_t)d5;        /* 0x06557C */
        d4 = (uint32_t)(int32_t)(int16_t)d4;        /* 0x06557E */
        d5 = (d5 & 0xFFFFFF00u) | (uint8_t)(~d5);   /* 0x065580 */
        d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(~d4);   /* 0x065582 */
        d5 = set_word(d5, (uint16_t)d5 + 1u);       /* 0x065584 */
        d4 = set_word(d4, (uint16_t)d4 + 1u);       /* 0x065586 */
        d3 = 0x80000000u | rd16(m, a4); a4 += 2u;   /* 0x065588..0x065594 */
        d2 = 0x80000000u | rd16(m, a4); a4 += 2u;   /* 0x06558C..0x065596 */

        d1 = set_word(d1, rd16(m, a4)); a4 += 2u;   /* 0x065598 */
        d1 = pb_ror32(d1, 8u);                      /* 0x06559A */
        w1 = rd16(m, a4); a4 += 2u;                 /* 0x06559C */
        d1 = set_word(d1, w1);
        d1 = pb_ror32(d1, 1u);                      /* 0x0655A2 / 0x065618 */
        w2 = rd16(m, a4); a4 += 2u;                 /* 0x0655A4 / 0x06561A */
        d1 = set_word(d1, w2);
        d1 = pb_rol32(d1, 1u);
        d1 = pb_rol32(d1, 8u);
        d1 = set_word(d1, (uint16_t)(d1 & 0x03FFu));

        push_word(m, r, (uint16_t)d7);              /* 0x0655B2 / 0x065628 / 0x0656A0 / 0x065718 */
        if (w1 != 0u) {
            d0 = (uint32_t)(uint16_t)d5 * (uint32_t)(uint16_t)d7;
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 8u) >> 4);
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d0));
        }
        d7 = pb_swap32(d7);
        if (w2 != 0u) {
            d0 = (uint32_t)(uint16_t)d4 * (uint32_t)(uint16_t)d7;
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 8u) >> 4);
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d0));
        }
        d3 = set_word(d3, (uint16_t)(d3 & 0x0FFFu));
        d2 = set_word(d2, (uint16_t)(d2 & 0x0FFFu));
        d5 = pb_swap32(pb_ror32(d5, 4u));
        d4 = pb_swap32(pb_ror32(d4, 4u));
        a1 = d5;
        a2 = d2;

        for (;;) {
            d6 = pb_swap32(a2);
            d2 = a2;
            d5 = set_word(d5, (uint16_t)d7);
            do {
                d0 = rd32(m, a0); a0 += 4u;
                if (d0 != 0u) {
                    wr16(m, a6, (uint16_t)d0); a6 += 2u;
                    wr16(m, a6, (uint16_t)a3); a6 += 2u;
                    wr16(m, a6, (uint16_t)d3); a6 += 2u;
                    wr16(m, a6, (uint16_t)d2); a6 += 2u;
                    d0 = pb_swap32(d0);
                    d0 = set_word(d0, (uint16_t)(d0 ^ d1));
                    wr16(m, a6, (uint16_t)d0); a6 += 2u;
                    a6 += 6u;
                }
                d0 = pb_swap32(d4);
                if (w2 != 0u) {
                    uint16_t orig = (uint16_t)d6;
                    d6 = set_word(d6, (uint16_t)(orig - (uint16_t)d4));
                    if (orig < (uint16_t)d4) {
                        d0 = set_word(d0, (uint16_t)d0 + 1u);
                    }
                    d2 = set_word(d2, (uint16_t)(((uint16_t)d2 - (uint16_t)d0) & 0x0FFFu));
                } else {
                    uint32_t sum = (uint32_t)(uint16_t)d6 + (uint32_t)(uint16_t)d4;
                    d6 = set_word(d6, (uint16_t)sum);
                    if (sum > 0xFFFFu) {
                        d0 = set_word(d0, (uint16_t)d0 + 1u);
                    }
                    d2 = set_word(d2, (uint16_t)(((uint16_t)d2 + (uint16_t)d0) & 0x0FFFu));
                }
                d5 = set_word(d5, (uint16_t)d5 - 1u);
            } while ((uint16_t)d5 != 0xFFFFu);

            d0 = pb_swap32(a1);
            d3 = pb_swap32(d3);
            if (w1 != 0u) {
                uint16_t orig = (uint16_t)d3;
                d3 = set_word(d3, (uint16_t)(orig - (uint16_t)a1));
                if (orig < (uint16_t)a1) {
                    d0 = set_word(d0, (uint16_t)d0 + 1u);
                }
                d3 = pb_swap32(d3);
                d3 = set_word(d3, (uint16_t)(((uint16_t)d3 - (uint16_t)d0) & 0x0FFFu));
            } else {
                uint32_t sum = (uint32_t)(uint16_t)d3 + (uint32_t)(uint16_t)a1;
                d3 = set_word(d3, (uint16_t)sum);
                if (sum > 0xFFFFu) {
                    d0 = set_word(d0, (uint16_t)d0 + 1u);
                }
                d3 = pb_swap32(d3);
                d3 = set_word(d3, (uint16_t)(((uint16_t)d3 + (uint16_t)d0) & 0x0FFFu));
            }
            {
                uint16_t rem = (uint16_t)(rd16(m, r->a[7]) - 1u);
                wr16(m, r->a[7], rem);
                if ((int16_t)rem < 0) {
                    r->a[7] += 2u;                  /* 0x065614 / 0x065694 / 0x06570C / 0x06578E */
                    break;
                }
            }
        }
    }

    *a0p = a0; *a1p = a1; *a2p = a2; *a3p = a3; *a4p = a4; *a6p = a6;
    *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4; *d5p = d5; *d6p = d6; *d7p = d7;
}

int Pb_065294(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t max_cnt;
        uint16_t cnt_off;
        uint16_t ptr_off;
        uint32_t ret_pc;
    } buckets[8] = {
        { 0x0030u, 0x1E04u, 0x1E22u, 0x000652BEu },
        { 0x0020u, 0x1E02u, 0x1E1Eu, 0x000652E6u },
        { 0x0020u, 0x1E00u, 0x1E1Au, 0x0006530Eu },
        { 0x0020u, 0x1DFEu, 0x1E16u, 0x00065336u },
        { 0x0040u, 0x1DFCu, 0x1E12u, 0x0006535Eu },
        { 0x0040u, 0x1DFAu, 0x1E0Eu, 0x00065386u },
        { 0x0020u, 0x1DF8u, 0x1E0Au, 0x000653AEu },
        { 0x0020u, 0x1DF6u, 0x1E06u, 0x000653D6u },
    };
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3], a4 = r->a[4], a6;

    /* 0x065294 movem.l d0-d7/a0-a4/a6, -(a7) */
    push_long(m, r, r->a[6]);
    for (int i = 4; i >= 0; i--) push_long(m, r, r->a[i]);
    for (int i = 7; i >= 0; i--) push_long(m, r, r->d[i]);

    a6 = rd32(m, a5 + 0x1DE6u);                    /* 0x065298 */

    for (int b = 0; b < 8; b++) {
        d7 = set_word(d7, (uint16_t)(buckets[b].max_cnt - rd16(m, a5 + buckets[b].cnt_off)));
        if ((uint16_t)d7 != 0u) {
            d7 = set_word(d7, (uint16_t)d7 - 1u);
            a4 = rd32(m, a5 + buckets[b].ptr_off);
            push_word(m, r, (uint16_t)d7);
            for (;;) {
                push_long(m, r, buckets[b].ret_pc); /* pea <ret>(pc) */
                a0 = rd32(m, a4);
                a4 += 4u;
                d7 = rd32(m, a0);
                a0 += 4u;
                if (d7 == 0u) {
                    pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
                } else {
                    pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                                  &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
                }
                r->a[7] += 4u;                      /* sub rts */
                {
                    uint16_t rem = (uint16_t)(rd16(m, r->a[7]) - 1u);
                    wr16(m, r->a[7], rem);
                    if ((int16_t)rem < 0) {
                        r->a[7] += 2u;              /* addq.w #2, a7 */
                        break;
                    }
                }
            }
        }
    }

    wr32(m, a5 + 0x1DE6u, a6);                      /* 0x0653DC */
    r->a[7] += 56u;                                 /* 0x0653E0 movem.l (a7)+, d0-d7/a0-a4/a6 */
    r->a[7] += 4u;                                  /* 0x0653E4 rts */
    return 0;
}
