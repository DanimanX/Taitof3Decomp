/* ROM 0x0B2B7E: choose next bubble color for shooter A0 (scripted demo sequence, versus/pattern table, or random color on board). */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u;
    wr32(m, addr, d0);
    r->d[0] = (d0 >> 16) | (d0 << 16);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B4C5A: advance secondary RNG state at 0x41F74C. */
static int sub_0B4C5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    push_long(m, r, 0x000B4C60u);
    sub_000F1E(m, r);
    d0 = r->d[0];
    d0 = (d0 >> 16) | (d0 << 16);
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, 0x0041F84Cu)));
    d0 = (d0 >> 5) | (d0 << 27);
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, 0x004079DEu)));
    d0 += rd32(m, 0x0041F74Cu);
    d0 = (uint32_t)((int32_t)d0 * 7) + 5u;
    d0 = (uint32_t)(-(int32_t)d0);
    wr32(m, 0x0041F74Cu, d0);
    r->d[0] = d0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B4CBE: compute grid slot address A1 = A4 + ((D2.b * width + D1.b) << 4). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)(int16_t)(int8_t)r->d[1];
    uint16_t d2w = (uint16_t)(int16_t)(int8_t)r->d[2];
    uint32_t d5 = (uint32_t)rd8(m, 0x0041F828u);
    uint32_t prod;

    push_long(m, r, r->d[5]);
    prod = (uint32_t)d2w * d5;
    d2w = (uint16_t)(prod + d1w);
    d2w = (uint16_t)(d2w << 4);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(prod, d2w);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)d2w;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B1494: look up neighbor slot A2 of grid cell A1 in hex direction D0.b. */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint16_t d0w;
    uint8_t d1b, d2b;
    int odd_parity;

    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, a1);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {
        odd_parity = ((rd8(m, a1 + 5u) & 0x01u) != 0u);
    } else {
        odd_parity = ((rd8(m, a1 + 5u) & 0x01u) == 0u);
    }
    a2 = odd_parity ? 0x000B1500u : 0x000B150Cu;

    d0w = (uint16_t)(int16_t)(int8_t)r->d[0];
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

/* ROM 0x0B32D8: sweep board A4 in four scan orders via 0x0B342C and count supported colors. */
static int sub_0B32D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1, a3;
    uint16_t d0w, d1w, d2w;

    a1 = a4;
    d0w = rd16(m, 0x0041F788u);
    for (;;) {
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu)
            break;
    }

    d0w = (uint16_t)(rd16(m, 0x0041F788u) << 4);
    r->d[0] = set_word(r->d[0], d0w);
    a1 = a4 + (uint32_t)(int32_t)(int16_t)d0w;
    d1w = rd16(m, 0x0041F788u);
    for (;;) {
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

    d0w = rd16(m, 0x0041F788u);
    d2w = (uint16_t)(int16_t)(int8_t)rd8(m, 0x0041F828u);
    d0w = (uint16_t)((d0w - d2w + 1u) << 4);
    r->d[0] = set_word(r->d[0], d0w);
    a1 = a4 + (uint32_t)(int32_t)(int16_t)d0w;
    d2w = 0x0Eu;
    for (;;) {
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

    a1 = a4;
    d1w = rd16(m, 0x0041F788u);
    for (;;) {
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

    d2w = (uint16_t)(((int16_t)(int8_t)rd8(m, 0x0041F828u) - 1) << 4);
    a1 = a4 + (uint32_t)(int32_t)(int16_t)d2w;
    d2w = 0x0Eu;
    for (;;) {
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

    a3 = 0x0041CDB8u;
    a1 = a4;
    d0w = rd16(m, 0x0041F788u);
    for (;;) {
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

    a1 = 0x0041CDC0u;
    wr32(m, a1, rd32(m, a3));
    wr32(m, a1 + 4u, rd32(m, a3 + 4u));
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B4D9C: count distinct colors (1..8) in A4 into 0x41CDB0, also tally special types 0x24/0x21 into A0+0x8E/0x8F. */
static int sub_0B4D9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x0041CDB0u;
    uint32_t a2 = r->a[4];
    uint16_t cnt;
    uint8_t distinct;
    uint16_t i;

    r->a[7] -= 12u;                                     /* 0x0B4D9C movem.l d1/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    wr8(m, a0 + 0x8Eu, 0u);                             /* 0x0B4DA0 */
    wr8(m, a0 + 0x8Fu, 0u);                             /* 0x0B4DA4 */
    wr32(m, a1, 0u);                                    /* 0x0B4DAE */
    wr32(m, a1 + 4u, 0u);                               /* 0x0B4DB0 */

    cnt = rd16(m, 0x0041F788u);                         /* 0x0B4DB6 */
    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {               /* 0x0B4DBC */
            uint8_t col = rd8(m, a2 + 2u);              /* 0x0B4DC2 */
            if (col != 0u) {                            /* 0x0B4DC6 */
                if (col < 9u) {                         /* 0x0B4DCA */
                    uint32_t slot = a1 + (uint32_t)(int32_t)(int16_t)(int8_t)(uint8_t)(col - 1u);
                    wr8(m, slot, (uint8_t)(rd8(m, slot) + 1u));
                } else if (col == 0x24u) {              /* 0x0B4DDC */
                    wr8(m, a0 + 0x8Eu, (uint8_t)(rd8(m, a0 + 0x8Eu) + 1u));
                } else if (col == 0x21u) {              /* 0x0B4DEA */
                    wr8(m, a0 + 0x8Fu, (uint8_t)(rd8(m, a0 + 0x8Fu) + 1u));
                }
            }
        }
        a2 += 0x10u;                                    /* 0x0B4DF6 */
        cnt = (uint16_t)(cnt - 1u);                     /* 0x0B4DFC */
        if (cnt == 0xFFFFu)
            break;
    }

    distinct = 0u;
    for (i = 0; i < 8u; i++) {                          /* 0x0B4E00..0x0B4E12 */
        if (rd8(m, a1 + (uint32_t)i) != 0u) {
            distinct = (uint8_t)(distinct + 1u);
        }
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(0xFF00u | distinct));
    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x0B4E16 movem.l (a7)+,d1/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x0B4E1A rts */
    return 0;
}

int Pb_0B2B7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0b;

    if (rd8(m, 0x0040AFE4u) != 0u) {                    /* 0x0B2B7E..0x0B2B84 */
        /* 0x0B2B86..0x0B2BB4 (no capture reaches it yet, not counted) */
        uint16_t idx;
        uint32_t a1;
        uint8_t seq_i;

        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);

        idx = rd16(m, 0x0041F776u);
        a1 = rd32(m, 0x000B2BB6u + (uint32_t)(int32_t)(int16_t)idx * 4u);
        seq_i = rd8(m, 0x0041F862u);
        wr8(m, 0x0041F862u, (uint8_t)(seq_i + 1u));
        wr8(m, a0 + 0x11u, rd8(m, a1 + (uint32_t)seq_i));

        r->d[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 40u;                                     /* 0x0B2BDE movem.l d0-d4/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);

    push_long(m, r, 0x000B2BE6u);                       /* 0x0B2BE2 bsr.w $b4d9c */
    sub_0B4D9C(m, r);
    wr8(m, a0 + 0x1Cu, (uint8_t)r->d[0]);               /* 0x0B2BE6 */

    if (rd16(m, 0x0041F76Cu) == 3u) {                   /* 0x0B2BEA..0x0B2BF2 */
        goto check_shared;
    }

    if (rd16(m, 0x0041F76Cu) == 2u) {                   /* 0x0B2BF4..0x0B2BFC */
        /* 0x0B2C00..0x0B2CA2 (no capture reaches it yet, not counted) */
        if (rd16(m, 0x0040B05Cu) == 2u) {
            uint16_t d0w = rd16(m, 0x0041F810u) & 0x0Fu;
            r->d[0] = set_word(r->d[0], d0w);
            if (rd8(m, 0x0040AFD0u) != 0u) {
                if (d0w == 0u && rd8(m, a0 + 0x1Du) < 2u) {
                    d0b = 0x21u;
                    wr8(m, a0 + 0x1Du, (uint8_t)(rd8(m, a0 + 0x1Du) + 1u));
                    goto finish_pick;
                }
            } else {
                if ((d0w == 0u || d0w == 0x0Du) && rd8(m, a0 + 0x1Du) < 2u) {
                    d0b = 0x21u;
                    wr8(m, a0 + 0x1Du, (uint8_t)(rd8(m, a0 + 0x1Du) + 1u));
                    goto finish_pick;
                }
            }
        }

check_shared:
        if ((rd8(m, 0x0041F83Bu) & 0x02u) == 0u) {
            uint8_t seq = rd8(m, a0 + 0x1Du);
            d0b = rd8(m, 0x0041CCB0u + (uint32_t)seq);
            wr8(m, a0 + 0x1Du, (uint8_t)(seq + 1u));
            goto finish_pick;
        } else {
            push_long(m, r, 0x000B2C8Eu);
            sub_0B4D9C(m, r);
            wr32(m, 0x0041CDB8u, rd32(m, 0x0041CDB0u));
            wr32(m, 0x0041CDBCu, rd32(m, 0x0041CDB4u));
            goto pick_from_41cdb8;
        }
    }

    /* 0x0B2CA6: mode != 2 && mode != 3 */
    if (rd8(m, 0x0041F864u) != 0u && rd16(m, a0 + 0xCEu) == 0x0Bu && (rd8(m, 0x0041F844u) & 0x10u) == 0u) {
        d0b = 0x21u;                                    /* 0x0B2CC0 (no capture reaches it yet, not counted) */
        goto finish_pick;
    }

    {
        uint16_t d0w = (uint16_t)(rd16(m, 0x0040B05Cu) << 3);
        uint32_t a1;
        uint8_t d1b;

        if (rd8(m, 0x0040AFD0u) != 0u) {
            d0w = (uint16_t)(d0w + 4u);
        }
        a1 = rd32(m, 0x000B3090u + (uint32_t)(int32_t)(int16_t)d0w);
        d0w = (uint16_t)(rd16(m, 0x0041F77Eu) * 5u + rd16(m, 0x0041F780u));
        d1b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w);
        r->d[1] = (uint32_t)d1b;

        if (rd16(m, a0 + 0xCEu) < 0x20u) {             /* 0x0B2CC8 */
            if (d1b == 0xFEu) {                         /* 0x0B2D0C (no capture reaches it yet, not counted) */
                d0b = 0x21u;
                goto finish_pick;
            }
            if (d1b == 0xFDu) {                         /* 0x0B2D12 (no capture reaches it yet, not counted) */
                d0b = 0x22u;
                goto finish_pick;
            }
            if (d1b != 0xFFu) {                         /* 0x0B2D06 (no capture reaches it yet, not counted) */
                a1 = rd32(m, 0x000B2D9Cu + (uint32_t)d1b * 4u);
                d0b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)rd16(m, a0 + 0xCEu));
                if (d0b != 0x10u) {
                    goto finish_pick;
                }
            }
        } else {
            if (d1b == 0xFEu) {                         /* 0x0B2D6A (no capture reaches it yet, not counted) */
                d0b = 0x21u;
                goto finish_pick;
            }
            if (d1b == 0xFDu) {                         /* 0x0B2D70 (no capture reaches it yet, not counted) */
                d0b = 0x22u;
                goto finish_pick;
            }
        }

        /* 0x0B2D76 */
        wr32(m, 0x0041CDB8u, 0u);
        wr32(m, 0x0041CDBCu, 0u);
        push_long(m, r, 0x000B2D86u);                   /* 0x0B2D82 bsr.w $b32d8 */
        sub_0B32D8(m, r);
    }

pick_from_41cdb8:                                       /* 0x0B34F8 */
    if (rd32(m, 0x0041CDB8u) == 0u && rd32(m, 0x0041CDBCu) == 0u) {
        d0b = rd8(m, a0 + 0x18u);                       /* 0x0B3508 */
    } else {
        uint8_t cnt = 0u;
        int i;

        for (i = 0; i < 8; i++) {                       /* 0x0B3510..0x0B3522 */
            if (rd8(m, 0x0041CDB8u + (uint32_t)i) != 0u) {
                cnt = (uint8_t)(cnt + 1u);
            }
        }
        wr8(m, a0 + 0x1Cu, cnt);                        /* 0x0B3526 */
        push_long(m, r, 0x000B3530u);                   /* 0x0B352A jsr $b4c5a.l */
        sub_0B4C5A(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x0B3530 andi.w #7,d0 */
        while (rd8(m, 0x0041CDB8u + (r->d[0] & 7u)) == 0u) { /* 0x0B353A */
            push_long(m, r, 0x000B3546u);               /* 0x0B3540 jsr $b4c5a.l */
            sub_0B4C5A(m, r);
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x0B3546 andi.w #7,d0 */
        }
        d0b = (uint8_t)((r->d[0] & 7u) + 1u);           /* 0x0B354C */
    }

finish_pick:                                            /* 0x0B3550 */
    wr8(m, a0 + 0x11u, d0b);                            /* 0x0B3550 */
    wr8(m, a0 + 0x18u, d0b);                            /* 0x0B3554 */
    wr16(m, a0 + 0xCEu, (uint16_t)(rd16(m, a0 + 0xCEu) + 1u)); /* 0x0B3558 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    r->a[7] -= 8u;                                      /* 0x0B355E movem.l d0/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    {
        int16_t idx = (int16_t)(int8_t)(uint8_t)(d0b - 1u); /* 0x0B3568..0x0B356C */
        uint32_t addr = 0x0041CDC8u + (uint32_t)(int32_t)idx;
        wr8(m, addr, (uint8_t)(rd8(m, addr) + 1u));     /* 0x0B356E */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B3574 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B3578 movem.l (a7)+,d0-d4/a0-a4 */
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
    r->a[7] += 4u;                                      /* 0x0B357C rts */
    return 0;
}
