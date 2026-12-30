/* ROM 0x0B32D8: sweep board A4 in four scan orders via 0x0B342C to propagate support flags and count supported colors in 0x41CDB8/0x41CDC0. */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute grid slot address A1 = A4 + ((D2.b * width + D1.b) << 4). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)(int16_t)(int8_t)r->d[1];  /* 0x0B4CC2 ext.w d1 */
    uint16_t d2w = (uint16_t)(int16_t)(int8_t)r->d[2];  /* 0x0B4CC4 ext.w d2 */
    uint32_t d5 = (uint32_t)rd8(m, 0x0041F828u);        /* 0x0B4CC6..0x0B4CC8 */
    uint32_t prod;

    push_long(m, r, r->d[5]);                           /* 0x0B4CBE movem.l d5,-(a7) */
    prod = (uint32_t)d2w * d5;                          /* 0x0B4CCE mulu.w d5,d2 */
    d2w = (uint16_t)(prod + d1w);                       /* 0x0B4CD0 add.w d1,d2 */
    d2w = (uint16_t)(d2w << 4);                         /* 0x0B4CD2 lsl.w #4,d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(prod, d2w);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)d2w; /* 0x0B4CD4..0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                         /* 0x0B4CD8 movem.l (a7)+,d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor slot A2 of grid cell A1 in hex direction D0.b; returns color in D1.b (0xFF if out of bounds). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint16_t d0w;
    uint8_t d1b, d2b;
    int odd_parity;

    r->a[7] -= 12u;                                     /* 0x0B1494 movem.l d0/d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, a1);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {          /* 0x0B1498..0x0B14B2 */
        odd_parity = ((rd8(m, a1 + 5u) & 0x01u) != 0u);
    } else {
        odd_parity = ((rd8(m, a1 + 5u) & 0x01u) == 0u);
    }
    a2 = odd_parity ? 0x000B1500u : 0x000B150Cu;        /* 0x0B14B4..0x0B14BC */

    d0w = (uint16_t)(int16_t)(int8_t)r->d[0];           /* 0x0B14C2 ext.w d0 */
    d1b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(d0w * 2));
    d2b = rd8(m, a2 + 1u + (uint32_t)(int32_t)(int16_t)(d0w * 2));
    d1b = (uint8_t)(d1b + rd8(m, a1 + 4u));
    d2b = (uint8_t)(d2b + rd8(m, a1 + 5u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    if (d2b >= 0x0Fu || (d2b & 0x80u) != 0u || (d1b & 0x80u) != 0u || d1b >= rd8(m, 0x0041F828u)) {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
        r->a[2] = a2;
    } else {
        push_long(m, r, 0x000B14EEu);
        sub_0B4CBE(m, r);
        a2 = r->a[1];
        r->a[2] = a2;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 2u);
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B342C: check if grid bubble at A1 is supported by ceiling or any marked neighbor. */
static int sub_0B342C(const f3mem_t *m, f3regs_t *r)
{
    static const uint8_t dirs[6] = { 0u, 5u, 1u, 4u, 2u, 3u };
    static const uint32_t rets[6] = {
        0x000B3464u, 0x000B347Cu, 0x000B3492u, 0x000B34A8u, 0x000B34BEu, 0x000B34D4u
    };
    uint32_t a1 = r->a[1];
    int i;

    if ((rd8(m, a1 + 1u) & 0x80u) != 0u
        || (rd8(m, a1 + 1u) & 0x40u) != 0u
        || rd8(m, a1 + 2u) == 0xFFu
        || rd8(m, a1 + 5u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    if (rd8(m, a1 + 5u) >= 0x0Eu) {
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u));
        r->a[7] += 4u;
        return 0;
    }

    for (i = 0; i < 6; i++) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | dirs[i];
        push_long(m, r, rets[i]);
        sub_0B1494(m, r);
        if ((uint8_t)r->d[1] != 0xFFu && (rd8(m, r->a[2] + 1u) & 0x80u) != 0u) {
            if ((rd8(m, a1) & 0x80u) == 0u) {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u));
            } else {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x40u));
            }
            break;
        }
    }

    r->a[7] += 4u;
    return 0;
}

int Pb_0B32D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1, a3;
    uint16_t d0w, d1w, d2w;

    a1 = a4;                                            /* 0x0B32D8 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B32DA */
    for (;;) {                                          /* 0x0B32E0..0x0B32F2 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu)
            break;
    }

    d0w = (uint16_t)(rd16(m, 0x0041F788u) << 4);        /* 0x0B32F6..0x0B32FE */
    r->d[0] = set_word(r->d[0], d0w);
    a1 = a4 + (uint32_t)(int32_t)(int16_t)d0w;          /* 0x0B3300 */
    d1w = rd16(m, 0x0041F788u);                         /* 0x0B3302 */
    for (;;) {                                          /* 0x0B3308..0x0B331A */
        r->d[1] = set_word(r->d[1], d1w);
        r->a[1] = a1;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, a1);
        push_long(m, r, 0x000B3310u);
        sub_0B342C(m, r);
        r->d[1] = rd32(m, r->a[7] + 0u);
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a1 -= 0x10u;
        d1w = (uint16_t)((uint16_t)r->d[1] - 1u);
        if (d1w == 0xFFFFu)
            break;
    }

    d0w = rd16(m, 0x0041F788u);                         /* 0x0B331E..0x0B3336 */
    d2w = (uint16_t)(int16_t)(int8_t)rd8(m, 0x0041F828u);
    d0w = (uint16_t)((d0w - d2w + 1u) << 4);
    r->d[0] = set_word(r->d[0], d0w);
    a1 = a4 + (uint32_t)(int32_t)(int16_t)d0w;
    d2w = 0x0Eu;                                        /* 0x0B3338 */
    for (;;) {                                          /* 0x0B333C..0x0B3372 */
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, a1);
        d1w = (uint16_t)((int16_t)(int8_t)rd8(m, 0x0041F828u) - 1);
        for (;;) {
            r->d[1] = set_word(r->d[1], d1w);
            r->a[1] = a1;
            push_long(m, r, r->d[1]);
            push_long(m, r, 0x000B3354u);
            sub_0B342C(m, r);
            a1 += 0x10u;
            r->d[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            d1w = (uint16_t)((uint16_t)r->d[1] - 1u);
            if (d1w == 0xFFFFu)
                break;
        }
        r->d[2] = rd32(m, r->a[7] + 0u);
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d1w = (uint16_t)((uint16_t)(int16_t)(int8_t)rd8(m, 0x0041F828u) << 4);
        a1 -= (uint32_t)(int32_t)(int16_t)d1w;
        d2w = (uint16_t)((uint16_t)r->d[2] - 1u);
        if (d2w == 0xFFFFu)
            break;
    }

    a1 = a4;                                            /* 0x0B3376 */
    d1w = rd16(m, 0x0041F788u);                         /* 0x0B3378 */
    for (;;) {                                          /* 0x0B337E..0x0B3390 */
        r->d[1] = set_word(r->d[1], d1w);
        r->a[1] = a1;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, a1);
        push_long(m, r, 0x000B3386u);
        sub_0B342C(m, r);
        r->d[1] = rd32(m, r->a[7] + 0u);
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a1 += 0x10u;
        d1w = (uint16_t)((uint16_t)r->d[1] - 1u);
        if (d1w == 0xFFFFu)
            break;
    }

    d2w = (uint16_t)(((int16_t)(int8_t)rd8(m, 0x0041F828u) - 1) << 4); /* 0x0B3394..0x0B33A4 */
    a1 = a4 + (uint32_t)(int32_t)(int16_t)d2w;
    d2w = 0x0Eu;                                        /* 0x0B33A6 */
    for (;;) {                                          /* 0x0B33AA..0x0B33E0 */
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, a1);
        d1w = (uint16_t)((int16_t)(int8_t)rd8(m, 0x0041F828u) - 1);
        for (;;) {
            r->d[1] = set_word(r->d[1], d1w);
            r->a[1] = a1;
            push_long(m, r, r->d[1]);
            push_long(m, r, 0x000B33C2u);
            sub_0B342C(m, r);
            a1 -= 0x10u;
            r->d[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            d1w = (uint16_t)((uint16_t)r->d[1] - 1u);
            if (d1w == 0xFFFFu)
                break;
        }
        r->d[2] = rd32(m, r->a[7] + 0u);
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d1w = (uint16_t)((uint16_t)(int16_t)(int8_t)rd8(m, 0x0041F828u) << 4);
        a1 += (uint32_t)(int32_t)(int16_t)d1w;
        d2w = (uint16_t)((uint16_t)r->d[2] - 1u);
        if (d2w == 0xFFFFu)
            break;
    }
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    a3 = 0x0041CDB8u;                                   /* 0x0B33E4 */
    a1 = a4;                                            /* 0x0B33EA */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B33EC */
    for (;;) {                                          /* 0x0B33F2..0x0B3418 */
        if ((rd8(m, a1 + 1u) & 0x40u) != 0u) {
            uint8_t col = rd8(m, a1 + 2u);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | col;
            if (col != 0u && col < 9u) {
                int16_t idx = (int16_t)(int8_t)col - 1;
                r->d[1] = set_word(r->d[1], (uint16_t)idx);
                wr8(m, a3 + (uint32_t)(int32_t)idx, (uint8_t)(rd8(m, a3 + (uint32_t)(int32_t)idx) + 1u));
            }
        }
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], d0w);

    a1 = 0x0041CDC0u;                                   /* 0x0B341C */
    wr32(m, a1, rd32(m, a3));                           /* 0x0B3422 */
    wr32(m, a1 + 4u, rd32(m, a3 + 4u));                 /* 0x0B3424 */
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x0B342A rts */
    return 0;
}
