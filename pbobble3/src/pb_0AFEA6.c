/* ROM 0x0AFEA6: Main per-frame shooter/playfield update for active player. */
#include "pb_auto.h"

/* ROM 0x000F1E: Advance LCG PRNG state at A5-0x250A and return high word in D0. */
static int pb_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    int32_t v = (int32_t)rd32(m, addr);
    uint32_t nv = (uint32_t)(v * 7 + 5);
    wr32(m, addr, nv);
    r->d[0] = (nv >> 16) | (nv << 16);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B4C5A: Advance PRNG state at $41F74C using frame counter and $41F84C. */
static int pb_0B4C5A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000B4C60u);
    if (pb_000F1E(m, r) < 0) return -1;
    uint32_t d0 = r->d[0];
    d0 = (d0 >> 16) | (d0 << 16);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + rd16(m, 0x0041F84Cu));
    d0 = (d0 >> 5) | (d0 << 27);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + rd16(m, 0x004079DEu));
    d0 = d0 + rd32(m, 0x0041F74Cu);
    d0 = (uint32_t)((int32_t)d0 * 7 + 5);
    d0 = (uint32_t)(-(int32_t)d0);
    wr32(m, 0x0041F74Cu, d0);
    r->d[0] = d0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B4CBE: Compute pointer A1 = A4 + ((col + row * width) * 16) from (D1, D2). */
static int pb_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1 = (uint16_t)(int16_t)(int8_t)(r->d[1] & 0xFFu);
    uint16_t d2 = (uint16_t)(int16_t)(int8_t)(r->d[2] & 0xFFu);
    uint32_t d5 = (uint32_t)rd8(m, 0x0041F828u);

    push_long(m, r, r->d[5]);
    d2 = (uint16_t)((d2 * (uint16_t)d5) + d1);
    d2 = (uint16_t)(d2 << 4);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)d2;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[1] = set_word(r->d[1], d1);
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B4D9C: Count active bubble colors, star bubbles (+0x8E), and rainbow bubbles (+0x8F). */
static int pb_0B4D9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x0041CDB0u;
    uint32_t a2 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint8_t cnt = 0u;

    r->a[7] -= 12u;                                 /* 0x0B4D9C movem.l d1/a1-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    wr8(m, a0 + 0x8Eu, 0u);                         /* 0x0B4DA0 */
    wr8(m, a0 + 0x8Fu, 0u);                         /* 0x0B4DA4 */
    wr32(m, a1 + 0u, 0u);                           /* 0x0B4DAE */
    wr32(m, a1 + 4u, 0u);                           /* 0x0B4DB0 */

    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {           /* 0x0B4DBC */
            uint8_t t = rd8(m, a2 + 2u);
            if (t != 0u && t < 9u) {                /* 0x0B4DC6..0x0B4DCE */
                int16_t idx = (int16_t)(int8_t)((t - 1u) & 0xFFu);
                wr8(m, a1 + (uint32_t)idx, (uint8_t)(rd8(m, a1 + (uint32_t)idx) + 1u));
            } else if (t == 0x24u) {                /* 0x0B4DDC */
                wr8(m, a0 + 0x8Eu, (uint8_t)(rd8(m, a0 + 0x8Eu) + 1u));
            } else if (t == 0x21u) {                /* 0x0B4DEA */
                wr8(m, a0 + 0x8Fu, (uint8_t)(rd8(m, a0 + 0x8Fu) + 1u));
            }
        }
        a2 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    for (int i = 0; i < 8; i++) {                   /* 0x0B4E00..0x0B4E12 */
        if (rd8(m, a1 + (uint32_t)i) != 0u) {
            cnt = (uint8_t)(cnt + 1u);
        }
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cnt;

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x0B4E16 movem.l (a7)+, d1/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B4E1A rts */
    return 0;
}

/* ROM 0x0B1494: Look up neighbor slot A2 and bubble type D1 for direction D0 around slot A1. */
static int pb_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t d0 = (int16_t)(int8_t)(r->d[0] & 0xFFu);
    uint8_t col_off, row_off, col, row;

    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, a1);

    int odd = ((rd8(m, a1 + 5u) & 1u) != 0u);
    int flip = ((rd8(m, 0x0041F838u) & 2u) != 0u);
    tbl = (!flip ? odd : !odd) ? 0x000B1500u : 0x000B150Cu;

    col_off = rd8(m, tbl + (uint32_t)(d0 * 2));
    row_off = rd8(m, tbl + (uint32_t)(d0 * 2 + 1));
    col = (uint8_t)(col_off + rd8(m, a1 + 4u));
    row = (uint8_t)(row_off + rd8(m, a1 + 5u));
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | col;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | row;

    if (row >= 0x0Fu || (int8_t)col < 0 || col >= rd8(m, 0x0041F828u)) {
        r->a[2] = tbl;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
    } else {
        push_long(m, r, 0x000B14EEu);
        if (pb_0B4CBE(m, r) < 0) return -1;
        r->a[2] = r->a[1];
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u);
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B342C: Mark empty slot A1 reachable from bottom row or an existing reachable slot. */
static int pb_0B342C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    static const uint8_t dirs[6] = { 0u, 5u, 1u, 4u, 2u, 3u };
    static const uint32_t ret_addrs[6] = {
        0x000B3464u, 0x000B347Cu, 0x000B3492u, 0x000B34A8u, 0x000B34BEu, 0x000B34D4u
    };

    if ((rd8(m, a1 + 1u) & 0x80u) == 0u &&          /* 0x0B342C */
        (rd8(m, a1 + 1u) & 0x40u) == 0u &&          /* 0x0B3436 */
        rd8(m, a1 + 2u) != 0xFFu &&                 /* 0x0B3440 */
        rd8(m, a1 + 5u) != 0u) {                    /* 0x0B344A */
        if (rd8(m, a1 + 5u) >= 0x0Eu) {             /* 0x0B3452 */
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B34E8 */
        } else {
            int reach = 0;
            for (int i = 0; i < 6; i++) {           /* 0x0B345C..0x0B34E0 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | dirs[i];
                push_long(m, r, ret_addrs[i]);
                if (pb_0B1494(m, r) < 0) return -1;
                if ((uint8_t)(r->d[1] & 0xFFu) != 0xFFu &&
                    (rd8(m, r->a[2] + 1u) & 0x80u) != 0u) {
                    reach = 1;
                    break;
                }
            }
            if (reach) {
                if ((rd8(m, a1) & 0x80u) == 0u) {   /* 0x0B34E2 */
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B34E8 */
                } else {
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x40u)); /* 0x0B34F0 */
                }
            }
        }
    }
    r->a[7] += 4u;                                  /* 0x0B34F6 rts */
    return 0;
}

/* ROM 0x0B32D8: Find all exposed (shootable) bubble colors into $41CDB8[0..7] and $41CDC0. */
static int pb_0B32D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = a4;
    uint16_t max_idx = rd16(m, 0x0041F788u);
    uint16_t w = (uint16_t)(int16_t)(int8_t)rd8(m, 0x0041F828u);
    uint16_t d0 = max_idx;

    for (;;) {                                      /* 0x0B32D8..0x0B32F2 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }
    r->d[0] = set_word(r->d[0], d0);

    a1 = a4 + (uint32_t)(int32_t)(int16_t)(max_idx << 4); /* 0x0B32F6..0x0B3300 */
    uint16_t d1 = max_idx;                          /* 0x0B3302 */
    r->d[1] = set_word(r->d[1], d1);
    for (;;) {
        r->a[7] -= 8u;                              /* 0x0B3308 movem.l d1/a1, -(a7) */
        wr32(m, r->a[7] + 0u, (r->d[1] & 0xFFFF0000u) | d1);
        wr32(m, r->a[7] + 4u, a1);
        r->a[1] = a1;
        push_long(m, r, 0x000B3310u);               /* 0x0B330C bsr.w $b342c */
        if (pb_0B342C(m, r) < 0) return -1;
        d1 = (uint16_t)(rd32(m, r->a[7] + 0u) & 0xFFFFu); /* 0x0B3310 */
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a1 -= 0x10u;                                /* 0x0B3314 */
        d1 = (uint16_t)(d1 - 1u);                   /* 0x0B331A */
        r->d[1] = set_word(r->d[1], d1);
        if (d1 == 0xFFFFu) {
            break;
        }
    }

    {
        uint16_t start_idx = (uint16_t)(max_idx - w + 1u); /* 0x0B331E..0x0B3336 */
        r->d[0] = set_word(r->d[0], (uint16_t)(start_idx << 4));
        a1 = a4 + (uint32_t)(int32_t)(int16_t)(start_idx << 4);
        uint16_t d2 = 0x000Eu;                      /* 0x0B3338 */
        r->d[2] = set_word(r->d[2], d2);
        for (;;) {
            r->a[7] -= 8u;                          /* 0x0B333C movem.l d2/a1, -(a7) */
            wr32(m, r->a[7] + 0u, (r->d[2] & 0xFFFF0000u) | d2);
            wr32(m, r->a[7] + 4u, a1);
            d1 = (uint16_t)(w - 1u);                /* 0x0B3340..0x0B3348 */
            r->d[1] = set_word(r->d[1], d1);
            for (;;) {
                push_long(m, r, (r->d[1] & 0xFFFF0000u) | d1); /* 0x0B334C */
                r->a[1] = a1;
                push_long(m, r, 0x000B3354u);       /* 0x0B3350 bsr.w $b342c */
                if (pb_0B342C(m, r) < 0) return -1;
                a1 += 0x10u;                        /* 0x0B3354 */
                d1 = (uint16_t)(rd32(m, r->a[7]) & 0xFFFFu); /* 0x0B335A */
                r->a[7] += 4u;
                d1 = (uint16_t)(d1 - 1u);           /* 0x0B335E */
                r->d[1] = set_word(r->d[1], d1);
                if (d1 == 0xFFFFu) {
                    break;
                }
            }
            d2 = (uint16_t)(rd32(m, r->a[7] + 0u) & 0xFFFFu); /* 0x0B3362 */
            a1 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            a1 -= (uint32_t)(int32_t)(int16_t)(w << 4); /* 0x0B3366..0x0B3370 */
            d2 = (uint16_t)(d2 - 1u);               /* 0x0B3372 */
            r->d[2] = set_word(r->d[2], d2);
            if (d2 == 0xFFFFu) {
                break;
            }
        }
    }

    a1 = a4;                                        /* 0x0B3376 */
    d1 = max_idx;                                   /* 0x0B3378 */
    r->d[1] = set_word(r->d[1], d1);
    for (;;) {
        r->a[7] -= 8u;                              /* 0x0B337E */
        wr32(m, r->a[7] + 0u, (r->d[1] & 0xFFFF0000u) | d1);
        wr32(m, r->a[7] + 4u, a1);
        r->a[1] = a1;
        push_long(m, r, 0x000B3386u);               /* 0x0B3382 bsr.w $b342c */
        if (pb_0B342C(m, r) < 0) return -1;
        d1 = (uint16_t)(rd32(m, r->a[7] + 0u) & 0xFFFFu); /* 0x0B3386 */
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a1 += 0x10u;                                /* 0x0B338A */
        d1 = (uint16_t)(d1 - 1u);                   /* 0x0B3390 */
        r->d[1] = set_word(r->d[1], d1);
        if (d1 == 0xFFFFu) {
            break;
        }
    }

    {
        a1 = a4 + (uint32_t)(int32_t)(int16_t)((w - 1u) << 4); /* 0x0B3394..0x0B33A4 */
        uint16_t d2 = 0x000Eu;                      /* 0x0B33A6 */
        r->d[2] = set_word(r->d[2], d2);
        for (;;) {
            r->a[7] -= 8u;                          /* 0x0B33AA */
            wr32(m, r->a[7] + 0u, (r->d[2] & 0xFFFF0000u) | d2);
            wr32(m, r->a[7] + 4u, a1);
            d1 = (uint16_t)(w - 1u);                /* 0x0B33AE..0x0B33B6 */
            r->d[1] = set_word(r->d[1], d1);
            for (;;) {
                push_long(m, r, (r->d[1] & 0xFFFF0000u) | d1); /* 0x0B33BA */
                r->a[1] = a1;
                push_long(m, r, 0x000B33C2u);       /* 0x0B33BE bsr.w $b342c */
                if (pb_0B342C(m, r) < 0) return -1;
                a1 -= 0x10u;                        /* 0x0B33C2 */
                d1 = (uint16_t)(rd32(m, r->a[7]) & 0xFFFFu); /* 0x0B33C8 */
                r->a[7] += 4u;
                d1 = (uint16_t)(d1 - 1u);           /* 0x0B33CC */
                r->d[1] = set_word(r->d[1], d1);
                if (d1 == 0xFFFFu) {
                    break;
                }
            }
            d2 = (uint16_t)(rd32(m, r->a[7] + 0u) & 0xFFFFu); /* 0x0B33D0 */
            a1 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            a1 += (uint32_t)(int32_t)(int16_t)(w << 4); /* 0x0B33D4..0x0B33DE */
            d2 = (uint16_t)(d2 - 1u);               /* 0x0B33E0 */
            r->d[2] = set_word(r->d[2], d2);
            if (d2 == 0xFFFFu) {
                break;
            }
        }
    }

    a1 = a4;                                        /* 0x0B33EA */
    d0 = max_idx;                                   /* 0x0B33EC */
    for (;;) {
        if ((rd8(m, a1 + 1u) & 0x40u) != 0u) {      /* 0x0B33F2 */
            uint8_t t = rd8(m, a1 + 2u);            /* 0x0B33FA */
            if (t != 0u && t < 9u) {                /* 0x0B33FE..0x0B3404 */
                int16_t idx = (int16_t)t - 1;
                wr8(m, 0x0041CDB8u + (uint32_t)idx, (uint8_t)(rd8(m, 0x0041CDB8u + (uint32_t)idx) + 1u)); /* 0x0B340C */
            }
        }
        a1 += 0x10u;                                /* 0x0B3412 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B3418 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    wr32(m, 0x0041CDC0u, rd32(m, 0x0041CDB8u));     /* 0x0B341C..0x0B3422 */
    wr32(m, 0x0041CDC4u, rd32(m, 0x0041CDBCu));     /* 0x0B3424 */
    r->a[1] = 0x0041CDC0u;
    r->a[3] = 0x0041CDB8u;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(w << 4);
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x0B342A rts */
    return 0;
}

/* ROM 0x0B2B7E: Choose next bubble color/special for shooter at A0. */
static int pb_0B2B7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0b = 0u;

    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0B2B7E */
        r->a[7] -= 8u;                              /* 0x0B2B86 movem.l d0/a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        uint16_t seq = rd16(m, 0x0041F776u);        /* 0x0B2B8A */
        uint32_t a1 = rd32(m, 0x000B2BB6u + (uint32_t)(int32_t)(int16_t)(seq * 4)); /* 0x0B2B90 */
        uint8_t idx = rd8(m, 0x0041F862u);          /* 0x0B2B9A */
        wr8(m, 0x0041F862u, (uint8_t)(idx + 1u));   /* 0x0B2BA0 */
        wr8(m, a0 + 0x11u, rd8(m, a1 + idx));       /* 0x0B2BA8..0x0B2BAC */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B2BB0 movem.l (a7)+, d0/a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;                              /* 0x0B2BB4 rts */
        return 0;
    }

    r->a[7] -= 40u;                                 /* 0x0B2BDE movem.l d0-d4/a0-a4, -(a7) */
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

    push_long(m, r, 0x000B2BE6u);                   /* 0x0B2BE2 bsr.w $b4d9c */
    if (pb_0B4D9C(m, r) < 0) return -1;
    wr8(m, a0 + 0x1Cu, (uint8_t)(r->d[0] & 0xFFu)); /* 0x0B2BE6 */

    uint16_t mode = rd16(m, 0x0041F76Cu);
    if (mode == 3u) {                               /* 0x0B2BEA */
        goto check_3b;
    }
    if (mode == 2u) {                               /* 0x0B2BF4 */
        if (rd16(m, 0x0040B05Cu) == 2u) {           /* 0x0B2C00 */
            uint16_t sc = rd16(m, 0x0041F810u) & 0x0Fu;
            if (rd8(m, 0x0040AFD0u) != 0u) {        /* 0x0B2C0C */
                if (sc == 0u && rd8(m, a0 + 0x1Du) < 2u) { /* 0x0B2C1E..0x0B2C5C */
                    d0b = 0x21u;
                    goto store_color;
                }
            } else {
                if ((sc == 0u || sc == 0x0Du) && rd8(m, a0 + 0x1Du) < 2u) { /* 0x0B2C40..0x0B2C5E */
                    d0b = 0x21u;
                    goto store_color;
                }
            }
        }
check_3b:
        if ((rd8(m, 0x0041F83Bu) & 2u) == 0u) {     /* 0x0B2C66 */
            uint8_t idx = rd8(m, a0 + 0x1Du);       /* 0x0B2C78 */
            d0b = rd8(m, 0x0041CCB0u + idx);        /* 0x0B2C7C */
            wr8(m, a0 + 0x1Du, (uint8_t)(idx + 1u)); /* 0x0B2C80 */
            goto store_color;
        }
        push_long(m, r, 0x000B2C8Eu);               /* 0x0B2C8A bsr.w $b4d9c */
        if (pb_0B4D9C(m, r) < 0) return -1;
        wr32(m, 0x0041CDB8u, rd32(m, 0x0041CDB0u)); /* 0x0B2C8E..0x0B2C9A */
        wr32(m, 0x0041CDBCu, rd32(m, 0x0041CDB4u)); /* 0x0B2C9C */
        goto pick_random;                           /* 0x0B2CA2 bra.w $b34f8 */
    }

    if (rd8(m, 0x0041F864u) != 0u &&                /* 0x0B2CA6 */
        rd16(m, a0 + 0xCEu) == 0x0Bu &&             /* 0x0B2CAE */
        (rd8(m, 0x0041F844u) & 0x10u) == 0u) {      /* 0x0B2CB6 */
        d0b = 0x21u;                                /* 0x0B2CC0 */
        goto store_color;
    }

    {
        uint16_t shot_cnt = rd16(m, a0 + 0xCEu);
        uint16_t off = (uint16_t)(rd16(m, 0x0040B05Cu) << 3);
        if (rd8(m, 0x0040AFD0u) != 0u) {
            off = (uint16_t)(off + 4u);
        }
        uint32_t a1 = rd32(m, 0x000B3090u + off);
        uint16_t st = (uint16_t)(rd16(m, 0x0041F77Eu) * 5u + rd16(m, 0x0041F780u));
        uint8_t d1b = rd8(m, a1 + st);
        if (shot_cnt < 0x20u) {                     /* 0x0B2CC8 */
            if (d1b == 0xFFu) {
                goto do_exposed;
            }
            if (d1b == 0xFEu) {
                d0b = 0x21u;
                goto store_color;
            }
            if (d1b == 0xFDu) {
                d0b = 0x22u;
                goto store_color;
            }
            uint32_t seq_ptr = rd32(m, 0x000B2D9Cu + (uint32_t)d1b * 4u);
            d0b = rd8(m, seq_ptr + shot_cnt);
            if (d0b != 0x10u) {
                goto store_color;
            }
        } else {
            if (d1b == 0xFEu) {                     /* 0x0B2D6A */
                d0b = 0x21u;
                goto store_color;
            }
            if (d1b == 0xFDu) {                     /* 0x0B2D70 */
                d0b = 0x22u;
                goto store_color;
            }
        }
    }

do_exposed:
    wr32(m, 0x0041CDB8u, 0u);                       /* 0x0B2D7C */
    wr32(m, 0x0041CDBCu, 0u);                       /* 0x0B2D7E */
    push_long(m, r, 0x000B2D86u);                   /* 0x0B2D82 bsr.w $b32d8 */
    if (pb_0B32D8(m, r) < 0) return -1;

pick_random:
    if (rd32(m, 0x0041CDB8u) == 0u && rd32(m, 0x0041CDBCu) == 0u) { /* 0x0B34F8..0x0B3506 */
        d0b = rd8(m, a0 + 0x18u);                   /* 0x0B3508 */
    } else {
        uint8_t cnt = 0u;                           /* 0x0B350E */
        for (int i = 0; i < 8; i++) {
            if (rd8(m, 0x0041CDB8u + (uint32_t)i) != 0u) {
                cnt = (uint8_t)(cnt + 1u);
            }
        }
        wr8(m, a0 + 0x1Cu, cnt);                    /* 0x0B3526 */
        uint16_t idx;
        push_long(m, r, 0x000B3530u);               /* 0x0B352A jsr $b4c5a.l */
        if (pb_0B4C5A(m, r) < 0) return -1;
        idx = (uint16_t)(r->d[0] & 7u);
        r->d[0] = set_word(r->d[0], idx);
        while (rd8(m, 0x0041CDB8u + idx) == 0u) {   /* 0x0B353A..0x0B354A */
            push_long(m, r, 0x000B3546u);           /* 0x0B3540 jsr $b4c5a.l */
            if (pb_0B4C5A(m, r) < 0) return -1;
            idx = (uint16_t)(r->d[0] & 7u);
            r->d[0] = set_word(r->d[0], idx);
        }
        d0b = (uint8_t)(idx + 1u);                  /* 0x0B354C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    }

store_color:
    wr8(m, a0 + 0x11u, d0b);                        /* 0x0B3550 */
    wr8(m, a0 + 0x18u, d0b);                        /* 0x0B3554 */
    wr16(m, a0 + 0xCEu, (uint16_t)(rd16(m, a0 + 0xCEu) + 1u)); /* 0x0B3558 */
    r->a[7] -= 8u;                                  /* 0x0B355E movem.l d0/a1, -(a7) */
    wr32(m, r->a[7] + 0u, (r->d[0] & 0xFFFFFF00u) | d0b);
    wr32(m, r->a[7] + 4u, r->a[1]);
    {
        int16_t idx = (int16_t)(int8_t)((d0b - 1u) & 0xFFu); /* 0x0B3568..0x0B356C */
        wr8(m, 0x0041CDC8u + (uint32_t)idx, (uint8_t)(rd8(m, 0x0041CDC8u + (uint32_t)idx) + 1u)); /* 0x0B356E */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B3574 movem.l (a7)+, d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B3578 movem.l (a7)+, d0-d4/a0-a4 */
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
    r->a[7] += 4u;                                  /* 0x0B357C rts */
    return 0;
}

/* 0x0B4F60 (no capture reaches it yet, not counted) */
static int pb_0B4F60(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1 = (uint16_t)(r->d[1] & 0xFFFFu);
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint16_t d4 = (uint16_t)(r->d[4] & 0xFFFFu);

    if (d3 >= d1) {                                 /* 0x0B4F60 cmp.w d1, d3 ; bcc $b4f76 */
        d3 = (uint16_t)(d3 - d1);                   /* 0x0B4F76 */
        wr16(m, 0x0041F880u, d3);
        wr8(m, 0x0041F888u, 0u);
    } else {
        d1 = (uint16_t)(d1 - d3);                   /* 0x0B4F64 */
        wr16(m, 0x0041F880u, d1);
        wr8(m, 0x0041F888u, 1u);
    }

    if (d4 >= d2) {                                 /* 0x0B4F86 cmp.w d2, d4 ; bcc $b4f9c */
        d4 = (uint16_t)(d4 - d2);                   /* 0x0B4F9C */
        wr16(m, 0x0041F882u, d4);
        wr8(m, 0x0041F889u, 0u);
    } else {
        d2 = (uint16_t)(d2 - d4);                   /* 0x0B4F8A */
        wr16(m, 0x0041F882u, d2);
        wr8(m, 0x0041F889u, 1u);
    }

    wr16(m, 0x0041F884u, 0u);                       /* 0x0B4FAC */
    wr16(m, 0x0041F886u, 0u);                       /* 0x0B4FB2 */
    d1 = rd16(m, 0x0041F880u);                      /* 0x0B4FB8 */
    d2 = rd16(m, 0x0041F882u);                      /* 0x0B4FBE */

    if (d2 < d1) {                                  /* 0x0B4FC4 cmp.w d1, d2 ; bcc $b4ffa */
        for (;;) {
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B4FC8 */
            if (d0 == 0xFFFFu) {
                break;
            }
            wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u)); /* 0x0B4FCE */
            d1 = (uint16_t)(d1 - rd16(m, 0x0041F882u)); /* 0x0B4FD6 */
            d1 = (uint16_t)(d1 - rd16(m, 0x0041F882u)); /* 0x0B4FDC */
            if ((int16_t)d1 < 0) {                  /* 0x0B4FE2 bpl.b $b4fc8 */
                wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u)); /* 0x0B4FE4 */
                d1 = (uint16_t)(d1 + rd16(m, 0x0041F880u)); /* 0x0B4FEC */
                d1 = (uint16_t)(d1 + rd16(m, 0x0041F880u)); /* 0x0B4FF2 */
            }
        }
    } else {
        for (;;) {
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B4FFA */
            if (d0 == 0xFFFFu) {
                break;
            }
            wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u)); /* 0x0B5000 */
            d2 = (uint16_t)(d2 - rd16(m, 0x0041F880u)); /* 0x0B5008 */
            d2 = (uint16_t)(d2 - rd16(m, 0x0041F880u)); /* 0x0B500E */
            if ((int16_t)d2 < 0) {                  /* 0x0B5014 bpl.b $b4ffa */
                wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u)); /* 0x0B5016 */
                d2 = (uint16_t)(d2 + rd16(m, 0x0041F882u)); /* 0x0B501E */
                d2 = (uint16_t)(d2 + rd16(m, 0x0041F882u)); /* 0x0B5024 */
            }
        }
    }

    uint8_t vx = rd8(m, 0x0041F885u);
    if (rd8(m, 0x0041F888u) != 0u) {
        vx |= 0x80u;
    }
    uint8_t vy = rd8(m, 0x0041F887u);
    if (rd8(m, 0x0041F889u) != 0u) {
        vy |= 0x80u;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | vx;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | vy;
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->a[7] += 4u;                                  /* 0x0B5060 rts */
    return 0;
}

/* ROM 0x0B4752: BCD-add 4-byte score at (A2) into player's 4-byte score at A0+0x78. */
static int pb_0B4752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = a0 + 0x7Cu;
    uint32_t a2 = r->a[2] + 4u;
    uint8_t carry = 0u;

    for (int i = 0; i < 4; i++) {                   /* 0x0B4760..0x0B4766 abcd.b -(a2), -(a1) */
        a2 -= 1u;
        a1 -= 1u;
        uint8_t s = rd8(m, a2);
        uint8_t d = rd8(m, a1);
        uint16_t lo = (uint16_t)((d & 0x0Fu) + (s & 0x0Fu) + carry);
        if (lo > 9u) {
            lo += 6u;
        }
        uint16_t hi = (uint16_t)((d >> 4) + (s >> 4) + (lo >> 4));
        if (hi > 9u) {
            hi += 6u;
            carry = 1u;
        } else {
            carry = 0u;
        }
        wr8(m, a1, (uint8_t)(((hi & 0x0Fu) << 4) | (lo & 0x0Fu)));
    }
    if (carry != 0u) {                              /* 0x0B4768 bcc $b4772 */
        wr32(m, a0 + 0x78u, 0x99999999u);           /* 0x0B476A */
    }
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B4772 rts */
    return 0;
}

/* ROM 0x0B206C: Move a bubble slot at A1 into the falling/popping object pool at $41F768. */
static int pb_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;

    push_long(m, r, r->d[4]);
    a2 = rd32(m, 0x0041F768u);
    wr32(m, a2 + 0u, rd32(m, a1 + 0u));
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));
    wr32(m, a2 + 8u, rd32(m, a1 + 8u));
    wr32(m, a2 + 12u, rd32(m, a1 + 12u));
    wr8(m, a2 + 6u, 0u);
    wr8(m, a2 + 7u, 0u);
    wr8(m, a2 + 4u, 0u);
    wr8(m, a2 + 5u, 0u);

    if ((rd8(m, a1) & 0x10u) != 0u) {
        if (rd8(m, a1 + 2u) < 9u) {
            wr8(m, a2 + 4u, rd8(m, a2 + 8u));
            wr8(m, a2 + 8u, 0u);
        }
        if (rd8(m, a1 + 2u) == 0x20u) {
            uint8_t row = rd8(m, a1 + 5u);
            uint8_t col = rd8(m, a1 + 4u);
            uint8_t maxc = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
            int edge = 0;
            if (row == 0u) {
                edge = 1;
            } else {
                int odd_row = ((row & 1u) != 0u);
                int flipped = ((rd8(m, 0x0041F838u) & 2u) != 0u);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | maxc;
                if (!flipped ? odd_row : !odd_row) {
                    if (col == 0u || col == maxc) {
                        edge = 1;
                    }
                } else {
                    if (col == maxc) {
                        edge = 1;
                    }
                }
            }
            wr8(m, a1 + 2u, edge ? 0xFFu : 0u);
        } else {
            wr8(m, a1 + 2u, 0u);
        }
    } else {
        wr8(m, a1 + 2u, 0u);
    }

    if ((rd8(m, a1) & 0x10u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x01u));
    } else if ((rd8(m, a1) & 0x20u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x02u));
    } else if ((rd8(m, a1) & 0x08u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x04u));
    }

    wr8(m, a1 + 0u, 0u);
    wr8(m, a1 + 1u, 0u);
    wr8(m, a1 + 2u, 0u);

    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u));
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B2166: Spawn a score/pop effect object of type D4.b at slot A1's position. */
static int pb_0B2166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);

    wr8(m, a2 + 0u, 0x80u);                         /* 0x0B216C */
    wr8(m, a2 + 1u, 0u);                            /* 0x0B2170 */
    wr8(m, a2 + 2u, (uint8_t)(r->d[4] & 0xFFu));    /* 0x0B2174 */
    wr8(m, a2 + 3u, 0u);                            /* 0x0B2178 */
    wr32(m, a2 + 4u, 0u);                           /* 0x0B217C */
    wr32(m, a2 + 8u, 0u);                           /* 0x0B2180 */
    wr8(m, a2 + 6u, 0u);                            /* 0x0B2184 */
    wr8(m, a2 + 7u, 0u);                            /* 0x0B2188 */
    wr16(m, a2 + 12u, rd16(m, a1 + 12u));           /* 0x0B218C */
    wr16(m, a2 + 14u, rd16(m, a1 + 14u));           /* 0x0B2192 */
    wr8(m, a2 + 4u, 0u);                            /* 0x0B2198 */
    wr8(m, a2 + 5u, 0u);                            /* 0x0B219C */
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, a2 + 0x10u);               /* 0x0B215A */
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B2164 rts */
    return 0;
}

/* ROM 0x0B21A2: Spawn attack projectile (type 0x3A) toward opponent in 2P mode. */
static int pb_0B21A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];

    if (rd16(m, 0x0041F76Cu) != 1u && rd16(m, 0x0041F772u) == 2u) { /* 0x0B21A2..0x0B21AE */
        uint32_t a2 = rd32(m, 0x0041F768u);         /* 0x0B21BA */
        wr8(m, a2 + 0u, 0x80u);                     /* 0x0B21C0 */
        wr8(m, a2 + 1u, 0u);                        /* 0x0B21C4 */
        wr8(m, a2 + 2u, 0x3Au);                     /* 0x0B21C8 */
        wr8(m, a2 + 3u, 0u);                        /* 0x0B21CE */
        wr32(m, a2 + 4u, 0u);                       /* 0x0B21D2 */
        wr32(m, a2 + 8u, 0u);                       /* 0x0B21D6 */
        wr16(m, a2 + 12u, rd16(m, a1 + 12u));       /* 0x0B21DA */
        wr16(m, a2 + 14u, rd16(m, a1 + 14u));       /* 0x0B21E0 */
        wr8(m, a2 + 4u, 0u);                        /* 0x0B21E6 */
        wr8(m, a2 + 5u, 0u);                        /* 0x0B21EA */
        wr8(m, a2 + 4u, 0x89u);                     /* 0x0B21EE */

        r->a[7] -= 20u;                             /* 0x0B21F4 movem.l d0-d4, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->d[4]);

        r->d[3] = set_word(r->d[3], ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x0080u : 0x0000u);
        r->d[4] = set_word(r->d[4], 0x0098u);       /* 0x0B220C */
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 12u)); /* 0x0B2210 */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 14u)); /* 0x0B2214 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x70u;  /* 0x0B2218 */
        push_long(m, r, 0x000B2222u);               /* 0x0B221C jsr $b4f60.l */
        if (pb_0B4F60(m, r) < 0) return -1;
        wr8(m, a2 + 8u, (uint8_t)(r->d[1] & 0xFFu)); /* 0x0B2222 */
        wr8(m, a2 + 10u, (uint8_t)(r->d[2] & 0xFFu)); /* 0x0B2226 */

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B222A movem.l (a7)+, d0-d4 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->d[4] = rd32(m, r->a[7] + 16u);
        r->a[7] += 20u;

        wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
        wr32(m, 0x0041F768u, a2 + 0x10u);           /* 0x0B215A */
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x0B2164 rts */
        return 0;
    }

    r->a[7] += 4u;                                  /* 0x0B2232 rts */
    return 0;
}

/* ROM 0x0B4526: Snap projectile at A0 onto target grid slot ($41F694). */
static int pb_0B4526(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = 4u;

    if (rd32(m, 0x0041F680u) == 0xFFFFFFFFu) {      /* 0x0B452A */
        uint32_t a2 = rd32(m, 0x0041F694u);         /* 0x0B4538 */
        uint16_t d1 = rd16(m, a2 + 12u);            /* 0x0B453E */
        r->a[2] = a2;
        r->d[1] = set_word(r->d[1], d1);
        for (;;) {
            uint16_t x = rd16(m, a0 + 12u);
            if (x == d1) {                          /* 0x0B4542..0x0B4546 */
                goto snap_to_slot;
            }
            if (x < d1) {                           /* 0x0B454A */
                wr16(m, a0 + 12u, (uint16_t)(x + 1u)); /* 0x0B454C */
            } else {
                wr16(m, a0 + 12u, (uint16_t)(x - 1u)); /* 0x0B4554 */
            }
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B455A */
            if (d0 == 0xFFFFu) {
                wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x40u)); /* 0x0B45DC */
                r->d[0] = set_word(r->d[0], d0);
                r->a[7] += 4u;                      /* 0x0B45E4 rts */
                return 0;
            }
        }
    } else {
        for (;;) {
            int8_t rem = (int8_t)rd8(m, 0x0041F856u); /* 0x0B4562 */
            if (rem == 0) {                         /* 0x0B4568 */
                goto snap_to_slot;
            }
            if (rem > 0) {                          /* 0x0B456C */
                wr8(m, 0x0041F855u, (uint8_t)(rd8(m, 0x0041F855u) + 1u)); /* 0x0B456E */
                wr8(m, 0x0041F856u, (uint8_t)(rem - 1)); /* 0x0B4576 */
            } else {
                wr8(m, 0x0041F855u, (uint8_t)(rd8(m, 0x0041F855u) - 1u)); /* 0x0B4580 */
                wr8(m, 0x0041F856u, (uint8_t)(rem + 1)); /* 0x0B4588 */
            }
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B4590 */
            if (d0 == 0xFFFFu) {
                int16_t idx0 = (int16_t)(int8_t)rd8(m, 0x0041F855u) * 4; /* 0x0B4596..0x0B45A0 */
                int16_t idx1 = (int16_t)(idx0 - 0x100); /* 0x0B45A2..0x0B45A4 */
                uint32_t d0l = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx0); /* 0x0B45B2 */
                uint32_t d1l = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx1); /* 0x0B45AE */
                d0l >>= 8;                          /* 0x0B45B6 */
                d1l >>= 8;                          /* 0x0B45B8 */
                d0l = (uint32_t)((uint16_t)d0l * 0x10u) >> 8; /* 0x0B45BA..0x0B45C2 */
                d1l = (uint32_t)((uint16_t)d1l * 0x10u) >> 8; /* 0x0B45C0..0x0B45C4 */
                uint32_t a2 = rd32(m, 0x0041F680u); /* 0x0B45C6 */
                uint16_t nx = (uint16_t)(rd16(m, a2 + 12u) + (uint16_t)d0l); /* 0x0B45CC */
                uint16_t ny = (uint16_t)(rd16(m, a2 + 14u) + (uint16_t)d1l); /* 0x0B45D4 */
                wr16(m, a0 + 12u, nx);              /* 0x0B45D0 */
                wr16(m, a0 + 14u, ny);              /* 0x0B45D8 */
                wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x40u)); /* 0x0B45DC */
                r->a[1] = 0x0000A65Cu;
                r->a[2] = a2;
                r->d[0] = (d0l & 0xFFFF0000u) | nx;
                r->d[1] = (d1l & 0xFFFF0000u) | ny;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0010u;
                r->a[7] += 4u;                      /* 0x0B45E4 rts */
                return 0;
            }
        }
    }

snap_to_slot:
    {
        uint32_t a2 = rd32(m, 0x0041F694u);         /* 0x0B45E6 */
        wr8(m, a2 + 0u, 0x80u);                     /* 0x0B45EC */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a0 + 1u) & 0x20u)); /* 0x0B45F0..0x0B45F6 */
        wr8(m, a2 + 2u, rd8(m, a0 + 2u));           /* 0x0B45FC */
        wr8(m, a2 + 6u, rd8(m, a0 + 6u));           /* 0x0B4602 */
        wr8(m, a2 + 7u, rd8(m, a0 + 7u));           /* 0x0B4608 */
        wr8(m, a0 + 4u, rd8(m, a2 + 4u));           /* 0x0B460E */
        wr8(m, a0 + 5u, rd8(m, a2 + 5u));           /* 0x0B4614 */
        wr8(m, a2 + 0u, (uint8_t)(rd8(m, a2 + 0u) | 0x02u)); /* 0x0B461A */
        r->a[2] = a2;
        r->a[1] = rd32(m, 0x0041F680u);             /* 0x0B461E */
        wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & ~0x40u)); /* 0x0B4624 */
        r->d[0] = set_word(r->d[0], d0);
        r->a[7] += 4u;                              /* 0x0B462C rts */
        return 0;
    }
}

/* ROM 0x0B174C: Mark same-colored orthogonal/hex neighbors (1..8) of A1 with bit 6 of +0x01. */
static int pb_0B174C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = 5u;

    r->a[7] -= 24u;                                 /* 0x0B174C movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);

    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        push_long(m, r, 0x000B1758u);               /* 0x0B1754 bsr.w $b1494 */
        if (pb_0B1494(m, r) < 0) return -1;
        uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);
        uint32_t a2 = r->a[2];
        if (d1b != 0u && d1b < 0x10u && d1b == rd8(m, a2 + 2u) && /* Wait: 0B1762 cmp.b $2(a2), d1 -> wait! */
            (rd8(m, a2 + 1u) & 0x80u) == 0u) {
            /* Note: 0B1762 compares d1 with $2(a2), wait: in 0B1680, A1 is the slot, A2 is neighbor!
               Wait: $2(a2) IS d1! No! 0B1754 returns d1 = $2(a2), wait: why does 0B1762 say cmp.b $2(a2), d1?!
               Wait: 0B1762 cmp.b $2(a2), d1 is comparing neighbor with neighbor?! No! Look at 0B1642:
               0B16BA move.b $2(a0), d1! Wait: 0B1494 overwrote d1 with $2(a2)!
               Wait: why would 0B1762 compare d1 with $2(a2) if 0B1494 sets d1 = $2(a2)?!
               Because 0B1762 IS ALWAYS EQUAL when d1 != 0xFF! Wait: let's double check 0B1762 bytes!
               0B1762 cmp.b $2(a2), d1: if d1 != 0 && d1 < 0x10, 0B1494 did NOT return 0xFF, so d1 == $2(a2) is ALWAYS TRUE, which sets bit 6 on ANY colored neighbor, and THEN 0B16CE (cmp.b $2(a1), d1) filters by matching color!! */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x40u)); /* 0x0B1770 */
        }
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B177A */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                  /* 0x0B177E rts */
    return 0;
}

/* ROM 0x0B1642: Flood-fill connected same-color bubbles from A2 and mark >=3 to pop (bit 5). */
static int pb_0B1642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1 = a4;
    uint16_t max_idx = rd16(m, 0x0041F788u);
    uint16_t d0 = max_idx;

    r->a[7] -= 12u;                                 /* 0x0B1642 movem.l a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    for (;;) {                                      /* 0x0B164E..0x0B1660 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0);

    a1 = r->a[2];                                   /* 0x0B1664 */
    r->a[1] = a1;
    wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u));      /* 0x0B1666 */
    wr8(m, a1 + 6u, 0u);                            /* 0x0B166A */
    wr8(m, a1 + 7u, 0u);                            /* 0x0B166E */
    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1672 */
    wr8(m, 0x0041F826u, 1u);                        /* 0x0B1678 */
    push_long(m, r, 0x000B1684u);                   /* 0x0B1680 bsr.w $b174c */
    if (pb_0B174C(m, r) < 0) return -1;

    for (;;) {                                      /* 0x0B1684..0x0B170C */
        int found = 0;
        a1 = a4;
        d0 = max_idx;
        for (;;) {
            if ((rd8(m, a1 + 1u) & 0x80u) == 0u && (rd8(m, a1 + 1u) & 0x40u) != 0u) {
                found = 1;
                break;
            }
            a1 += 0x10u;
            d0 = (uint16_t)(d0 - 1u);
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        if (!found) {
            break;
        }
        wr8(m, 0x0041F827u, rd8(m, 0x0041F826u));   /* 0x0B16A8 */
        a1 = a4;                                    /* 0x0B16B2 */
        d0 = max_idx;                               /* 0x0B16B4 */
        uint8_t color = rd8(m, a0 + 2u);            /* 0x0B16BA */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | color;
        for (;;) {
            if ((rd8(m, a1 + 1u) & 0x80u) == 0u &&
                (rd8(m, a1 + 1u) & 0x40u) != 0u &&
                rd8(m, a1 + 2u) == color) {         /* 0x0B16BE..0x0B16D2 */
                wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u)); /* 0x0B16D4 */
                wr8(m, a1 + 6u, 0u);                /* 0x0B16D8 */
                wr8(m, a1 + 7u, 0u);                /* 0x0B16DC */
                wr8(m, a1 + 1u, (uint8_t)((rd8(m, a1 + 1u) | 0x80u) & ~0x40u)); /* 0x0B16E0..0x0B16E6 */
                wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u)); /* 0x0B16EC */
                r->a[1] = a1;
                r->d[0] = set_word(r->d[0], d0);
                push_long(m, r, 0x000B16F6u);       /* 0x0B16F2 bsr.w $b174c */
                if (pb_0B174C(m, r) < 0) return -1;
            }
            a1 += 0x10u;
            d0 = (uint16_t)(d0 - 1u);
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        d0 = (uint16_t)((d0 & 0xFF00u) | rd8(m, 0x0041F826u)); /* 0x0B1700 */
        if ((uint8_t)d0 == rd8(m, 0x0041F827u)) {   /* 0x0B1706..0x0B170C */
            break;
        }
    }

    a1 = a4;                                        /* 0x0B1710 */
    d0 = max_idx;                                   /* 0x0B1712 */
    uint8_t cnt = rd8(m, 0x0041F826u);
    for (;;) {
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu)); /* 0x0B1718..0x0B171E */
        if (cnt >= 3u && (rd8(m, a1) & 0x02u) != 0u) { /* 0x0B1724..0x0B1732 */
            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x20u)); /* 0x0B1734 */
        }
        wr8(m, a1, (uint8_t)(rd8(m, a1) & ~0x02u)); /* 0x0B1738 */
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0B1746 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B174A rts */
    return 0;
}

/* ROM 0x0B1902: Convert star bubbles (0x24) adjacent to matched bubbles (bit 7+5). */
static int pb_0B1902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if (rd8(m, a0 + 0x8Eu) != 0u) {                 /* 0x0B1902 */
        return -1;                                  /* 0x0B190A (no capture reaches it yet, not counted) */
    }
    return (r->a[7] += 4u, 0);                      /* 0x0B196E rts */
}

/* ROM 0x0B1E40: Spawn pop effects, attack projectiles, and score for matched bubbles (bit 5). */
static int pb_0B1E40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);

    for (;;) {
        r->a[7] -= 8u;                              /* 0x0B1E48 movem.l d0/a1, -(a7) */
        wr32(m, r->a[7] + 0u, (r->d[0] & 0xFFFF0000u) | d0);
        wr32(m, r->a[7] + 4u, a1);

        if ((rd8(m, a1) & 0x80u) != 0u && (rd8(m, a1) & 0x20u) != 0u) { /* 0x0B1E4C..0x0B1E58 */
            uint8_t d4b = (uint8_t)(rd8(m, a0 + 0x1Eu) + 0x48u); /* 0x0B1E5C..0x0B1E60 */
            if (d4b >= 0x4Cu) {                     /* 0x0B1E64 */
                d4b = 0x4Cu;                        /* 0x0B1E6C */
            }
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
            r->a[1] = a1;
            push_long(m, r, 0x000B1E74u);           /* 0x0B1E70 bsr.w $b2166 */
            if (pb_0B2166(m, r) < 0) return -1;
            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x10u)); /* 0x0B1E74 */

            r->a[7] -= 16u;                         /* 0x0B1E7C movem.l d0/a0-a2, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->a[0]);
            wr32(m, r->a[7] + 8u, r->a[1]);
            wr32(m, r->a[7] + 12u, r->a[2]);

            uint32_t pl = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x00413410u : 0x00413510u; /* 0x0B1E80..0x0B1E90 */
            uint32_t sc_buf = pl + 0x7Cu;           /* 0x0B1E96..0x0B1E98 */
            uint8_t mult = (uint8_t)(rd8(m, pl + 0x1Eu) + 1u); /* 0x0B1EA0..0x0B1EA4 */
            if (mult >= 5u) {                       /* 0x0B1EA8 */
                mult = 5u;                          /* 0x0B1EAE */
            }
            wr32(m, sc_buf, (uint32_t)mult);        /* 0x0B1EB2 */
            r->a[0] = pl;
            r->a[2] = sc_buf;
            push_long(m, r, 0x000B1EBAu);           /* 0x0B1EB4 jsr $b4752.l */
            if (pb_0B4752(m, r) < 0) return -1;

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B1EBA movem.l (a7)+, d0/a0-a2 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[1] = rd32(m, r->a[7] + 8u);
            r->a[2] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;

            d4b = rd8(m, a1 + 2u);                  /* 0x0B1EBE */
            if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0B1EC2..0x0B1ED4 */
                d4b = (uint8_t)(d4b + 0x3Fu);       /* 0x0B1ED6 */
            } else {
                d4b = (uint8_t)(d4b + 0x30u);       /* 0x0B1EDC */
            }
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
            push_long(m, r, 0x000B1EE4u);           /* 0x0B1EE0 bsr.w $b2166 */
            if (pb_0B2166(m, r) < 0) return -1;
            push_long(m, r, 0x000B1EE8u);           /* 0x0B1EE4 bsr.w $b21a2 */
            if (pb_0B21A2(m, r) < 0) return -1;
            push_long(m, r, 0x000B1EECu);           /* 0x0B1EE8 bsr.w $b206c */
            if (pb_0B206C(m, r) < 0) return -1;
            if ((rd8(m, 0x0041F841u) & 0x08u) == 0u) { /* 0x0B1EEC */
                wr16(m, a0 + 0x3Au, (uint16_t)(rd16(m, a0 + 0x3Au) + 1u)); /* 0x0B1EF6 */
            }
        }

        d0 = (uint16_t)(rd32(m, r->a[7] + 0u) & 0xFFFFu); /* 0x0B1EFA movem.l (a7)+, d0/a1 */
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a1 += 0x10u;                                /* 0x0B1EFE */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B1F04 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                  /* 0x0B1F08 rts */
    return 0;
}

/* ROM 0x0B18CE: Mark all unanchored connected non-empty neighbors of A1 with bit 6 of +0x01. */
static int pb_0B18CE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = 5u;

    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);

    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        push_long(m, r, 0x000B18DAu);
        if (pb_0B1494(m, r) < 0) return -1;
        uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);
        uint32_t a2 = r->a[2];
        if ((rd8(m, a2) & 0x80u) != 0u && d1b != 0u && d1b != 0xFFu &&
            (rd8(m, a2 + 1u) & 0x80u) == 0u) {
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x40u));
        }
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B178E: Flood-fill from ceiling anchors (type 0x20) to flag floating bubbles. */
static int pb_0B178E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x000B17BEu) {                     /* dead code: unreachable after 0x0B17BC bra.b $b17d6 */
        wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) | 0x10u)); /* 0x0B17BE */
        r->pc = 0x000B17C2u;
        return 0;
    }

    uint32_t a1 = r->a[4];                          /* 0x0B178E */
    uint16_t d0 = rd16(m, 0x0041F788u);             /* 0x0B1790 */
    uint8_t d1b;

    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B1796..0x0B179A */
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0u || t == 0xFFu) {            /* 0x0B179C..0x0B17AA */
                wr8(m, r->a[0] + 0u, 0u);           /* 0x0B17D0 */
                wr8(m, r->a[0] + 1u, 0u);           /* 0x0B17D2 */
            } else if (t == 0x20u) {                /* 0x0B17AE..0x0B17B4 */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B17B6..0x0B17BC */
            } else {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x7Fu)); /* 0x0B17C2 */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0xBFu)); /* 0x0B17C8..0x0B17CE */
            }
        }
        a1 += 0x10u;                                /* 0x0B17D6 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B17DC */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];                                   /* 0x0B17E0 */
    d0 = rd16(m, 0x0041F788u);                      /* 0x0B17E2 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 2u) == 0x20u) { /* 0x0B17E8..0x0B17F4 */
            push_long(m, r, 0x000B17FAu);           /* 0x0B17F6 */
            if (pb_0B18CE(m, r) < 0) return -1;
        }
        a1 += 0x10u;                                /* 0x0B17FA */
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B1800 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    for (;;) {
        int found = 0;
        a1 = r->a[4];                               /* 0x0B1804 */
        d0 = rd16(m, 0x0041F788u);                  /* 0x0B1806 */
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&       /* 0x0B180C..0x0B1810 */
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&  /* 0x0B1812..0x0B1818 */
                (rd8(m, a1 + 1u) & 0x40u) != 0u) {  /* 0x0B181A..0x0B1820 */
                found = 1;
                break;
            }
            a1 += 0x10u;                            /* 0x0B1822 */
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B1828 */
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        if (!found) {                               /* 0x0B182C */
            break;
        }
        a1 = r->a[4];                               /* 0x0B182E */
        d0 = rd16(m, 0x0041F788u);                  /* 0x0B1830 */
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0);
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&       /* 0x0B1836..0x0B183A */
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&  /* 0x0B183C..0x0B1842 */
                (rd8(m, a1 + 1u) & 0x40u) != 0u) {  /* 0x0B1844..0x0B184A */
                wr8(m, a1, (uint8_t)(rd8(m, a1) & ~0x10u)); /* 0x0B184C */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1850 */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & ~0x40u)); /* 0x0B1856 */
                push_long(m, r, 0x000B1860u);       /* 0x0B185C */
                if (pb_0B18CE(m, r) < 0) return -1;
            }
            a1 += 0x10u;                            /* 0x0B1860 */
            r->a[1] = a1;
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B1866 */
            r->d[0] = set_word(r->d[0], d0);
            if (d0 == 0xFFFFu) {
                break;                              /* 0x0B186A */
            }
        }
    }

    d1b = 0u;                                       /* 0x0B186C */
    a1 = r->a[4];                                   /* 0x0B186E */
    d0 = rd16(m, 0x0041F788u);                      /* 0x0B1870 */
    for (;;) {
        if ((rd8(m, a1 + 1u) & 0x80u) == 0u) {      /* 0x0B1876..0x0B187C */
            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1880 */
            d1b = 1u;                               /* 0x0B1884 */
        }
        a1 += 0x10u;                                /* 0x0B1888 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B188E */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, (r->d[1] & 0xFFFFFF00u) | d1b); /* 0x0B1892 */
    a1 = r->a[4];                                   /* 0x0B1896 */
    d0 = rd16(m, 0x0041F788u);                      /* 0x0B1898 */
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B189E..0x0B18A2 */
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x7Fu)); /* 0x0B18A4 */
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0xBFu)); /* 0x0B18AA */
        }
        a1 += 0x10u;                                /* 0x0B18B0 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B18B6 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = rd32(m, r->a[7]);                     /* 0x0B18BA */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    if (d1b == 0u) {                                /* 0x0B18BE..0x0B18C0 */
        r->sr = (r->sr & 0xFF00u);                  /* 0x0B18C2..0x0B18C6 */
    } else {
        r->sr = (r->sr & 0xFF00u) | 0x0Au;          /* 0x0B18C8 */
    }
    r->a[7] += 4u;                                  /* 0x0B18CC */
    return 0;
}

/* ROM 0x0B1780: Save regs and run flood-fill drop check 0x0B178E. */
static int pb_0B1780(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 28u;                                 /* 0x0B1780 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);
    wr32(m, r->a[7] + 24u, r->a[4]);

    push_long(m, r, 0x000B1788u);                   /* 0x0B1784 */
    if (pb_0B178E(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B1788 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[4] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;                                  /* 0x0B178C */
    return 0;
}

/* ROM 0x0B1B6A: Mark isolated anchor blocks (type 0x20) to drop in mode 1. */
static int pb_0B1B6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                          /* 0x0B1B6A */
    uint16_t d0 = rd16(m, 0x0041F788u);             /* 0x0B1B6C */

    for (;;) {                                      /* 0x0B1B72..0x0B1B7E */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & ~0x80u)); /* 0x0B1B72 */
        a1 += 0x10u;                                /* 0x0B1B78 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B1B7E */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];                                   /* 0x0B1B82 */
    d0 = rd16(m, 0x0041F788u);                      /* 0x0B1B84 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B1B8A..0x0B1B8E */
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0u || t == 0xFFu) {            /* 0x0B1B92..0x0B1BA0 */
                wr8(m, a1 + 0u, 0u);                /* 0x0B1C38 */
                wr8(m, a1 + 1u, 0u);                /* 0x0B1C3A */
            } else if (t != 0x20u) {                /* 0x0B1BA4..0x0B1BAA */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C30..0x0B1C36 */
            } else {
                int skip = 0;
                if (rd16(m, 0x0041F76Eu) == 2u &&   /* 0x0B1BAE..0x0B1BB6 */
                    (rd8(m, 0x0041F844u) & 2u) == 0u && /* 0x0B1BB8..0x0B1BC0 */
                    rd8(m, a1 + 5u) < 2u) {         /* 0x0B1BC2..0x0B1BC8 */
                    skip = 1;
                }
                if (!skip) {
                    wr8(m, 0x0041F826u, 0u);        /* 0x0B1BCC */
                    wr8(m, 0x0041F827u, 0u);        /* 0x0B1BD2 */
                    r->a[7] -= 16u;                 /* 0x0B1BD8 */
                    wr32(m, r->a[7] + 0u, r->d[0]);
                    wr32(m, r->a[7] + 4u, a1);
                    wr32(m, r->a[7] + 8u, r->a[2]);
                    wr32(m, r->a[7] + 12u, r->a[3]);
                    uint16_t dir = 5u;              /* 0x0B1BDC */
                    r->d[0] = set_word(r->d[0], dir);
                    for (;;) {
                        push_long(m, r, 0x000B1BE4u); /* 0x0B1BE0 */
                        if (pb_0B1494(m, r) < 0) return -1;
                        uint8_t nb = (uint8_t)(r->d[1] & 0xFFu);
                        if (nb != 0u && nb != 0xFFu) { /* 0x0B1BE4..0x0B1BEE */
                            if (nb == 0x20u) {      /* 0x0B1BF0..0x0B1BF4 */
                                wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u)); /* 0x0B1BF6..0x0B1BFC */
                            } else {
                                wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) + 1u)); /* 0x0B1BFE */
                            }
                        }
                        dir = (uint16_t)(dir - 1u); /* 0x0B1C04 */
                        r->d[0] = set_word(r->d[0], dir);
                        if (dir == 0xFFFFu) {
                            break;
                        }
                    }
                    r->d[0] = rd32(m, r->a[7] + 0u); /* 0x0B1C08 */
                    a1 = rd32(m, r->a[7] + 4u);
                    r->a[2] = rd32(m, r->a[7] + 8u);
                    r->a[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;

                    if (rd8(m, 0x0041F826u) == 0u) { /* 0x0B1C0C..0x0B1C12 */
                        if (rd8(m, 0x0041F827u) == 0u) { /* 0x0B1C14..0x0B1C1A */
                            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1C1C..0x0B1C20 */
                        }
                        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C30..0x0B1C36 */
                    } else if (rd8(m, 0x0041F827u) == 0u) { /* 0x0B1C22..0x0B1C28 */
                        wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1C2A..0x0B1C2E */
                    }
                }
            }
        }
        a1 += 0x10u;                                /* 0x0B1C3E */
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B1C44 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    for (;;) {
        int restarted = 0;
        a1 = r->a[4];                               /* 0x0B1C48 */
        d0 = rd16(m, 0x0041F788u);                  /* 0x0B1C4A */
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0);
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&       /* 0x0B1C50..0x0B1C54 */
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&  /* 0x0B1C56..0x0B1C5C */
                (rd8(m, a1) & 0x10u) == 0u) {       /* 0x0B1C5E..0x0B1C62 */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C64 */
                r->a[7] -= 16u;                     /* 0x0B1C6A */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, a1);
                wr32(m, r->a[7] + 8u, r->a[2]);
                wr32(m, r->a[7] + 12u, r->a[3]);
                uint16_t dir = 5u;                  /* 0x0B1C6E */
                r->d[0] = set_word(r->d[0], dir);
                for (;;) {
                    push_long(m, r, 0x000B1C76u);   /* 0x0B1C72 */
                    if (pb_0B1494(m, r) < 0) return -1;
                    uint8_t nb = (uint8_t)(r->d[1] & 0xFFu);
                    uint32_t a2 = r->a[2];
                    if (nb != 0u) {                 /* 0x0B1C76 0x0B1C7A */
                        if (nb != 0xFFu) {          /* 0x0B1C7C 0x0B1C80 */
                            if (nb == 0x20u) {      /* 0x0B1C82 0x0B1C86 */
                                if ((rd8(m, a2 + 1u) & 0x80u) == 0u) { /* 0x0B1C88 0x0B1C8E */
                                    if ((rd8(m, a2) & 0x10u) != 0u) { /* 0x0B1C90 0x0B1C94 */
                                        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x10u)); /* 0x0B1C96 */
                                    }
                                }
                            }
                        }
                    }
                    dir = (uint16_t)(dir - 1u);     /* 0x0B1C9A */
                    r->d[0] = set_word(r->d[0], dir);
                    if (dir == 0xFFFFu) {
                        break;
                    }
                }
                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0B1C9E */
                a1 = rd32(m, r->a[7] + 4u);
                r->a[2] = rd32(m, r->a[7] + 8u);
                r->a[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                restarted = 1;                      /* 0x0B1CA2 */
                break;
            }
            a1 += 0x10u;                            /* 0x0B1CA4 */
            r->a[1] = a1;
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B1CAA */
            r->d[0] = set_word(r->d[0], d0);
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        if (!restarted) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x0B1CAE */
    return 0;
}

/* ROM 0x0B1B52: When stage state == 1, run anchor-block drop check 0x0B1B6A. */
static int pb_0B1B52(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0B1B52..0x0B1B5A */
        r->a[7] -= 36u;                             /* 0x0B1B5C */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->a[0]);
        wr32(m, r->a[7] + 20u, r->a[1]);
        wr32(m, r->a[7] + 24u, r->a[2]);
        wr32(m, r->a[7] + 28u, r->a[3]);
        wr32(m, r->a[7] + 32u, r->a[4]);

        push_long(m, r, 0x000B1B64u);               /* 0x0B1B60 */
        if (pb_0B1B6A(m, r) < 0) return -1;

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B1B64 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->a[0] = rd32(m, r->a[7] + 16u);
        r->a[1] = rd32(m, r->a[7] + 20u);
        r->a[2] = rd32(m, r->a[7] + 24u);
        r->a[3] = rd32(m, r->a[7] + 28u);
        r->a[4] = rd32(m, r->a[7] + 32u);
        r->a[7] += 36u;
    }
    r->a[7] += 4u;                                  /* 0x0B1B68 */
    return 0;
}

/* ROM 0x0B1F9C: Spawn popping/falling objects for all flagged grid slots. */
static int pb_0B1F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[4];                          /* 0x0B1FA8 */
    uint16_t d0 = rd16(m, 0x0041F788u);             /* 0x0B1FAA */
    uint32_t d1 = 0u;                               /* 0x0B1FB0 */

    wr8(m, a0 + 0x5Eu, (uint8_t)(rd8(m, a0 + 0x5Eu) + 1u)); /* 0x0B1F9C */
    wr8(m, a0 + 0x5Eu, (uint8_t)(rd8(m, a0 + 0x5Eu) & 7u)); /* 0x0B1FA2 */
    d1 = (uint16_t)d0;                              /* 0x0B1FB2 */
    d1 = (uint16_t)(d1 << 4);                       /* 0x0B1FB4 */
    a1 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x0B1FB6 */
    d1 = 0u;                                        /* 0x0B1FB8 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;

    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u &&           /* 0x0B1FBA..0x0B1FBE */
            (rd8(m, a1) & 0x10u) != 0u) {           /* 0x0B1FC2..0x0B1FC6 */
            push_long(m, r, d1);                    /* 0x0B1FC8 */
            push_long(m, r, 0x000B1FD0u);           /* 0x0B1FCC */
            if (pb_0B206C(m, r) < 0) return -1;
            d1 = rd32(m, r->a[7]);                  /* 0x0B1FD0 */
            r->a[7] += 4u;
            uint32_t a2 = r->a[2];
            wr8(m, a2 + 3u, (uint8_t)(d1 & 0xFFu)); /* 0x0B1FD4 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) + 2u); /* 0x0B1FD8 */
            r->d[1] = d1;
            uint8_t d3b = rd8(m, a0 + 0x5Eu);       /* 0x0B1FDA */
            d3b = (uint8_t)(d3b + 1u);              /* 0x0B1FDE */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            wr8(m, a2 + 5u, d3b);                   /* 0x0B1FE2 */
            if (rd8(m, a2 + 2u) != 0x20u) {         /* 0x0B1FE6..0x0B1FEC */
                wr16(m, a0 + 0x3Cu, (uint16_t)(rd16(m, a0 + 0x3Cu) + 1u)); /* 0x0B1FEE */
            }
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & 0xF0u)); /* 0x0B1FF2 */
            uint8_t hi = (uint8_t)((d1 >> 8) & 0x0Fu); /* 0x0B1FF8..0x0B1FFC */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | hi;
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | hi)); /* 0x0B2000 */
        }
        a1 -= 0x10u;                                /* 0x0B2004 */
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B200A */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x0B200E */
    return 0;
}

/* ROM 0x0B1356: Count active attack/drop objects in A3 pool into A0+0x9E. */
static int pb_0B1356(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a3 = r->a[3];
    uint32_t a1 = a3;                               /* 0x0B135A */
    uint16_t d0 = rd16(m, 0x0041F7B2u);             /* 0x0B135C */

    r->a[7] -= 20u;                                 /* 0x0B1356 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (d0 != 0u) {                                 /* 0x0B1362 */
        uint16_t d1 = 0u;                           /* 0x0B136A */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B1366 */
        for (;;) {
            int active = 0;
            if ((rd8(m, a1) & 0x80u) != 0u) {       /* 0x0B136C 0x0B1370 */
                if ((rd8(m, a1) & 0x20u) != 0u) {   /* 0x0B1372 0x0B1376 */
                    active = 1;
                } else if ((rd8(m, a1) & 0x10u) != 0u) { /* 0x0B1378 0x0B137C */
                    active = 1;
                }
            }
            if (active && rd8(m, a1 + 2u) != 0x20u) { /* 0x0B137E 0x0B1384 */
                d1 = (uint16_t)(d1 + 1u);           /* 0x0B1386 */
            }
            a1 += 0x10u;                            /* 0x0B138A */
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B1390 */
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        wr16(m, a0 + 0x9Eu, d1);                    /* 0x0B1394 */
        if (d1 < 4u && (rd8(m, 0x0041F838u) & 8u) == 0u) { /* 0x0B1398..0x0B13A6 */
            a1 = a3;                                /* 0x0B13A8 */
            d0 = (uint16_t)(rd16(m, 0x0041F7B2u) - 1u); /* 0x0B13AA..0x0B13B0 */
            for (;;) {
                if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 2u) == 0x3Au) { /* 0x0B13B4..0x0B13C0 */
                    wr8(m, a1 + 0u, 0u);            /* 0x0B13C2 */
                    wr8(m, a1 + 1u, 0u);            /* 0x0B13C4 */
                }
                a1 += 0x10u;                        /* 0x0B13C8 */
                d0 = (uint16_t)(d0 - 1u);           /* 0x0B13CE */
                if (d0 == 0xFFFFu) {
                    break;
                }
            }
        }
        r->d[1] = set_word(r->d[1], d1);
    }

    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0B13D2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0B13D6 rts */
    return 0;
}

/* ROM 0x0B22F0: Compact active objects in A3 pool and update $41F7B2 / $41F768. */
static int pb_0B22F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[3];
    uint32_t a2 = r->a[3];
    uint16_t d0 = rd16(m, 0x0041F7B2u);

    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    if (d0 != 0u) {
        a2 += (uint32_t)(int32_t)(int16_t)(d0 << 4);
        d0 = 0u;
        while (a1 < a2) {
            if ((rd8(m, a1) & 0x80u) == 0u) {
                int found = 0;
                for (;;) {
                    if ((rd8(m, a2) & 0x80u) != 0u) {
                        wr32(m, a1 + 0u, rd32(m, a2 + 0u));
                        wr32(m, a1 + 4u, rd32(m, a2 + 4u));
                        wr32(m, a1 + 8u, rd32(m, a2 + 8u));
                        wr32(m, a1 + 12u, rd32(m, a2 + 12u));
                        wr32(m, a2 + 0u, 0u);
                        wr32(m, a2 + 4u, 0u);
                        wr32(m, a2 + 8u, 0u);
                        wr32(m, a2 + 12u, 0u);
                        found = 1;
                        break;
                    }
                    a2 -= 0x10u;
                    if (a2 <= a1) {
                        break;
                    }
                }
                if (!found) {
                    break;
                }
            }
            d0 = (uint16_t)(d0 + 1u);
            a1 += 0x10u;
        }
    }

    wr16(m, 0x0041F7B2u, d0);
    wr32(m, 0x0041F768u, a1);
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B12CC: Scan grid rows >= 5/7/9/11 and update danger height flags in $41F83E/$41F844. */
static int pb_0B12CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x02u));
    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & ~0x20u));
    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & ~0x08u));
    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & ~0x04u));

    a1 += (uint32_t)(int32_t)(int16_t)(d0 << 4);
    r->d[1] = set_word(r->d[1], (uint16_t)(d0 << 4));
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {
            uint8_t row = rd8(m, a1 + 5u);
            if (row >= 5u) {
                wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x08u));
                if (row >= 7u) {
                    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x20u));
                    if (row >= 9u) {
                        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x02u));
                        if (row >= 0x0Bu) {
                            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x04u));
                            break;
                        }
                    }
                }
            }
        }
        a1 -= 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B06AE: Check playfield overflow/danger threshold and update warning shake flags. */
static int pb_0B06AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    push_long(m, r, r->d[0]);

    if (rd16(m, 0x0041F76Eu) == 2u) {
        if ((rd8(m, 0x0041F841u) & 0x20u) != 0u) {
            wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u));
            goto exit_pop;
        }
        uint16_t d0 = (uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 7u);
        r->d[0] = d0;
        if (d0 > rd16(m, 0x0041F7E0u)) {
            return -1;                              /* 0x0B06E0 (no capture reaches it yet, not counted) */
        }
    }

    wr16(m, a0 + 0x1Au, 0u);
    if ((rd8(m, 0x0041F841u) & 0x40u) != 0u) {
        wr16(m, a0 + 0x1Au, 1u);
        uint8_t b = rd8(m, 0x0041F84Cu) & 1u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b == 1u) {
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x04u));
        }
    } else if ((rd8(m, 0x0041F841u) & 0x80u) != 0u) {
        wr16(m, a0 + 0x1Au, 1u);
        uint8_t b = rd8(m, 0x0041F84Cu) & 3u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b == 3u) {
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x04u));
        }
    }

exit_pop:
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B0784: Update shot/ceiling danger warning flags based on difficulty and ceiling step. */
static int pb_0B0784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0b, d1b;

    if (rd8(m, 0x0040AFE4u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    wr8(m, a0 + 0x17u, rd8(m, a0 + 0x16u));

    r->a[7] -= 40u;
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

    if ((rd8(m, 0x0041F83Bu) & 0x20u) != 0u) {
        goto set_flag6;
    }

    {
        uint8_t diff = rd8(m, 0x0040796Cu);
        if (diff == 0u) {
            d1b = 3u;
        } else if (diff == 1u) {
            d1b = 2u;
        } else if (diff == 2u) {
            return -1;                              /* 0x0B07CE (no capture reaches it yet, not counted) */
        } else {
            d1b = 1u;
        }
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    }

    d0b = rd8(m, a0 + 0x3Eu);
    {
        uint16_t mode = rd16(m, 0x0041F76Cu);
        int dbl = 0;
        if (mode == 2u) {
            dbl = 1;
        } else if (mode == 3u) {
            uint16_t d2 = rd16(m, 0x0041F776u);
            r->d[2] = set_word(r->d[2], d2);
            if (d2 < 3u || (d2 & 1u) == 0u) {
                dbl = 1;
            }
        }
        if (dbl) {
            d0b = (uint8_t)(d0b + d0b);
        }
    }
    d0b = (uint8_t)(d0b + d1b);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    {
        uint8_t cur = rd8(m, a0 + 0x17u);
        if ((rd8(m, 0x0041F841u) & 0x40u) != 0u) {
            if (d0b <= cur) {
                wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u));
                goto exit_pop;
            }
            goto set_flag6;
        }
        if ((rd8(m, 0x0041F841u) & 0x80u) != 0u) {
            if (d0b <= cur) {
                goto set_flag6;
            }
            goto set_flag7;
        }
        d0b = (uint8_t)(d0b - 1u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b <= cur) {
            goto set_flag7;
        }
        goto exit_pop;
    }

set_flag7:
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x80u));
    goto check_sfx;

set_flag6:
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x40u));

check_sfx:
    if ((rd8(m, 0x0041F841u) & 0x04u) == 0u) {
        wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x04u));
        push_word(m, r, 0x0010u);
        push_long(m, r, 0x000B0870u);
        if (Pb_003C72(m, r) < 0) return -1;
        r->a[7] += 2u;
    }

exit_pop:
    r->d[0] = rd32(m, r->a[7] + 0u);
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
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B1158: Check attack-row flags in $41F847 and push playfield if set. */
static int pb_0B1158(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if ((rd8(m, 0x0041F847u) & 0x0Cu) != 0u) {
        return -1;                                  /* 0x0B1172 (no capture reaches it yet, not counted) */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B0906: Shift playfield bubbles down one row when ceiling drop triggers. */
static int pb_0B0906(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (rd16(m, 0x0041F76Eu) == 2u && (rd8(m, 0x0041F844u) & 2u) != 0u) {
        goto exit_pop;
    }
    if ((rd8(m, 0x0041F83Bu) & 0x20u) == 0u) {
        goto exit_pop;
    }
    return -1;                                      /* 0x0B092C (no capture reaches it yet, not counted) */

exit_pop:
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B0374: Scan active grid for bubbles below row 12; pop matching bubbles or count obstacles. */
static int pb_0B0374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint16_t d1 = (uint16_t)(d0 << 4);

    wr16(m, 0x0041F7CAu, 0u);
    wr16(m, 0x0041F7CCu, 0u);
    a2 += (uint32_t)(int32_t)(int16_t)d1;
    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], d0);
    r->a[2] = a2;

    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {
            if (rd8(m, a2 + 5u) < 0x0Cu) {
                break;
            }
            uint8_t t = rd8(m, a2 + 2u);
            if (t != 0x20u) {
                if (t == 0x23u || (t >= 0x25u && t < 0x30u)) {
                    return -1;                      /* 0x0B03BE (no capture reaches it yet, not counted) */
                }
                wr16(m, 0x0041F7CCu, (uint16_t)(rd16(m, 0x0041F7CCu) + 1u));
            }
        }
        a2 -= 0x10u;
        r->a[2] = a2;
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B032C: Handle grid pop/drop cascade and sound trigger during shot resolution. */
static int pb_0B032C(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F772u) == 2u) {
        push_long(m, r, 0x000B033Cu);
        if (pb_0B0374(m, r) < 0) return -1;
        if (rd16(m, 0x0041F7CAu) != 0u) {
            return -1;                              /* 0x0B0344 (no capture reaches it yet, not counted) */
        }
        if (rd16(m, 0x0041F7CCu) != 0u) {
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x01u));
            push_word(m, r, 0x0009u);
            push_long(m, r, 0x000B036Eu);
            if (Pb_003C72(m, r) < 0) return -1;
            r->a[7] += 2u;
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* partial 0x003E00: stop/release sound entry arg0 via table A5-0x1B5C and C00480 ring. */
static int pb_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);
    r->a[1] = a1;
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4));
    d0w = rd8(m, a0);
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2));
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, a2 + ch);

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            wr8(m, a2, 0u);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);
    wr16(m, a1 + 0x480u, d1w);
    r->sr = (r->sr & 0xFFE0u) | ((d1w == 0u) ? 0x04u : 0u) | ((d1w & 0x8000u) ? 0x08u : 0u);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_0AFEA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int seg_0B00C8 = 0;

    switch (r->pc) {
    case 0x000B00C8u: seg_0B00C8 = 1; goto L_0B00C8_seg;
    case 0x000B0108u: goto L_0B0108_seg;
    case 0x000B17BEu: return pb_0B178E(m, r);
    default: break;
    }

    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x01u)); /* 0x0AFEA6 */
    push_long(m, r, 0x000AFEB4u);                   /* 0x0AFEAE jsr $b22f0.l */
    if (pb_0B22F0(m, r) < 0) return -1;
    push_long(m, r, 0x000AFEBAu);                   /* 0x0AFEB4 jsr $8cba6.l */
    if (Pb_08CBA6(m, r) < 0) return -1;
    push_long(m, r, 0x000AFEC0u);                   /* 0x0AFEBA jsr $8d01a.l */
    if (Pb_08D01A(m, r) < 0) return -1;
    wr8(m, 0x0041F867u, 0u);                        /* 0x0AFEC0 clr.b $41f867.l */

    r->a[7] -= 20u;                                 /* 0x0AFEC6 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000AFECEu);                   /* 0x0AFECA bsr.w $b12cc */
    if (pb_0B12CC(m, r) < 0) return -1;

    if ((rd8(m, 0x0041F841u) & 0x08u) != 0u) {      /* 0x0AFECE */
        goto L_0B00EC;                              /* 0x0AFED6 */
    }
    if ((rd8(m, 0x0041F838u) & 0x40u) != 0u) {      /* 0x0AFEDA */
        goto L_0B020C;                              /* 0x0AFEE2 */
    }
    if ((rd8(m, a0) & 0x80u) != 0u) {               /* 0x0AFEE6 */
        if ((rd8(m, a0) & 0x40u) != 0u) {           /* 0x0AFEEC */
            goto L_0AFFE8;                          /* 0x0AFEF0 */
        }
        if ((rd8(m, a0) & 0x08u) != 0u) {           /* 0x0AFEF4 */
            goto finish_sfx;                        /* 0x0AFEF8 */
        }
    }                                               /* 0x0AFEEA */

    if ((rd8(m, 0x0041F838u) & 0x08u) != 0u) {      /* 0x0AFEFC */
        goto L_0B02DA;                              /* 0x0AFF04 */
    }

    wr8(m, a0 + 0x1Eu, 0u);                         /* 0x0AFF08 */
    if (rd16(m, 0x0041F76Cu) != 1u) {               /* 0x0AFF0C */
        if ((rd8(m, 0x0041F83Eu) & 0x40u) == 0u) {  /* 0x0AFF18 */
            push_long(m, r, 0x000AFF26u);           /* 0x0AFF22 bsr.w $b06ae */
            if (pb_0B06AE(m, r) < 0) return -1;
            if ((rd8(m, 0x0041F83Bu) & 0x10u) != 0u) { /* 0x0AFF26 */
                goto finish_sfx;                    /* 0x0AFF2E */
            }
            if (rd16(m, a0 + 0x80u) != 0u || rd16(m, a0 + 0x82u) != 0u) { /* 0x0AFF32..0x0AFF3C */
                wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x04u)); /* 0x0AFF3E */
                goto finish_sfx;                    /* 0x0AFF46 */
            }
        } else {                                    /* 0x0AFF20 */
            wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x40u)); /* 0x0AFF4A */
        }
    }                                               /* 0x0AFF14 */

    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0AFF52 */
        goto finish_sfx;                            /* 0x0AFF5A */
    }
    push_long(m, r, 0x000AFF62u);                   /* 0x0AFF5E bsr.w $b0784 */
    if (pb_0B0784(m, r) < 0) return -1;
    push_long(m, r, 0x000AFF66u);                   /* 0x0AFF62 bsr.w $b1158 */
    if (pb_0B1158(m, r) < 0) return -1;
    push_long(m, r, 0x000AFF6Au);                   /* 0x0AFF66 bsr.w $b0906 */
    if (pb_0B0906(m, r) < 0) return -1;
    push_long(m, r, 0x000AFF6Eu);                   /* 0x0AFF6A bsr.w $b032c */
    if (pb_0B032C(m, r) < 0) return -1;
    if ((rd8(m, 0x0041F841u) & 0x20u) != 0u) {      /* 0x0AFF6E */
        goto finish_sfx;                            /* 0x0AFF76 */
    }
    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0AFF7A */
        goto finish_sfx;                            /* 0x0AFF82 */
    }

    wr32(m, a0 + 0x00u, 0u);                        /* 0x0AFF86 */
    wr32(m, a0 + 0x04u, 0u);                        /* 0x0AFF88 */
    wr32(m, a0 + 0x08u, 0u);                        /* 0x0AFF8C */
    wr32(m, a0 + 0x0Cu, 0u);                        /* 0x0AFF90 */
    wr32(m, a0 + 0x20u, 0u);                        /* 0x0AFF94 */
    wr32(m, a0 + 0x24u, 0u);                        /* 0x0AFF98 */
    wr32(m, a0 + 0x28u, 0u);                        /* 0x0AFF9C */
    wr32(m, a0 + 0x2Cu, 0u);                        /* 0x0AFFA0 */
    wr16(m, a0 + 0xA0u, 0u);                        /* 0x0AFFA4 */
    wr8(m, a0 + 0x15u, 0xFFu);                      /* 0x0AFFA8 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x08u));      /* 0x0AFFAE */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x80u));      /* 0x0AFFB2 */

    for (;;) {                                      /* 0x0AFFB6..0x0AFFC2 */
        uint8_t next = rd8(m, a0 + 0x11u);
        wr8(m, a0 + 0x02u, next);
        if (next != 0u) {
            break;
        }
        push_long(m, r, 0x000AFFC2u);               /* 0x0AFFBE bsr.w $b2b7e */
        if (pb_0B2B7E(m, r) < 0) return -1;
    }
    push_long(m, r, 0x000AFFC8u);                   /* 0x0AFFC4 bsr.w $b2b7e */
    if (pb_0B2B7E(m, r) < 0) return -1;
    wr16(m, a0 + 0x0Cu, 0x0040u);                   /* 0x0AFFC8 */
    if (rd16(m, 0x0041F76Eu) == 1u) {               /* 0x0AFFCE */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + 0x48u)); /* 0x0AFFD8 */
    }                                               /* 0x0AFFD6 */
    wr16(m, a0 + 0x0Eu, 0x00AEu);                   /* 0x0AFFDE */
    goto finish_sfx;                                /* 0x0AFFE4 */

L_0AFFE8:
    wr8(m, 0x0041F833u, 0u);                        /* 0x0AFFE8 */
    for (;;) {
        push_long(m, r, 0x000AFFF2u);               /* 0x0AFFEE bsr.w $b4ebe */
        if (Pb_0B4EBE(m, r) < 0) return -1;
        wr8(m, 0x0041F833u, (uint8_t)(rd8(m, 0x0041F833u) + 1u)); /* 0x0AFFF2 */
        push_long(m, r, 0x000AFFFEu);               /* 0x0AFFFA bsr.w $b39f8 */
        if (Pb_0B39F8(m, r) < 0) return -1;
        if ((r->d[1] & 0xFFFFu) != 0u) {            /* 0x0AFFFE */
            push_word(m, r, 0x0012u);               /* 0x0B0002 */
            push_long(m, r, 0x000B000Cu);           /* 0x0B0006 jsr $3c72.l */
            if (Pb_003C72(m, r) < 0) return -1;
            r->a[7] += 2u;                          /* 0x0B000C */
        }                                           /* 0x0B0000 */
        if ((rd8(m, a0) & 0x80u) == 0u) {           /* 0x0B0010 */
            if (rd8(m, a0 + 2u) != 0x22u) {         /* 0x0B0016 */
                goto finish_sfx;                    /* 0x0B001C */
            }
            goto L_0B02A2;                          /* 0x0B0020 */
        }                                           /* 0x0B0014 */
        if ((rd8(m, 0x0041F838u) & 1u) == 0u && rd8(m, a0 + 2u) != 0x22u) { /* 0x0B0024..0x0B0036 */
            uint16_t rem = (uint16_t)(rd16(m, 0x0041F78Cu) - 1u); /* 0x0B0038 */
            wr16(m, 0x0041F78Cu, rem);
            if (rem == 0xFFFFu) {                   /* 0x0B0040 */
                push_word(m, r, 0x0012u);           /* 0x0B0042 */
                push_long(m, r, 0x000B004Cu);       /* 0x0B0046 jsr $3c72.l */
                if (Pb_003C72(m, r) < 0) return -1;
                r->a[7] += 2u;                      /* 0x0B004C */
                wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x01u)); /* 0x0B0050 */
                if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0B0054..0x0B0066 */
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x20u)); /* 0x0B0068 */
                    wr8(m, a0 + 6u, 0u);            /* 0x0B006E */
                    wr8(m, a0 + 7u, 0u);            /* 0x0B0072 */
                }
                r->a[1] = rd32(m, 0x0041F680u);     /* 0x0B0076 */
                goto attach_bubble;                 /* 0x0B007C */
            }
        } else {
            push_long(m, r, 0x000B0084u);           /* 0x0B0080 bsr.w $b3b1e */
            if (Pb_0B3B1E(m, r) < 0) return -1;
            if ((rd8(m, a0) & 0x01u) != 0u) {       /* 0x0B0084 */
                goto attach_bubble;                 /* 0x0B0088 */
            }
        }
L_0B008C:
        if (rd8(m, 0x0041F833u) >= 6u) {            /* 0x0B008C */
            break;
        }                                           /* 0x0B0094 */
    }
    goto finish_sfx;

L_0B00EC:
    wr16(m, a0 + 0xE6u, (uint16_t)(rd16(m, a0 + 0xE6u) + 1u)); /* 0x0B00EC */
    if (rd16(m, a0 + 0xE6u) < 0x18u) {              /* 0x0B00F2..0x0B00F8 */
        goto finish_sfx;                            /* 0x0B014C */
    }
    wr16(m, a0 + 0xE6u, 0u);                        /* 0x0B00FC */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x08u)); /* 0x0B0100 */
L_0B0108_seg:
    if ((rd8(m, a0 + 1u) & 0x01u) != 0u) {          /* 0x0B0108..0x0B010E (game never sets bit 0 of 1(a0)) */
        r->a[7] -= 8u;                              /* 0x0B0110 movem.l d0/a1, -(a7) (ROM bug: never popped) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        push_long(m, r, 0x000B011Au);               /* 0x0B0114 jsr $b2234.l */
        if (Pb_0B2234(m, r) < 0) return -1;
    }
    if (r->pc == 0x000B0108u) {
        r->pc = 0x000B011Au;
        return 0;
    }
    {
        uint32_t a1 = r->a[4];                      /* 0x0B011A */
        uint16_t d0w = rd16(m, 0x0041F788u);        /* 0x0B011C */
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u && (rd8(m, a1 + 1u) & 0x01u) != 0u) { /* 0x0B0122..0x0B012E */
                r->a[7] -= 8u;                      /* 0x0B0130 */
                wr32(m, r->a[7] + 0u, (r->d[0] & 0xFFFF0000u) | d0w);
                wr32(m, r->a[7] + 4u, a1);
                r->a[1] = a1;
                push_long(m, r, 0x000B013Au);       /* 0x0B0134 jsr $b2234.l */
                if (Pb_0B2234(m, r) < 0) return -1;
                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0B013A */
                d0w = (uint16_t)(r->d[0] & 0xFFFFu);
                a1 = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
            }
            a1 += 0x10u;                            /* 0x0B013E */
            d0w = (uint16_t)(d0w - 1u);             /* 0x0B0144 */
            if (d0w == 0xFFFFu) {
                break;
            }
        }
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0w);
    }
    goto L_0B02BA;                                  /* 0x0B0148 */

attach_bubble:
    if (rd8(m, a0 + 2u) == 0x22u) {                 /* 0x0B0150 */
        uint8_t hit = rd8(m, r->a[1] + 2u);         /* 0x0B0156 */
        int special = 0;
        if (hit == 0x20u) {                         /* 0x0B0158 0x0B015E */
            special = 1;
        } else if (hit == 0x23u) {                  /* 0x0B0160 0x0B0166 */
            special = 1;
        } else if (hit >= 0x25u) {                  /* 0x0B0168 0x0B016E */
            if (hit < 0x30u) {                      /* 0x0B0170 0x0B0176 */
                special = 1;
            }
        }
        if (special) {
            push_word(m, r, 0x000Eu);               /* 0x0B019C */
            push_long(m, r, 0x000B01A6u);           /* 0x0B01A0 jsr $3e00.l */
            if (pb_003E00(m, r) < 0) return -1;
            r->a[7] += 2u;                          /* 0x0B01A6 */
            r->a[7] -= 8u;                          /* 0x0B01AA */
            wr32(m, r->a[7] + 0u, r->a[0]);
            wr32(m, r->a[7] + 4u, r->a[1]);
            r->a[1] = a0;                           /* 0x0B01AE */
            wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) | 0x10u)); /* 0x0B01B0 */
            push_long(m, r, 0x000B01B8u);           /* 0x0B01B4 bsr.w $b206c */
            if (pb_0B206C(m, r) < 0) return -1;
            r->a[0] = rd32(m, r->a[7] + 0u);        /* 0x0B01B8 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            goto L_0B02BA;                          /* 0x0B01BC */
        }
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x01u)); /* 0x0B0178 */
        wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) | 0x20u)); /* 0x0B017C */
        push_long(m, r, 0x000B0184u);               /* 0x0B0180 bsr.w $b206c */
        if (pb_0B206C(m, r) < 0) return -1;
        push_long(m, r, 0x000B0188u);               /* 0x0B0184 bsr.w $b1780 */
        if (pb_0B1780(m, r) < 0) return -1;
        push_long(m, r, 0x000B018Cu);               /* 0x0B0188 bsr.w $b1b52 */
        if (pb_0B1B52(m, r) < 0) return -1;
        push_long(m, r, 0x000B0190u);               /* 0x0B018C bsr.w $b1f9c */
        if (pb_0B1F9C(m, r) < 0) return -1;
        push_long(m, r, 0x000B0194u);               /* 0x0B0190 bsr.w $b1970 */
        if (Pb_0B1970(m, r) < 0) return -1;
        push_long(m, r, 0x000B0198u);               /* 0x0B0194 bsr.w $b1356 */
        if (pb_0B1356(m, r) < 0) return -1;
        goto L_0B008C;                              /* 0x0B0198 */
    }
    if (rd8(m, a0 + 2u) == 0x21u) {                 /* 0x0B01C0 */
        uint8_t hit = rd8(m, r->a[1] + 2u);
        if (hit < 9u) {                             /* 0x0B01CA..0x0B01D0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | hit; /* 0x0B01D4 */
            push_long(m, r, 0x000B01DCu);           /* 0x0B01D8 bsr.w $b1db6 */
            if (Pb_0B1DB6(m, r) < 0) return -1;
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x08u)); /* 0x0B01DC */
            wr16(m, a0 + 0xE6u, 0u);                /* 0x0B01E4 */
            push_word(m, r, 0x000Fu);               /* 0x0B01E8 */
            push_long(m, r, 0x000B01F2u);           /* 0x0B01EC jsr $3c72.l */
            if (Pb_003C72(m, r) < 0) return -1;
            r->a[7] += 2u;                          /* 0x0B01F2 */
        }                                           /* 0x0B01C6 */
        r->a[7] -= 8u;                              /* 0x0B01F6 */
        wr32(m, r->a[7] + 0u, r->a[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        r->a[1] = a0;                               /* 0x0B01FA */
        wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) | 0x20u)); /* 0x0B01FC */
        push_long(m, r, 0x000B0204u);               /* 0x0B0200 bsr.w $b206c */
        if (pb_0B206C(m, r) < 0) return -1;
        r->a[0] = rd32(m, r->a[7] + 0u);            /* 0x0B0204 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        goto L_0B02A2;                              /* 0x0B0208 */
    }

L_0B020C:
    push_long(m, r, 0x000B0210u);                   /* 0x0B020C bsr.w $b4526 */
    if (pb_0B4526(m, r) < 0) return -1;
    if ((rd8(m, 0x0041F838u) & 0x40u) != 0u) {      /* 0x0B0210 */
        goto finish_sfx;                            /* 0x0B0218 */
    }
    if (rd8(m, a0 + 0x8Fu) != 0u) {                 /* 0x0B021C */
        r->a[7] -= 8u;                              /* 0x0B0224 movem.l a0-a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->a[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        r->a[1] = a0;                               /* 0x0B0228 */
        wr16(m, 0x0041F7CAu, 0u);                   /* 0x0B022E */
        for (uint16_t dir = 0u; dir < 6u; dir++) {  /* 0x0B022A..0x0B0260 */
            r->a[7] -= 12u;                         /* 0x0B0234 */
            wr32(m, r->a[7] + 0u, (r->d[0] & 0xFFFF0000u) | dir);
            wr32(m, r->a[7] + 4u, r->a[1]);
            wr32(m, r->a[7] + 8u, r->a[2]);
            r->d[0] = set_word(r->d[0], dir);
            push_long(m, r, 0x000B023Cu);           /* 0x0B0238 bsr.w $b1494 */
            if (pb_0B1494(m, r) < 0) return -1;
            if ((uint8_t)(r->d[1] & 0xFFu) == 0x21u) { /* 0x0B023C */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B0242 */
                wr8(m, r->a[2], (uint8_t)(rd8(m, r->a[2]) | 0x20u)); /* 0x0B024A */
                r->a[1] = r->a[2];                  /* 0x0B024E */
                push_long(m, r, 0x000B0254u);       /* 0x0B0250 bsr.w $b206c */
                if (pb_0B206C(m, r) < 0) return -1;
            }
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B0254 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        }
        r->d[0] = set_word(r->d[0], 6u);
        r->a[0] = rd32(m, r->a[7] + 0u);            /* 0x0B0262 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        if (rd16(m, 0x0041F7CAu) != 0u) {           /* 0x0B0266 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x0B026E */
            push_long(m, r, 0x000B0276u);           /* 0x0B0272 bsr.w $b1df6 */
            if (Pb_0B1DF6(m, r) < 0) return -1;
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x08u)); /* 0x0B0276 */
            wr16(m, a0 + 0xE6u, 0u);                /* 0x0B027E */
            push_word(m, r, 0x000Fu);               /* 0x0B0282 */
            push_long(m, r, 0x000B028Cu);           /* 0x0B0286 jsr $3c72.l */
            if (Pb_003C72(m, r) < 0) return -1;
            r->a[7] += 2u;                          /* 0x0B028C */
            goto L_0B00E0;                          /* 0x0B0290 */
        }
    }
    r->a[2] = rd32(m, 0x0041F694u);                 /* 0x0B0298 */
    push_long(m, r, 0x000B02A2u);                   /* 0x0B029E bsr.w $b1642 */
    if (pb_0B1642(m, r) < 0) return -1;
L_0B02A2:
    push_long(m, r, 0x000B02A6u);                   /* 0x0B02A2 bsr.w $b1902 */
    if (pb_0B1902(m, r) < 0) return -1;
    push_long(m, r, 0x000B02AAu);                   /* 0x0B02A6 bsr.w $b1e40 */
    if (pb_0B1E40(m, r) < 0) return -1;
    if ((rd8(m, 0x0041F83Eu) & 1u) != 0u || rd16(m, a0 + 0x3Au) != 0u) { /* 0x0B02AA..0x0B02B8 */
L_0B02BA:
        push_long(m, r, 0x000B02BEu);               /* 0x0B02BA bsr.w $b1780 */
        if (pb_0B1780(m, r) < 0) return -1;
        push_long(m, r, 0x000B02C2u);               /* 0x0B02BE bsr.w $b1b52 */
        if (pb_0B1B52(m, r) < 0) return -1;
        push_long(m, r, 0x000B02C6u);               /* 0x0B02C2 bsr.w $b1f9c */
        if (pb_0B1F9C(m, r) < 0) return -1;
        push_long(m, r, 0x000B02CAu);               /* 0x0B02C6 bsr.w $b1970 */
        if (Pb_0B1970(m, r) < 0) return -1;
        push_long(m, r, 0x000B02CEu);               /* 0x0B02CA bsr.w $b1356 */
        if (pb_0B1356(m, r) < 0) return -1;
    }
    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x80u));     /* 0x0B02CE */
    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x40u));     /* 0x0B02D2 */
    goto finish_sfx;                                /* 0x0B02D6 */

L_0B02DA:
    {
        uint32_t a1 = r->a[3];                      /* 0x0B02DA */
        uint16_t d0w = rd16(m, 0x0041F7B2u);        /* 0x0B02DC */
        if (d0w != 0u) {                            /* 0x0B02E2 */
            d0w = (uint16_t)(d0w - 1u);             /* 0x0B02E4 */
            for (;;) {
                if ((rd8(m, a1) & 0x80u) != 0u && (rd8(m, a1) & 0x20u) != 0u) { /* 0x0B02E8..0x0B02F4 */
                    wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x08u)); /* 0x0B02F8 */
                    r->a[1] = a1;
                    r->d[0] = set_word(r->d[0], d0w);
                    push_long(m, r, 0x000B0304u);   /* 0x0B0300 bsr.w $b1442 */
                    if (Pb_0B1442(m, r) < 0) return -1;
                    goto finish_sfx;                /* 0x0B0304 */
                }
                a1 += 0x10u;                        /* 0x0B0306 */
                d0w = (uint16_t)(d0w - 1u);         /* 0x0B030C */
                if (d0w == 0xFFFFu) {
                    break;
                }
            }
        }
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & ~0x08u)); /* 0x0B0310 */
        push_long(m, r, 0x000B031Cu);               /* 0x0B0318 bsr.w $b1408 */
        if (Pb_0B1408(m, r) < 0) return -1;
        if (rd8(m, a0 + 0x1Fu) != 0u) {             /* 0x0B031C */
            wr8(m, a0 + 0x1Eu, (uint8_t)(rd8(m, a0 + 0x1Eu) + 1u)); /* 0x0B0322 */
        }
        goto L_0B02A2;                              /* 0x0B0328 */
    }

finish_sfx:
    if ((rd8(m, 0x0041F867u) & 0x01u) != 0u) {      /* 0x0B0098 0x0B00A0 */
        push_word(m, r, 0x000Cu);                   /* 0x0B00A2 */
        push_long(m, r, 0x000B00ACu);               /* 0x0B00A6 */
        if (Pb_003C72(m, r) < 0) return -1;
        r->a[7] += 2u;                              /* 0x0B00AC */
    }
    if ((rd8(m, 0x0041F867u) & 0x02u) != 0u) {      /* 0x0B00B0 0x0B00B8 */
        push_word(m, r, 0x000Au);                   /* 0x0B00BA */
        push_long(m, r, 0x000B00C4u);               /* 0x0B00BE */
        if (Pb_003C72(m, r) < 0) return -1;
        r->a[7] += 2u;                              /* 0x0B00C4 */
    }
L_0B00C8_seg:
    if ((rd8(m, 0x0041F867u) & 0x04u) != 0u) {      /* 0x0B00C8 0x0B00D0 (game never sets bit 2 of $41F867 during 0AFEA6) */
        push_word(m, r, 0x000Du);                   /* 0x0B00D2 */
        push_long(m, r, 0x000B00DCu);               /* 0x0B00D6 */
        if (Pb_003C72(m, r) < 0) return -1;
        r->a[7] += 2u;                              /* 0x0B00DC */
    }
    if (seg_0B00C8) {
        r->pc = 0x000B00E0u;
        return 0;
    }
L_0B00E0:
    wr8(m, 0x0041F867u, 0u);                        /* 0x0B00E0 */
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0B00E6 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0B00EA rts */
    return 0;
}
