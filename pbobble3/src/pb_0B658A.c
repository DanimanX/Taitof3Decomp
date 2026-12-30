/* ROM 0x0B658A: advance name-entry done delay timer (0x41F7FC, 60 frames) then draw ranking table via 0B662E/0B6644. */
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
            d1w = (uint16_t)(rd16(m, a2 + 0u) - 0x10u); /* 0x0B66D6..0x0B66E2 */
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

int Pb_0B658A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t timer = (uint16_t)(rd16(m, 0x0041F7FCu) + 1u); /* 0x0B658A */

    wr16(m, 0x0041F7FCu, timer);
    if (timer >= 0x003Cu) {                             /* 0x0B6592..0x0B659A */
        wr16(m, 0x0041F7FCu, 0u);                       /* 0x0B659C */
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
