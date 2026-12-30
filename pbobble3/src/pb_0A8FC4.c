/* ROM 0x0A8FC4: update and draw player playfield HUD, sprites, aim guide, and overlays for object A0 (two-branch order by 0x41F772). */
#include "pb_auto.h"

/* ROM 0x0A9E06: update and draw player meter/stock sprites using +0x80/+0x82/+0x9A/+0x9C(A0) and 0x41F7CA. */
static int sub_0A9E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sum = (uint32_t)rd16(m, a0 + 0x80u) + (uint32_t)rd16(m, a0 + 0x82u); /* 0x0A9E06..0x0A9E0A */
    uint16_t d0w = (sum > 0xFFFFu) ? 0xFFFFu : (uint16_t)sum; /* 0x0A9E0E..0x0A9E10 */
    uint16_t c9c = rd16(m, a0 + 0x9Cu);
    uint16_t d1w;

    if (d0w < c9c) {                                /* 0x0A9E14..0x0A9E18 */
        wr16(m, a0 + 0x9Cu, d0w);                   /* 0x0A9E1A */
        c9c = d0w;
    }
    wr16(m, a0 + 0x9Au, (uint16_t)(d0w - c9c));     /* 0x0A9E24..0x0A9E28 */
    if (rd16(m, a0 + 0x9Au) != 0u) {                /* 0x0A9E2C */
        wr16(m, a0 + 0x9Au, (uint16_t)(rd16(m, a0 + 0x9Au) - 1u)); /* 0x0A9E32 */
        wr16(m, a0 + 0x9Cu, (uint16_t)(rd16(m, a0 + 0x9Cu) + 1u)); /* 0x0A9E38 */
    }

    wr16(m, 0x0041F7CAu, 0u);                       /* 0x0A9E3E clr.w $41f7ca.l */
    d0w = rd16(m, a0 + 0x9Cu);                      /* 0x0A9E54 / 0x0A9EEC */

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0A9E44 */
        d1w = 0x0094u;                              /* 0x0A9E50 */
        if (d0w != 0u) {                            /* 0x0A9E58 */
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w >= 7u) { /* 0x0A9E5C..0x0A9E6C */
                d0w = (uint16_t)(d0w - 7u);         /* 0x0A9E6E */
                d1w = (uint16_t)(d1w - 8u);         /* 0x0A9E72 */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9E76 move.w $0.w, -(a7) */
                push_word(m, r, 0x0152u);           /* 0x0A9E7A */
                push_word(m, r, 0x00A3u);           /* 0x0A9E7E */
                push_word(m, r, d1w);               /* 0x0A9E82 */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9E84 move.w $0.w, -(a7) */
                push_long(m, r, 0x0000D798u);       /* 0x0A9E88 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9E94u);       /* 0x0A9E8E jsr $2a70.l */
                if (Pb_002A70(m, r) < 0) return -1;
                r->a[7] += 14u;                     /* 0x0A9E94 */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0A9E98 */
            }
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w != 0u) { /* 0x0A9EA2..0x0A9EB0 */
                d0w = (uint16_t)(d0w - 1u);         /* 0x0A9EB4 */
                d1w = (uint16_t)(d1w - 8u);         /* 0x0A9EB8 */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9EBC move.w $0.w, -(a7) */
                push_word(m, r, 0x0154u);           /* 0x0A9EC0 */
                push_word(m, r, 0x00A3u);           /* 0x0A9EC4 */
                push_word(m, r, d1w);               /* 0x0A9EC8 */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9ECA move.w $0.w, -(a7) */
                push_long(m, r, 0x0000D792u);       /* 0x0A9ECE */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9EDAu);       /* 0x0A9ED4 jsr $2a70.l */
                if (Pb_002A70(m, r) < 0) return -1;
                r->a[7] += 14u;                     /* 0x0A9EDA */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0A9EDE */
            }
        }
    } else {                                        /* 0x0A9EE8 (no capture reaches it yet, not counted) */
        d1w = 0x00A4u;
        if (d0w != 0u) {
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w >= 7u) {
                d0w = (uint16_t)(d0w - 7u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0152u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D798u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F28u);
                if (Pb_002A70(m, r) < 0) return -1;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w != 0u) {
                d0w = (uint16_t)(d0w - 1u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0154u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D792u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F6Cu);
                if (Pb_002A70(m, r) < 0) return -1;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0A9F7E rts */
    return 0;
}

/* partial 0x0B3CC6: raycast aim guide to find target bubble/ceiling. */
static int sub_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a2, a3, a4;
    uint16_t d0w, d1w, d2w;
    uint16_t m6e = rd16(m, 0x0041F76Eu);

    push_long(m, r, r->a[4]);                       /* 0x0B3CC6 movem.l d0-d2/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = r->a[0];
    a4 = r->a[4];
    if (m6e == 0u) {                                /* 0x0B3CCA */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001170C0u : 0x001172BCu;
    } else if (m6e == 1u) {                         /* 0x0B3CD4 */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00180404u : 0x00180600u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001540E4u : 0x001542E0u;
    }

    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    a2 = rd32(m, a2);
    d1w = 0u;

    for (;;) {
        d2w = rd16(m, a2);
        if ((int16_t)d2w < 0) {
            if (m6e == 0u || m6e == 1u) {
                wr16(m, 0x0041F78Cu, 0x2000u);
            } else {
                wr32(m, 0x0041F680u, 0xFFFFFFFFu);
                wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
            }
            goto done;
        }
        a3 = a4 + (uint32_t)(int32_t)(int16_t)d2w;
        if ((rd8(m, a3) & 0x80u) != 0u) {
            wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w);
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
            break;
        }
        d1w = (uint16_t)(d1w + 1u);
        a2 += 8u;
    }

    if (m6e == 0u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00132308u : 0x00132504u;
    } else if (m6e == 1u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001A4DDCu : 0x001A4FD8u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00167B9Cu : 0x00167D98u;
    }
    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
    a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w);
    a2 += (uint32_t)(uint16_t)(d1w * 10u);
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));
    d2w = rd16(m, a2);
    wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w);

done:
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B4EBE: advance fixed-point velocity of guide particle A0. */
static int sub_0B4EBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0, d1;

    d0 = rd32(m, a0 + 0x20u) & 0x7FFFFFFFu;
    d1 = rd32(m, a0 + 0x28u) + d0;
    wr32(m, a0 + 0x28u, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) - (uint16_t)(d1 >> 16)));
    }

    d0 = rd32(m, a0 + 0x24u) & 0x7FFFFFFFu;
    d1 = rd32(m, a0 + 0x2Cu) + d0;
    wr32(m, a0 + 0x2Cu, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x24u) & 0x80u) == 0u) {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) - (uint16_t)(d1 >> 16)));
    }

    r->d[0] = d0 & 0xFFFFu;
    r->d[1] = (d1 >> 16) | (d1 << 16);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B39F8: bounce guide particle A0 off playfield walls and ceiling. */
static int sub_0B39F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w = 0u;
    int16_t x, y, lim;

    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {
        d0w = (uint16_t)((rd8(m, 0x0041F828u) << 4) - 0x0018u);
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w < x) {
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    } else {
        d0w = 8u;
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w > x) {
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    }

    d0w = 0x000Eu;
    if (rd16(m, 0x0041F76Eu) != 0u && rd16(m, 0x0041F76Eu) != 1u) {
        d0w = (uint16_t)(d0w - 8u);
    }
    if ((rd8(m, a0 + 0x24u) & 0x80u) != 0u) {
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((int16_t)d0w > y) {
            wr16(m, a0 + 0x0Eu, d0w);
            wr8(m, a0 + 0x24u, (uint8_t)(rd8(m, a0 + 0x24u) ^ 0x80u));
            d1w = 2u;
        }
    } else {
        d0w = (uint16_t)(d0w + 0x00E0u);
        lim = (int16_t)d0w;
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((uint16_t)lim < (uint16_t)y) {
            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x80u));
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B4CBE: compute cell pointer A1 = A4 + (col + row * width) * 16. */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];
    int16_t row = (int16_t)(int8_t)r->d[2];
    uint16_t w = rd8(m, 0x0041F828u);
    uint16_t idx;

    push_long(m, r, r->d[5]);
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col);
    idx = (uint16_t)(idx << 4);
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B1494: look up neighbor cell color D1.b in direction D0.b around A1. */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t c, row;

    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u));
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)c;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) {
        push_long(m, r, 0x000B14EEu);
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u);
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B497A: draw aim guide dots when guide power-up active. */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t m72 = rd16(m, 0x0041F772u);
    uint32_t d0, d1;
    uint16_t cnt1, cnt0, d3w, x, y;
    uint8_t ang, b2;

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u) {      /* 0x0B497A */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) { /* 0x0B4986..0x0B49A0 */
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) { /* 0x0B49A4..0x0B49B0 */
        r->a[7] += 4u;
        return 0;
    }

    b2 = rd8(m, a0 + 0x10u);                        /* 0x0B49B4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 != rd8(m, a0 + 0x15u)) {                 /* 0x0B49B8 */
        uint16_t d0w;
        uint32_t d0l;
        wr8(m, a0 + 0x15u, b2);                     /* 0x0B49C0 */
        push_long(m, r, 0x000B49C8u);               /* 0x0B49C4 */
        sub_0B3CC6(m, r);
        d0w = rd16(m, 0x0041F78Cu);                 /* 0x0B49C8 */
        wr16(m, a0 + 0xB8u, d0w);                   /* 0x0B49CE */
        d0l = rd32(m, 0x0041F694u);                 /* 0x0B49D2 */
        r->d[0] = d0l;
        wr32(m, a0 + 0xBCu, d0l);                   /* 0x0B49D8 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u)); /* 0x0B49DC */
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);         /* 0x0B49E0 */

    push_long(m, r, r->a[4]);                       /* 0x0B49E4 movem.l d0-d4/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    ang = rd8(m, a0 + 0x10u);                       /* 0x0B49E8 */
    if ((int8_t)ang >= 0) {                         /* 0x0B49EC */
        int16_t off0 = (int16_t)(int8_t)(0x40u - ang) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0);
    } else {
        int16_t off0 = (int16_t)(int8_t)(ang + 0x40u) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0) | 0x80000000u;
    }

    a2 = 0x0041CC10u;                               /* 0x0B4A3C */
    wr32(m, a2 + 0x20u, d0);                        /* 0x0B4A42 */
    wr32(m, a2 + 0x28u, 0u);
    wr32(m, a2 + 0x24u, d1);                        /* 0x0B4A4A */
    wr32(m, a2 + 0x2Cu, 0u);
    wr8(m, a2, 0x80u);                              /* 0x0B4A52 */
    wr8(m, a2 + 1u, 0u);
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));       /* 0x0B4A5A */
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));       /* 0x0B4A60 */
    wr8(m, a0 + 0x88u, 0u);                         /* 0x0B4A66 */
    wr8(m, a0 + 0x89u, 0u);                         /* 0x0B4A6A */

    r->d[0] = d0;
    r->d[1] = 0x0000000Fu;                          /* 0x0B4A6E */
    r->a[1] = 0x0000A65Cu;
    r->a[2] = a2;

    for (cnt1 = 15u; ; cnt1--) {
        push_long(m, r, r->d[1]);                   /* 0x0B4A72 */
        if (rd8(m, a0 + 0x89u) == 0u) {             /* 0x0B4A76 */
            wr8(m, a0 + 0x89u, 1u);                 /* 0x0B4A7C */
            cnt0 = (uint16_t)((rd16(m, 0x0041F84Cu) >> 2) & 0x0Eu); /* 0x0B4A82..0x0B4A8A */
        } else {
            cnt0 = 15u;                             /* 0x0B4A90 */
        }
        r->d[0] = set_word(r->d[0], cnt0);

        for (;;) {
            push_long(m, r, r->a[2]);               /* 0x0B4A94 movem.l d0/a0/a2,-(a7) */
            push_long(m, r, r->a[0]);
            push_long(m, r, r->d[0]);
            r->a[0] = a2;                           /* 0x0B4A98 */
            push_long(m, r, 0x000B4A9Eu);           /* 0x0B4A9A */
            sub_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);           /* 0x0B4A9E */
            sub_0B39F8(m, r);
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B4AA2 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            wr16(m, a0 + 0xBAu, (uint16_t)(rd16(m, a0 + 0xBAu) - 1u)); /* 0x0B4AA6 */
            if (rd16(m, a0 + 0xBAu) == 0u) {        /* 0x0B4AAC */
                r->d[1] = rd32(m, r->a[7]);         /* 0x0B4C52 */
                r->a[7] += 4u;
                goto pop_all;
            }
            cnt0 = (uint16_t)(cnt0 - 1u);
            if (cnt0 == 0xFFFFu) {                  /* 0x0B4AB0 dbra d0 */
                r->d[0] = set_word(r->d[0], 0xFFFFu);
                break;
            }
            r->d[0] = set_word(r->d[0], cnt0);
        }

        if (rd8(m, a0 + 0x88u) < 2u) {              /* 0x0B4AB4..0x0B4ABA */
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u)); /* 0x0B4ABC */
        } else {
            uint8_t c2 = rd8(m, a0 + 2u);
            push_long(m, r, r->a[2]);               /* 0x0B4AC6 movem.l d1/a2,-(a7) */
            push_long(m, r, r->d[1]);
            if (rd16(m, 0x0041F78Cu) != 0x2000u) {  /* 0x0B4ACA */
                if (c2 == 0x21u || c2 == 0x22u) {   /* 0x0B4AD4..0x0B4AE2 */
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4AE4 */
                    r->d[0] &= 0xFFFFFF00u;         /* 0x0B4AEA */
                    for (;;) {
                        push_long(m, r, 0x000B4AF2u); /* 0x0B4AEC */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] < 9u) { /* 0x0B4AF2 */
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                } else {
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4B24 */
                    r->d[0] &= 0xFFFFFF00u;         /* 0x0B4B2A */
                    for (;;) {
                        push_long(m, r, 0x000B4B32u); /* 0x0B4B2C */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] == c2) { /* 0x0B4B32 */
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                }
            }
            if (c2 == 0x21u || c2 == 0x22u) {       /* 0x0B4B44..0x0B4B60 */
                d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
            } else {
                d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u); /* 0x0B4B64..0x0B4B6C */
            }
got_col:
            r->d[3] = set_word(r->d[3], d3w);
            r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x0B4B80 */
            r->a[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            x = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u);
            y = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u);
            r->d[1] = set_word(r->d[1], x);
            r->d[2] = set_word(r->d[2], y);
            push_word(m, r, 0u);                    /* 0x0B4BA0 */
            push_word(m, r, d3w);                   /* 0x0B4BA4 */
            push_word(m, r, y);                     /* 0x0B4BA6 */
            push_word(m, r, x);                     /* 0x0B4BA8 */
            push_word(m, r, 0u);                    /* 0x0B4BAA */
            push_long(m, r, 0x0001C93Eu);           /* 0x0B4BAE */
            push_long(m, r, 0x000B4BBAu);           /* 0x0B4BB4 */
            Pb_002A70(m, r);
            r->a[7] += 14u;                         /* 0x0B4BBA */
        }

        r->d[1] = rd32(m, r->a[7]);                 /* 0x0B4BBE */
        r->a[7] += 4u;
        if (cnt1 == 0u) {                           /* 0x0B4BC2 dbra d1 */
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(cnt1 - 1u));
    }

pop_all:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B4BC6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[7] += 4u;                                  /* 0x0B4BCA rts */
    return 0;
}

/* partial 0x0AFA34: win/character extra overlay (only active when +0x3F(A0) == 5 and bit 0 of 0x41F841 set). */
static int sub_0AFA34(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                       /* 0x0AFA34 */
    if (rd8(m, r->a[0] + 0x3Fu) == 5u && (rd8(m, 0x0041F841u) & 0x01u) != 0u) {
        /* 0x0AFA4E (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] = rd32(m, r->a[7]);                     /* 0x0AFB46 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AFB4A rts */
    return 0;
}

int Pb_0A8FC4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);

    if (st == 1u || st == 2u) {                     /* 0x0A8FC4..0x0A8FD6 */
        push_long(m, r, 0x000A9020u);               /* 0x0A901A jsr $a9e06.l */
        if (sub_0A9E06(m, r) < 0) return -1;
        push_long(m, r, 0x000A9026u);               /* 0x0A9020 jsr $acfda.l */
        if (Pb_0ACFDA(m, r) < 0) return -1;
        push_long(m, r, 0x000A902Cu);               /* 0x0A9026 jsr $abbf2.l */
        if (Pb_0ABBF2(m, r) < 0) return -1;
        push_long(m, r, 0x000A9030u);               /* 0x0A902C bsr.w $ad0ec */
        if (Pb_0AD0EC(m, r) < 0) return -1;
        push_long(m, r, 0x000A9036u);               /* 0x0A9030 jsr $abce6.l */
        if (Pb_0ABCE6(m, r) < 0) return -1;
        push_long(m, r, 0x000A903Cu);               /* 0x0A9036 jsr $b497a.l */
        if (sub_0B497A(m, r) < 0) return -1;
        push_long(m, r, 0x000A9042u);               /* 0x0A903C jsr $abdae.l */
        if (Pb_0ABDAE(m, r) < 0) return -1;
        push_long(m, r, 0x000A9048u);               /* 0x0A9042 jsr $acd18.l */
        if (Pb_0ACD18(m, r) < 0) return -1;
        push_long(m, r, 0x000A904Eu);               /* 0x0A9048 jsr $acfb6.l */
        if (Pb_0ACFB6(m, r) < 0) return -1;
        push_long(m, r, 0x000A9054u);               /* 0x0A904E jsr $afa34.l */
        if (sub_0AFA34(m, r) < 0) return -1;
        push_long(m, r, 0x000A905Au);               /* 0x0A9054 jsr $a9f80.l */
        if (Pb_0A9F80(m, r) < 0) return -1;
        r->a[7] += 4u;                              /* 0x0A905A rts */
        return 0;
    }

    push_long(m, r, 0x000A8FDEu);                   /* 0x0A8FD8 jsr $a9e06.l */
    if (sub_0A9E06(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FE4u);                   /* 0x0A8FDE jsr $acfda.l */
    if (Pb_0ACFDA(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FE8u);                   /* 0x0A8FE4 bsr.w $ad0ec */
    if (Pb_0AD0EC(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FEEu);                   /* 0x0A8FE8 jsr $abce6.l */
    if (Pb_0ABCE6(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FF4u);                   /* 0x0A8FEE jsr $b497a.l */
    if (sub_0B497A(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FFAu);                   /* 0x0A8FF4 jsr $abdae.l */
    if (Pb_0ABDAE(m, r) < 0) return -1;
    push_long(m, r, 0x000A9000u);                   /* 0x0A8FFA jsr $acd18.l */
    if (Pb_0ACD18(m, r) < 0) return -1;
    push_long(m, r, 0x000A9006u);                   /* 0x0A9000 jsr $acfb6.l */
    if (Pb_0ACFB6(m, r) < 0) return -1;
    push_long(m, r, 0x000A900Cu);                   /* 0x0A9006 jsr $abbf2.l */
    if (Pb_0ABBF2(m, r) < 0) return -1;
    push_long(m, r, 0x000A9012u);                   /* 0x0A900C jsr $afa34.l */
    if (sub_0AFA34(m, r) < 0) return -1;
    push_long(m, r, 0x000A9018u);                   /* 0x0A9012 jsr $a9f80.l */
    if (Pb_0A9F80(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x0A9018 rts */
    return 0;
}
