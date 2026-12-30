/* ROM 0x0B65A4: process name-entry initials input, draw cursor and countdown timer, advance state on confirm/timeout, and draw ranking table. */
#include "pb_auto.h"

/* ROM 0x0AB2CA: draw score digits at (D0.w, D1.w) for entry A2 via Pb_0AB2D2 and Pb_0AB596. */
static int sub_0AB2CA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000AB2CEu);                       /* 0x0AB2CA bsr.w $ab2d2 */
    Pb_0AB2D2(m, r);
    return Pb_0AB596(m, r);                             /* 0x0AB2CE bra.w $ab596 */
}

static void draw_spr_2a70(const f3mem_t *m, f3regs_t *r, uint32_t spr,
                          uint16_t pal, uint16_t x, uint16_t y, uint32_t ret_2a70)
{
    push_word(m, r, 0x0000u);
    push_word(m, r, pal);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0x0000u);
    push_long(m, r, spr);
    push_long(m, r, ret_2a70);
    Pb_002A70(m, r);
    r->a[7] += 14u;
}

/* ROM 0x0B6F9C: store character at index 0x41F86E from table 0x0B6F2E into active name slot in A1. */
static int sub_0B6F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t rank_off = (uint16_t)(((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4);
    uint16_t ch_off = (uint16_t)(rd8(m, 0x0041F86Fu) + 5u);
    uint8_t idx = rd8(m, 0x0041F86Eu);
    uint8_t ch = rd8(m, 0x000B6F2Eu + idx);

    push_long(m, r, a1);                                /* 0x0B6F9C movem.l a1, -(a7) */
    a1 += (uint32_t)(int32_t)(int16_t)rank_off;
    a1 += (uint32_t)(int32_t)(int16_t)ch_off;
    wr8(m, a1, ch);                                     /* 0x0B6FCC */
    r->d[0] = ch;
    r->a[1] = rd32(m, r->a[7]);                         /* 0x0B6FCE movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B6FD2 rts */
    return 0;
}

/* ROM 0x0B6F58: sync alphabet cursor 0x41F86E to current char in slot. */
static int sub_0B6F58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t rank_off = (uint16_t)(((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4);
    uint16_t ch_off = (uint16_t)(rd8(m, 0x0041F86Fu) + 5u);
    uint8_t ch;
    uint16_t d1w = 0u;

    push_long(m, r, a1);
    a1 += (uint32_t)(int32_t)(int16_t)rank_off;
    a1 += (uint32_t)(int32_t)(int16_t)ch_off;
    ch = rd8(m, a1);
    while (d1w < 0x27u) {
        if (rd8(m, 0x000B6F2Eu + d1w) == ch) {
            break;
        }
        d1w++;
    }
    if (d1w >= 0x27u) {
        d1w = 0u;
    }
    wr8(m, 0x0041F86Eu, (uint8_t)d1w);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B7012: censor banned 3-letter words in active entry to "PB3". */
static int sub_0B7012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv = r->a[7] - 12u;
    uint32_t a1 = (rd16(m, 0x0041F76Cu) == 1u) ? 0x0041EFF0u : 0x0041F040u;
    uint16_t off = (uint16_t)((((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4) + 5u);
    uint32_t a0 = 0x000B7088u;
    uint16_t d0w = (uint16_t)(rd16(m, a0) - 1u);

    r->a[7] = sv;
    wr32(m, sv + 0u, r->d[0]);
    wr32(m, sv + 4u, r->a[0]);
    wr32(m, sv + 8u, r->a[1]);

    a1 += (uint32_t)(int32_t)(int16_t)off;
    a0 += 2u;
    do {
        uint8_t b = rd8(m, a0);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        if (rd8(m, a1) == b) {
            b = rd8(m, a0 + 1u);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
            if (rd8(m, a1 + 1u) == b) {
                b = rd8(m, a0 + 2u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
                if (rd8(m, a1 + 2u) == b) {
                    wr8(m, a1 + 0u, 0x50u);
                    wr8(m, a1 + 1u, 0x42u);
                    wr8(m, a1 + 2u, 0x33u);
                    break;
                }
            }
        }
        a0 += 4u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->d[0] = rd32(m, sv + 0u);
    r->a[0] = rd32(m, sv + 4u);
    r->a[1] = rd32(m, sv + 8u);
    r->a[7] = sv + 12u;
    r->a[7] += 4u;
    return 0;
}

static void step_alphabet(const f3mem_t *m, int8_t dir)
{
    uint8_t idx = rd8(m, 0x0041F86Eu);
    if (dir > 0) {
        idx = (uint8_t)(idx + 1u);
        if (idx >= 0x26u) {
            idx = 0u;
        }
    } else {
        idx = (idx == 0u) ? 0x25u : (uint8_t)(idx - 1u);
    }
    wr8(m, 0x0041F86Eu, idx);
}

/* ROM 0x0B6E12: poll player input to cycle/confirm name-entry letters in A1; returns D0.w = 1 when 3 letters confirmed. */
static int sub_0B6E12(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                    /* 0x0B6E12..0x0B6E44 */
        wr8(m, 0x0041F832u, rd8(m, 0x00407955u));
        wr8(m, 0x0041F831u, rd8(m, 0x00407954u));
    } else {
        wr8(m, 0x0041F832u, rd8(m, 0x00407959u));
        wr8(m, 0x0041F831u, rd8(m, 0x00407958u));
    }

    uint8_t edge = rd8(m, 0x0041F832u);
    if ((edge & 0x10u) != 0u) {                         /* 0x0B6E46..0x0B6E4E */
        push_long(m, r, 0x000B6FEEu);                   /* 0x0B6FEC bsr.b $b6f9c */
        sub_0B6F9C(m, r);
        uint8_t pos = (uint8_t)(rd8(m, 0x0041F86Fu) + 1u); /* 0x0B6FEE */
        wr8(m, 0x0041F86Fu, pos);
        if (pos >= 3u) {                                /* 0x0B6FF6..0x0B6FFE */
            push_long(m, r, 0x000B7004u);               /* 0x0B7000 bsr.w $b7012 */
            sub_0B7012(m, r);
            r->d[0] = set_word(r->d[0], 1u);            /* 0x0B7004 */
            r->a[7] += 4u;                              /* 0x0B7008 rts */
            return 0;
        }
        push_long(m, r, 0x000B700Au);                   /* 0x0B700A bsr.w $b6f58 */
        sub_0B6F58(m, r);
        r->d[0] &= 0xFFFF0000u;                         /* 0x0B700E clr.w d0 */
        r->a[7] += 4u;                                  /* 0x0B7010 rts */
        return 0;
    }

    if ((edge & 0x08u) != 0u) {                         /* 0x0B6E52..0x0B6E5A */
        step_alphabet(m, 1);
    } else if ((edge & 0x04u) != 0u) {                  /* 0x0B6E5C..0x0B6E64 */
        step_alphabet(m, -1);
    }

    uint8_t held = rd8(m, 0x0041F831u);
    if ((held & 0x08u) != 0u) {                         /* 0x0B6E66..0x0B6E6E */
        uint8_t rep = (uint8_t)(rd8(m, 0x0041F87Du) + 1u);
        if (rep >= 0x1Eu) {
            wr8(m, 0x0041F87Du, 0x1Eu);
            if ((rd8(m, 0x0041F84Cu) & 0x01u) == 0u) {
                step_alphabet(m, 1);
            }
        } else {
            wr8(m, 0x0041F87Du, rep);
        }
    } else if ((held & 0x04u) != 0u) {                  /* 0x0B6E70..0x0B6E78 */
        uint8_t rep = (uint8_t)(rd8(m, 0x0041F87Du) + 1u);
        if (rep >= 0x1Eu) {
            wr8(m, 0x0041F87Du, 0x1Eu);
            if ((rd8(m, 0x0041F84Cu) & 0x01u) == 0u) {
                step_alphabet(m, -1);
            }
        } else {
            wr8(m, 0x0041F87Du, rep);
        }
    } else {
        wr8(m, 0x0041F87Du, 0u);                        /* 0x0B6E7A */
    }

    push_long(m, r, 0x000B6EB4u);                       /* 0x0B6EB0 bsr.w $b6f9c */
    sub_0B6F9C(m, r);
    r->d[0] &= 0xFFFF0000u;                             /* 0x0B700E clr.w d0 */
    r->a[7] += 4u;                                      /* 0x0B7010 rts */
    return 0;
}

/* ROM 0x0B7094: draw underline cursor sprite 0x183A2 under active name-entry letter. */
static int sub_0B7094(const f3mem_t *m, f3regs_t *r)
{
    uint16_t off = (uint16_t)(((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4);
    uint32_t a1 = 0x000B6C08u + (uint32_t)(int32_t)(int16_t)off;
    uint16_t d2w = (uint16_t)((uint16_t)rd8(m, 0x0041F86Fu) << 4);
    uint16_t d0w = (uint16_t)(rd16(m, a1 + 0x0Cu) + d2w);
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0Eu) + 0x1Du);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2w;
    r->a[1] = a1;
    draw_spr_2a70(m, r, 0x000183A2u, 0x0128u, d0w, d1w, 0x000B70DEu);
    r->a[7] += 4u;                                      /* 0x0B70E2 rts */
    return 0;
}

/* ROM 0x0B6D6E: draw two-digit name-entry countdown timer (20..00 seconds from 0x41F7FC). */
static int sub_0B6D6E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t elapsed = rd16(m, 0x0041F7FCu);
    uint16_t d0w = (elapsed > 0x04B0u) ? 0u : (uint16_t)(0x04B0u - elapsed);
    uint16_t d1w = 0u;

    while (d0w >= 0x3Cu) {
        d0w = (uint16_t)(d0w - 0x3Cu);
        d1w = (uint16_t)(d1w + 1u);
    }
    if (d1w >= 0x14u) {
        d1w = 0x14u;
    }
    d0w = 0u;
    while (d1w >= 0x0Au) {
        d1w = (uint16_t)(d1w - 0x0Au);
        d0w = (uint16_t)(d0w + 1u);
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, r->d[1]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d0w + 0x30u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u);
    push_long(m, r, 0x000B6DBCu);
    Pb_0A9326(m, r);
    draw_spr_2a70(m, r, r->a[1], 0x0126u, 0x0120u, 0x0008u, 0x000B6DD8u);

    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[1] & 0xFFu) + 0x30u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u);
    push_long(m, r, 0x000B6DF0u);
    Pb_0A9326(m, r);
    draw_spr_2a70(m, r, r->a[1], 0x0126u, 0x0128u, 0x0008u, 0x000B6E0Cu);

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B6658: draw ranking table headers, 5 rank entries, stages, characters, scores and initials. */
static int sub_0B6658(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a2)
{
    uint16_t d0w = 0u;
    uint16_t d1w, d2w, d3w;
    uint32_t a1;

    do {                                                /* 0x0B665A..0x0B669C */
        uint32_t save_sp = r->a[7] - 8u;
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, (r->d[0] & 0xFFFF0000u) | d0w);
        wr32(m, save_sp + 4u, a2);

        a1 = rd32(m, a2 + (uint32_t)d0w * 4u);
        d1w = rd16(m, a1 + 0u);
        d2w = (uint16_t)(rd16(m, a1 + 2u) + rd16(m, 0x0041F816u));
        uint8_t typ = rd8(m, a1 + 4u);
        a1 += 5u;

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | typ;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        if (typ == 0u) {
            push_long(m, r, 0x000B6688u);
            Pb_0A9BF8(m, r);
        } else if (typ == 1u) {
            push_long(m, r, 0x000B6690u);
            Pb_0A9D4E(m, r);
        } else {
            push_long(m, r, 0x000B6680u);
            Pb_0A9DAA(m, r);
        }

        d0w = (uint16_t)(rd32(m, save_sp + 0u) + 1u);
        a2 = rd32(m, save_sp + 4u);
        r->a[7] = save_sp + 8u;
    } while (d0w < 0x16u);

    a2 = 0x000B6C08u;                                   /* 0x0B669E */
    d0w = 4u;                                           /* 0x0B66A4 */
    wr8(m, 0x0041F871u, 1u);                            /* 0x0B66A8 */

    do {                                                /* 0x0B66B0..0x0B6A5C */
        push_long(m, r, (r->d[0] & 0xFFFF0000u) | d0w);
        uint8_t stg = rd8(m, a0 + 4u);
        uint16_t mode = rd16(m, 0x0041F76Cu);
        uint8_t all_thresh = (mode == 1u) ? 0x1Fu : 0x0Bu;

        if (stg >= all_thresh) {                        /* 0x0B66B8..0x0B66D2 */
            d1w = (uint16_t)(rd16(m, a2 + 0u) - 0x10u);
            d2w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u));
            draw_spr_2a70(m, r, 0x00015402u, 0x0130u, d1w, d2w, 0x000B6704u);
            d1w = (uint16_t)(d1w + 0x10u);
            draw_spr_2a70(m, r, 0x00015470u, 0x0130u, d1w, d2w, 0x000B672Au);
            d1w = (uint16_t)(d1w + 0x10u);
            draw_spr_2a70(m, r, 0x00015470u, 0x0130u, d1w, d2w, 0x000B6750u);
            a1 = 0x00015470u;
        } else {                                        /* 0x0B67B8..0x0B6840 */
            d3w = 0u;
            while (stg >= 0x0Au) {
                stg = (uint8_t)(stg - 0x0Au);
                d3w = (uint16_t)(d3w + 1u);
            }
            d1w = rd16(m, a2 + 0u);
            d2w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u));
            if (d3w != 0u) {
                uint32_t sv = r->a[7] - 12u;
                r->a[7] = sv;
                wr32(m, sv + 0u, (r->d[0] & 0xFFFFFF00u) | stg);
                wr32(m, sv + 4u, set_word(r->d[1], d1w));
                wr32(m, sv + 8u, set_word(r->d[2], d2w));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d3w + 0x30u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                push_long(m, r, 0x000B67EEu);
                Pb_0A9326(m, r);
                r->d[0] = rd32(m, sv + 0u);
                r->d[1] = rd32(m, sv + 4u);
                r->d[2] = rd32(m, sv + 8u);
                r->a[7] = sv + 12u;
                draw_spr_2a70(m, r, r->a[1], 0x0130u, d1w, d2w, 0x000B680Au);
            }
            d1w = (uint16_t)(d1w + 0x10u);
            {
                uint32_t sv = r->a[7] - 12u;
                r->a[7] = sv;
                wr32(m, sv + 0u, (r->d[0] & 0xFFFFFF00u) | stg);
                wr32(m, sv + 4u, set_word(r->d[1], d1w));
                wr32(m, sv + 8u, set_word(r->d[2], d2w));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(stg + 0x30u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                push_long(m, r, 0x000B6824u);
                Pb_0A9326(m, r);
                r->d[0] = rd32(m, sv + 0u);
                r->d[1] = rd32(m, sv + 4u);
                r->d[2] = rd32(m, sv + 8u);
                r->a[7] = sv + 12u;
                draw_spr_2a70(m, r, r->a[1], 0x0130u, d1w, d2w, 0x000B6840u);
            }
            a1 = r->a[1];
        }

        {                                               /* 0x0B6844..0x0B68B8 character portrait */
            uint16_t ch_idx = rd8(m, a0 + 8u);
            d2w = rd16(m, 0x000B6A82u + (uint32_t)ch_idx * 2u);
            a1 = rd32(m, 0x000B6A62u + (uint32_t)ch_idx * 4u);
            d0w = rd16(m, a2 + 4u);
            d1w = rd16(m, a2 + 6u);
            uint32_t sv = r->a[7] - 12u;
            r->a[7] = sv;
            wr32(m, sv + 0u, set_word(r->d[0], d0w));
            wr32(m, sv + 4u, set_word(r->d[1], d1w));
            wr32(m, sv + 8u, set_word(r->d[2], d2w));
            draw_spr_2a70(m, r, 0x0001F06Au, 0x0166u,
                          (uint16_t)(d0w - 8u),
                          (uint16_t)(d1w - 8u + rd16(m, 0x0041F816u)),
                          0x000B6894u);
            d0w = (uint16_t)rd32(m, sv + 0u);
            d1w = (uint16_t)rd32(m, sv + 4u);
            d2w = (uint16_t)rd32(m, sv + 8u);
            r->a[7] = sv + 12u;
            d1w = (uint16_t)(d1w + rd16(m, 0x0041F816u));
            draw_spr_2a70(m, r, a1, d2w, d0w, d1w, 0x000B68B8u);
        }

        push_long(m, r, a2);                            /* 0x0B68BC..0x0B68D6 score */
        d0w = rd16(m, a2 + 8u);
        d1w = (uint16_t)(rd16(m, a2 + 10u) + rd16(m, 0x0041F816u));
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a0;
        push_long(m, r, 0x000B68D6u);
        sub_0AB2CA(m, r);
        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[2] = a2;

        d1w = rd16(m, a2 + 0x0Cu);                      /* 0x0B68DA..0x0B6A44 initials */
        d2w = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F816u));
        d3w = 0u;
        if (!(rd16(m, 0x0041F772u) == 0x0Bu && rd16(m, 0x0041F774u) == 1u &&
              rd8(m, 0x0041F871u) == rd8(m, 0x0041F870u))) {
            if (rd8(m, a0 + 5u) == 0x4Eu && rd8(m, a0 + 6u) == 0x41u &&
                rd8(m, a0 + 7u) == 0x4Bu) {
                d3w = 1u;
            }
        }
        for (uint32_t i = 0u; i < 3u; i++) {
            uint8_t ch = rd8(m, a0 + 5u + i);
            if (ch != 0u && ch != 0x20u) {
                uint32_t sv = r->a[7] - 16u;
                uint16_t pal = (d3w != 0u) ? 0x012Eu : 0x0130u;
                r->a[7] = sv;
                wr32(m, sv + 0u, (r->d[0] & 0xFFFFFF00u) | ch);
                wr32(m, sv + 4u, set_word(r->d[1], d1w));
                wr32(m, sv + 8u, set_word(r->d[2], d2w));
                wr32(m, sv + 12u, set_word(r->d[3], d3w));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                r->d[2] = set_word(r->d[2], d2w);
                r->d[3] = set_word(r->d[3], d3w);
                push_long(m, r, 0x000B6942u + i * 0x60u);
                Pb_0A9326(m, r);
                r->d[0] = rd32(m, sv + 0u);
                r->d[1] = rd32(m, sv + 4u);
                r->d[2] = rd32(m, sv + 8u);
                r->d[3] = rd32(m, sv + 12u);
                r->a[7] = sv + 16u;
                draw_spr_2a70(m, r, r->a[1], pal, d1w, d2w,
                              ((d3w != 0u) ? 0x000B6980u : 0x000B6962u) + i * 0x60u);
            }
            if (i < 2u) {
                d1w = (uint16_t)(d1w + 0x10u);
            }
        }

        d0w = (uint16_t)(rd32(m, r->a[7]) - 1u);        /* 0x0B6A44..0x0B6A5C */
        r->a[7] += 4u;
        wr8(m, 0x0041F871u, (uint8_t)(rd8(m, 0x0041F871u) + 1u));
        a0 += 0x10u;
        a2 += 0x10u;
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B6A60 rts */
    return 0;
}

/* partial 0x0B662E: draw 1P ranking table. */
static int sub_0B662E(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, 0x0041F76Cu, 1u);
    return sub_0B6658(m, r, 0x0041EFF0u, 0x000B6A92u);
}

/* 0x0B6644 (no capture reaches it yet, not counted): draw VS CPU ranking table. */
static int sub_0B6644(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, 0x0041F76Cu, 3u);
    return sub_0B6658(m, r, 0x0041F040u, 0x000B6AEAu);
}

int Pb_0B65A4(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = (rd16(m, 0x0041F76Cu) == 1u) ? 0x0041EFF0u : 0x0041F040u; /* 0x0B65A4..0x0B65B4 */
    push_long(m, r, 0x000B65BEu);                       /* 0x0B65BA bsr.w $b6e12 */
    sub_0B6E12(m, r);

    if ((uint16_t)r->d[0] == 0u) {                      /* 0x0B65BE..0x0B65C0 */
        push_long(m, r, 0x000B65C6u);                   /* 0x0B65C2 bsr.w $b7094 */
        sub_0B7094(m, r);
        push_long(m, r, 0x000B65CAu);                   /* 0x0B65C6 bsr.w $b6d6e */
        sub_0B6D6E(m, r);
        uint16_t timer = (uint16_t)(rd16(m, 0x0041F7FCu) + 1u); /* 0x0B65CA */
        wr16(m, 0x0041F7FCu, timer);
        if (timer >= 0x04B0u) {                         /* 0x0B65D2..0x0B65DA */
            push_long(m, r, 0x000B65E0u);               /* 0x0B65DC bsr.w $b7012 */
            sub_0B7012(m, r);
            wr16(m, 0x0041F7FCu, 0u);                   /* 0x0B65E0 */
            wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B65E6 */
        }
    } else {
        push_long(m, r, 0x000B65E0u);                   /* 0x0B65DC bsr.w $b7012 */
        sub_0B7012(m, r);
        wr16(m, 0x0041F7FCu, 0u);                       /* 0x0B65E0 */
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B65E6 */
    }

    r->d[0] &= 0xFFFF0000u;                             /* 0x0B65EE clr.w d0 */
    push_long(m, r, r->d[0]);                           /* 0x0B65F0 movem.l d0, -(a7) */
    if (rd16(m, 0x0041F76Cu) == 1u) {                   /* 0x0B65F4..0x0B65FC */
        push_long(m, r, 0x000B6608u);                   /* 0x0B6604 bsr.w $b662e */
        sub_0B662E(m, r);
    } else {
        push_long(m, r, 0x000B6602u);                   /* 0x0B65FE bsr.w $b6644 */
        sub_0B6644(m, r);
    }
    r->d[0] = rd32(m, r->a[7]);                         /* 0x0B6608 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B660C rts */
    return 0;
}
