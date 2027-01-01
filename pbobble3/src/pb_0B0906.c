/* ROM 0x0B0906: Shift playfield bubbles down one row when ceiling drop triggers. */
#include "pb_auto.h"

/* 0x000F1E (no capture reaches it yet, not counted) */
static int pb_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    int32_t v = (int32_t)rd32(m, addr);             /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t nv = (uint32_t)(v * 7 + 5);            /* 0x000F22..0x000F2A */
    wr32(m, addr, nv);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (nv >> 16) | (nv << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* 0x0B4C5A (no capture reaches it yet, not counted) */
static int pb_0B4C5A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000B4C60u);                   /* 0x0B4C5A jsr $f1e.l */
    if (pb_000F1E(m, r) < 0) return -1;
    uint32_t d0 = r->d[0];
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x0B4C60 swap d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + rd16(m, 0x0041F84Cu)); /* 0x0B4C62 */
    d0 = (d0 >> 5) | (d0 << 27);                    /* 0x0B4C68 ror.l #$5, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + rd16(m, 0x004079DEu)); /* 0x0B4C6A */
    d0 = d0 + rd32(m, 0x0041F74Cu);                 /* 0x0B4C70 add.l $41f74c.l, d0 */
    d0 = (uint32_t)((int32_t)d0 * 7 + 5);           /* 0x0B4C76..0x0B4C7E */
    d0 = (uint32_t)(-(int32_t)d0);                  /* 0x0B4C80 neg.l d0 */
    wr32(m, 0x0041F74Cu, d0);                       /* 0x0B4C82 move.l d0, $41f74c.l */
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x0B4C88 rts */
    return 0;
}

/* 0x0B4C8A (no capture reaches it yet, not counted) */
static int pb_0B4C8A(const f3mem_t *m, f3regs_t *r)
{
    int32_t v = (int32_t)rd32(m, 0x0041F750u);      /* 0x0B4C8A */
    uint32_t nv = (uint32_t)(v * 7 + 5);            /* 0x0B4C90..0x0B4C98 */
    wr32(m, 0x0041F750u, nv);                       /* 0x0B4C9A */
    r->d[0] = (nv >> 16) | (nv << 16);              /* 0x0B4CA0 swap d0 */
    r->a[7] += 4u;                                  /* 0x0B4CA2 rts */
    return 0;
}

/* 0x0B4CA4 (no capture reaches it yet, not counted) */
static int pb_0B4CA4(const f3mem_t *m, f3regs_t *r)
{
    int32_t v = (int32_t)rd32(m, 0x0041F754u);      /* 0x0B4CA4 */
    uint32_t nv = (uint32_t)(v * 7 + 5);            /* 0x0B4CAA..0x0B4CB2 */
    wr32(m, 0x0041F754u, nv);                       /* 0x0B4CB4 */
    r->d[0] = (nv >> 16) | (nv << 16);              /* 0x0B4CBA swap d0 */
    r->a[7] += 4u;                                  /* 0x0B4CBC rts */
    return 0;
}

/* 0x0A7BDC (no capture reaches it yet, not counted) */
static int pb_0A7BDC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t set = rd16(m, 0x0040B05Cu);
    if (rd8(m, 0x0040AFD0u) == 0u) {                /* 0x0A7BDC */
        if (set == 0u) {
            r->a[1] = 0x000D0724u;                  /* 0x0A7BEE */
        } else if (set == 1u) {
            r->a[1] = 0x000D0C0Cu;                  /* 0x0A7C00 */
        } else {
            r->a[1] = 0x000D81D8u;                  /* 0x0A7C08 */
        }
    } else {
        if (set == 0u) {
            r->a[1] = 0x000D0964u;                  /* 0x0A7C1A */
        } else if (set == 1u) {
            r->a[1] = 0x000D4614u;                  /* 0x0A7C2C */
        } else {
            r->a[1] = 0x000DC070u;                  /* 0x0A7C34 */
        }
    }
    r->a[7] += 4u;                                  /* 0x0A7C0E / 0x0A7C3A rts */
    return 0;
}

/* 0x0A80AA (no capture reaches it yet, not counted) */
static int pb_0A80AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tbl;
    uint8_t d0b;

    r->a[7] -= 8u;                                  /* 0x0A80AA movem.l d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0A80AE */
        if (rd16(m, 0x0041F77Eu) == 7u && rd16(m, 0x0041F780u) == 2u) { /* 0x0A80F4..0x0A80FE */
            d0b = (uint8_t)(r->d[0] & 0xAAu & 7u);  /* 0x0A8108 */
            if (d0b >= 6u) {                        /* 0x0A810C */
                d0b = (uint8_t)(d0b - 3u);          /* 0x0A8112 */
            }
        } else {
            d0b = (uint8_t)(r->d[0] & 7u);          /* 0x0A8118 */
        }
    } else {
        if (rd16(m, 0x0041F76Cu) == 3u) {           /* 0x0A80BA */
            tbl = 0x000A7FF2u + (uint32_t)(int32_t)(int16_t)(rd16(m, 0x0041F776u) << 3); /* 0x0A80CC..0x0A80DA */
        } else {
            tbl = 0x000A8042u;                      /* 0x0A80C4 */
        }
        uint16_t idx = (uint16_t)(r->d[0] & 7u);    /* 0x0A80DC */
        while (rd8(m, tbl + idx) == 0u) {           /* 0x0A80E0..0x0A80E4 */
            push_long(m, r, 0x000A80EEu);           /* 0x0A80E8 jsr $b4c5a.l */
            if (pb_0B4C5A(m, r) < 0) return -1;
            idx = (uint16_t)(r->d[0] & 7u);         /* 0x0A80EE */
        }
        d0b = (uint8_t)idx;
    }
    d0b = (uint8_t)(d0b + 1u);                      /* 0x0A811C addi.b #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x0A8120 movem.l (a7)+, d1/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0A8124 rts */
    return 0;
}

/* 0x0B4CBE (no capture reaches it yet, not counted) */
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

/* 0x0B1494 (no capture reaches it yet, not counted) */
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

/* 0x0B18CE (no capture reaches it yet, not counted) */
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

/* 0x0B178E (no capture reaches it yet, not counted) */
static int pb_0B178E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint8_t d1b;

    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0u || t == 0xFFu) {
                wr8(m, r->a[0] + 0u, 0u);
                wr8(m, r->a[0] + 1u, 0u);
            } else if (t == 0x20u) {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u));
            } else {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
            }
        }
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];
    d0 = rd16(m, 0x0041F788u);
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 2u) == 0x20u) {
            push_long(m, r, 0x000B17FAu);
            if (Pb_0B18CE(m, r) < 0) return -1;
        }
        a1 += 0x10u;
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    for (;;) {
        int found = 0;
        a1 = r->a[4];
        d0 = rd16(m, 0x0041F788u);
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&
                (rd8(m, a1 + 1u) & 0x40u) != 0u) {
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
        a1 = r->a[4];
        d0 = rd16(m, 0x0041F788u);
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0);
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&
                (rd8(m, a1 + 1u) & 0x40u) != 0u) {
                wr8(m, a1, (uint8_t)(rd8(m, a1) & ~0x10u));
                wr8(m, a1 + 1u, (uint8_t)((rd8(m, a1 + 1u) | 0x80u) & ~0x40u));
                push_long(m, r, 0x000B1860u);
                if (Pb_0B18CE(m, r) < 0) return -1;
            }
            a1 += 0x10u;
            r->a[1] = a1;
            d0 = (uint16_t)(d0 - 1u);
            r->d[0] = set_word(r->d[0], d0);
            if (d0 == 0xFFFFu) {
                break;
            }
        }
    }

    d1b = 0u;
    a1 = r->a[4];
    d0 = rd16(m, 0x0041F788u);
    for (;;) {
        if ((rd8(m, a1 + 1u) & 0x80u) == 0u) {
            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u));
            d1b = 1u;
        }
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, (r->d[1] & 0xFFFFFF00u) | d1b);
    a1 = r->a[4];
    d0 = rd16(m, 0x0041F788u);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        }
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->sr = (r->sr & ~1u) | (d1b != 0u ? 1u : 0u);
    r->a[7] += 4u;
    return 0;
}

/* 0x0B1780 (no capture reaches it yet, not counted) */
static int pb_0B1780(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 28u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);
    wr32(m, r->a[7] + 24u, r->a[4]);

    push_long(m, r, 0x000B1788u);
    if (pb_0B178E(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[4] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B1B6A (no capture reaches it yet, not counted) */
static int pb_0B1B6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);

    for (;;) {
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & ~0x80u));
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];
    d0 = rd16(m, 0x0041F788u);
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0u || t == 0xFFu) {
                wr8(m, a1 + 0u, 0u);
                wr8(m, a1 + 1u, 0u);
            } else if (t != 0x20u) {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u));
            } else {
                int skip = 0;
                if (rd16(m, 0x0041F76Eu) == 2u &&
                    (rd8(m, 0x0041F844u) & 2u) == 0u &&
                    rd8(m, a1 + 5u) < 2u) {
                    skip = 1;
                }
                if (!skip) {
                    wr8(m, 0x0041F826u, 0u);
                    wr8(m, 0x0041F827u, 0u);
                    r->a[7] -= 16u;
                    wr32(m, r->a[7] + 0u, r->d[0]);
                    wr32(m, r->a[7] + 4u, a1);
                    wr32(m, r->a[7] + 8u, r->a[2]);
                    wr32(m, r->a[7] + 12u, r->a[3]);
                    uint16_t dir = 5u;
                    r->d[0] = set_word(r->d[0], dir);
                    for (;;) {
                        push_long(m, r, 0x000B1BE4u);
                        if (pb_0B1494(m, r) < 0) return -1;
                        uint8_t nb = (uint8_t)(r->d[1] & 0xFFu);
                        if (nb != 0u && nb != 0xFFu) {
                            if (nb == 0x20u) {
                                wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u));
                            } else {
                                wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) + 1u));
                            }
                        }
                        dir = (uint16_t)(dir - 1u);
                        r->d[0] = set_word(r->d[0], dir);
                        if (dir == 0xFFFFu) {
                            break;
                        }
                    }
                    r->d[0] = rd32(m, r->a[7] + 0u);
                    a1 = rd32(m, r->a[7] + 4u);
                    r->a[2] = rd32(m, r->a[7] + 8u);
                    r->a[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;

                    if (rd8(m, 0x0041F826u) == 0u) {
                        if (rd8(m, 0x0041F827u) == 0u) {
                            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u));
                        }
                        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u));
                    } else if (rd8(m, 0x0041F827u) == 0u) {
                        wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u));
                    }
                }
            }
        }
        a1 += 0x10u;
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    for (;;) {
        int restarted = 0;
        a1 = r->a[4];
        d0 = rd16(m, 0x0041F788u);
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0);
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&
                (rd8(m, a1) & 0x10u) == 0u) {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u));
                r->a[7] -= 16u;
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, a1);
                wr32(m, r->a[7] + 8u, r->a[2]);
                wr32(m, r->a[7] + 12u, r->a[3]);
                uint16_t dir = 5u;
                r->d[0] = set_word(r->d[0], dir);
                for (;;) {
                    push_long(m, r, 0x000B1C76u);
                    if (pb_0B1494(m, r) < 0) return -1;
                    uint8_t nb = (uint8_t)(r->d[1] & 0xFFu);
                    uint32_t a2 = r->a[2];
                    if (nb != 0u && nb != 0xFFu && nb == 0x20u &&
                        (rd8(m, a2 + 1u) & 0x80u) == 0u &&
                        (rd8(m, a2) & 0x10u) != 0u) {
                        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x10u));
                    }
                    dir = (uint16_t)(dir - 1u);
                    r->d[0] = set_word(r->d[0], dir);
                    if (dir == 0xFFFFu) {
                        break;
                    }
                }
                r->d[0] = rd32(m, r->a[7] + 0u);
                a1 = rd32(m, r->a[7] + 4u);
                r->a[2] = rd32(m, r->a[7] + 8u);
                r->a[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                restarted = 1;
                break;
            }
            a1 += 0x10u;
            r->a[1] = a1;
            d0 = (uint16_t)(d0 - 1u);
            r->d[0] = set_word(r->d[0], d0);
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        if (!restarted) {
            break;
        }
    }

    r->a[7] += 4u;
    return 0;
}

/* 0x0B1B52 (no capture reaches it yet, not counted) */
static int pb_0B1B52(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Cu) == 1u) {
        r->a[7] -= 36u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->a[0]);
        wr32(m, r->a[7] + 20u, r->a[1]);
        wr32(m, r->a[7] + 24u, r->a[2]);
        wr32(m, r->a[7] + 28u, r->a[3]);
        wr32(m, r->a[7] + 32u, r->a[4]);

        push_long(m, r, 0x000B1B64u);
        if (pb_0B1B6A(m, r) < 0) return -1;

        r->d[0] = rd32(m, r->a[7] + 0u);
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
    r->a[7] += 4u;
    return 0;
}

/* 0x0B206C (no capture reaches it yet, not counted) */
static int pb_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = 0u;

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

/* 0x0B1F9C (no capture reaches it yet, not counted) */
static int pb_0B1F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint32_t d1 = 0u;

    wr8(m, a0 + 0x5Eu, (uint8_t)((rd8(m, a0 + 0x5Eu) + 1u) & 7u));
    a1 += (uint32_t)(int32_t)(int16_t)(d0 << 4);
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;

    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u && (rd8(m, a1) & 0x10u) != 0u) {
            push_long(m, r, d1);
            push_long(m, r, 0x000B1FD0u);
            if (pb_0B206C(m, r) < 0) return -1;
            d1 = rd32(m, r->a[7]);
            r->a[7] += 4u;
            uint32_t a2 = r->a[2];
            wr8(m, a2 + 3u, (uint8_t)(d1 & 0xFFu));
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) + 2u);
            r->d[1] = d1;
            uint8_t d3b = (uint8_t)(rd8(m, a0 + 0x5Eu) + 1u);
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            wr8(m, a2 + 5u, d3b);
            if (rd8(m, a2 + 2u) != 0x20u) {
                wr16(m, a0 + 0x3Cu, (uint16_t)(rd16(m, a0 + 0x3Cu) + 1u));
            }
            uint8_t hi = (uint8_t)((d1 >> 8) & 0x0Fu);
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | hi;
            wr8(m, a2 + 1u, (uint8_t)((rd8(m, a2 + 1u) & 0xF0u) | hi));
        }
        a1 -= 0x10u;
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;
    return 0;
}

/* 0x0B0C06 (no capture reaches it yet, not counted) */
static int pb_0B0C06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                          /* 0x0B0C08 movea.l a4, a1 */
    uint16_t d1 = rd16(m, 0x0041F788u);             /* 0x0B0C0A move.w $41f788.l, d1 */
    uint16_t d0 = 0u;                               /* 0x0B0C06 clr.w d0 */

    for (;;) {
        if (rd8(m, a1 + 5u) >= 5u &&                /* 0x0B0C10 cmpi.b #$5, $5(a1) */
            (rd8(m, a1) & 0x80u) != 0u &&           /* 0x0B0C18 btst.b #$7, (a1) */
            rd8(m, a1 + 2u) != 0xFFu) {             /* 0x0B0C1E cmpi.b #$ff, $2(a1) */
            d0 = 1u;                                /* 0x0B0C32 move.w #$1, d0 */
            break;
        }
        a1 += 0x10u;                                /* 0x0B0C26 adda.l #$10, a1 */
        d1 = (uint16_t)(d1 - 1u);                   /* 0x0B0C2C dbra d1, $b0c10 */
        if (d1 == 0xFFFFu) {
            break;
        }
    }

    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                  /* 0x0B0C36 rts */
    return 0;
}

/* 0x0B0A14 (no capture reaches it yet, not counted) */
static int pb_0B0A14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];
    uint16_t lim = (uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 7u) & 0xFFu; /* wait: 0B0A20..0B0A28 */
    uint8_t d0b = (uint8_t)(rd8(m, 0x0041F829u) - 7u);
    lim = d0b;

    if (rd16(m, 0x0041F76Eu) == 2u && lim == rd16(m, 0x0041F7E0u)) { /* 0x0B0A14..0x0B0A32 */
        r->d[0] = (uint32_t)lim;
        if ((rd8(m, 0x0041F838u) & 2u) == 0u) {     /* 0x0B0A38 */
            for (int i = 0; i < 8; i++) {           /* 0x0B0A44..0x0B0AEE */
                wr8(m, a2 + 0u, 0x80u);
                wr8(m, a2 + 1u, 0u);
                wr8(m, a2 + 2u, 0x20u);
                a2 += 0x10u;
            }
            wr8(m, a2 + 0u, 0u);                    /* 0x0B0AF4..0x0B0B04 */
            wr8(m, a2 + 1u, 0u);
            wr8(m, a2 + 2u, 0xFFu);
            a2 += 0x10u;
        } else {
            wr8(m, a2 + 0u, 0u);                    /* 0x0B0B0C..0x0B0B1C */
            wr8(m, a2 + 1u, 0u);
            wr8(m, a2 + 2u, 0xFFu);
            a2 += 0x10u;
            for (int i = 0; i < 7; i++) {           /* 0x0B0B22..0x0B0BB6 */
                wr8(m, a2 + 0u, 0x80u);
                wr8(m, a2 + 1u, 0u);
                wr8(m, a2 + 2u, 0x20u);
                a2 += 0x10u;
            }
            wr8(m, a2 + 0u, 0u);                    /* 0x0B0BBC..0x0B0BCC */
            wr8(m, a2 + 1u, 0u);
            wr8(m, a2 + 2u, 0xFFu);
            a2 += 0x10u;
        }
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x0B0B0A / 0x0B0BD2 rts */
        return 0;
    }

    r->d[0] = (uint32_t)d0b;
    if ((rd8(m, 0x0041F838u) & 2u) != 0u) {         /* 0x0B0BD6 */
        push_long(m, r, 0x000B0BF6u);               /* 0x0B0BF2 bsr.w $b0bf8 */
        wr8(m, a2 + 0u, 0u);                        /* 0x0B0BF8 */
        wr8(m, a2 + 1u, 0u);
        wr8(m, a2 + 2u, 0xFFu);
        r->a[7] += 4u;                              /* 0x0B0C04 rts */
    }
    uint16_t d1 = (uint16_t)((uint16_t)rd8(m, 0x0041F828u) - 1u); /* 0x0B0BE0..0x0B0BE8 */
    d1 = (uint16_t)(d1 << 4);                       /* 0x0B0BEC */
    a2 += (uint32_t)d1;                             /* 0x0B0BEE */
    wr8(m, a2 + 0u, 0u);                            /* 0x0B0BF8 */
    wr8(m, a2 + 1u, 0u);
    wr8(m, a2 + 2u, 0xFFu);
    r->d[1] = (uint32_t)d1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B0C04 rts */
    return 0;
}

/* ROM 0x0B0C38: Shift all playfield rows down by 1 and adjust X/Y offsets. */
static int pb_0B0C38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[4];
    uint32_t a2 = 0u;
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint16_t d1 = (uint16_t)(d0 << 4);
    uint16_t w = (uint16_t)rd8(m, 0x0041F828u);

    if (r->pc == 0x000B0CE2u) {
        a1 = r->a[1];
        goto L_0B0CE2;
    }
    if (r->pc == 0x000B0D44u) {
        a1 = r->a[1];
        goto L_0B0D44;
    }

    wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 2u)); /* 0x0B0C38 */
    wr16(m, a0 + 0x1Au, 0u);                        /* 0x0B0C40 */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x80u)); /* 0x0B0C44 */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x40u)); /* 0x0B0C4C */
    wr8(m, a0 + 0x16u, 0u);                         /* 0x0B0C54 */
    wr8(m, a0 + 0x17u, 0u);                         /* 0x0B0C58 */

    a1 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x0B0C5C..0x0B0C6A */
    a2 = a1 + (uint32_t)(int32_t)(int16_t)(w << 4); /* 0x0B0C6C..0x0B0C78 */

    for (;;) {
        if (rd8(m, a1 + 5u) == 0u) {                /* 0x0B0C7A, 0x0B0C7E */
            int copy_slot = 0;
            if (rd16(m, 0x0041F76Eu) == 2u) {       /* 0x0B0C82, 0x0B0C8A */
                if ((rd8(m, 0x0041F838u) & 2u) == 0u && /* 0x0B0C8C, 0x0B0C94 */
                    rd8(m, a1 + 4u) == (uint8_t)(w - 1u)) { /* 0x0B0C96, 0x0B0C9C, 0x0B0CA0, 0x0B0CA4 */
                    /* falls through to 0B0CDC */
                } else {
                    wr8(m, a1 + 0u, 0x80u);         /* 0x0B0CA6 */
                    wr8(m, a1 + 2u, 0x20u);         /* 0x0B0CAA */
                    wr8(m, a2 + 2u, 0u);            /* 0x0B0CB0 */
                    wr8(m, a2 + 0u, 0u);            /* 0x0B0CB6 */
                    wr8(m, a2 + 1u, 0u);            /* 0x0B0CB8 */
                    goto adjust_x;                  /* 0x0B0CBC */
                }
            } else {
                copy_slot = 1;
            }
            if (copy_slot) {
                wr32(m, a2 + 0u, rd32(m, a1 + 0u)); /* 0x0B0CC0 */
                wr16(m, a2 + 6u, rd16(m, a1 + 6u)); /* 0x0B0CC2 */
                wr32(m, a2 + 8u, rd32(m, a1 + 8u)); /* 0x0B0CC8 */
                if (rd8(m, a2 + 2u) == 0xFFu) {     /* 0x0B0CCE, 0x0B0CD4 */
                    wr8(m, a2 + 2u, 0u);            /* 0x0B0CD6 */
                }
            }
            /* 0x0B0CDC */
            if (rd8(m, a1 + 5u) != 0u) {            /* 0x0B0CDC, 0x0B0CE0 */
            L_0B0CE2:
                wr8(m, a1 + 2u, 0u);                /* 0x0B0CE2, 0x0B0CE8 */
                wr8(m, a1 + 0u, 0u);                /* 0x0B0D12 */
                wr8(m, a1 + 1u, 0u);                /* 0x0B0D14, 0x0B0D18 */
                if (r->pc == 0x000B0CE2u) {
                    r->pc = 0x000B0D6Cu;
                    return 0;
                }
            } else {
                uint16_t mode = rd16(m, 0x0041F76Eu);
                if (mode == 1u) {                   /* 0x0B0CEA, 0x0B0CF2 */
                    wr8(m, a1 + 2u, 0xFFu);         /* 0x0B0CFE */
                    wr8(m, a1 + 0u, 0u);            /* 0x0B0D04, 0x0B0D12 */
                    wr8(m, a1 + 1u, 0u);            /* 0x0B0D14, 0x0B0D18 */
                } else if (mode == 0u) {            /* 0x0B0CF4, 0x0B0CFC */
                    wr8(m, a1 + 2u, 0xFFu);         /* 0x0B0CFE */
                    wr8(m, a1 + 0u, 0u);            /* 0x0B0D04, 0x0B0D12 */
                    wr8(m, a1 + 1u, 0u);            /* 0x0B0D14, 0x0B0D18 */
                } else {
                    wr8(m, a1 + 2u, 0x20u);         /* 0x0B0D06 */
                    wr8(m, a1 + 0u, 0x80u);         /* 0x0B0D0C */
                    wr8(m, a1 + 1u, 0u);            /* 0x0B0D10, 0x0B0D14, 0x0B0D18 */
                }
            }
        } else {
            wr32(m, a2 + 0u, rd32(m, a1 + 0u));     /* 0x0B0D1A */
            wr16(m, a2 + 6u, rd16(m, a1 + 6u));     /* 0x0B0D1C */
            wr32(m, a2 + 8u, rd32(m, a1 + 8u));     /* 0x0B0D22 */
            if (rd8(m, a2 + 2u) == 0xFFu) {         /* 0x0B0D28, 0x0B0D2E */
                wr8(m, a2 + 2u, 0u);                /* 0x0B0D30 */
            }
            if (rd8(m, a1 + 5u) != 0u) {            /* 0x0B0D36, 0x0B0D3A */
                wr8(m, a1 + 2u, 0u);                /* 0x0B0D3C, 0x0B0D42 */
            } else {
            L_0B0D44:
                {
                    uint16_t mode = rd16(m, 0x0041F76Eu);
                    if (mode == 1u) {               /* 0x0B0D44, 0x0B0D4C */
                        wr8(m, a1 + 2u, 0xFFu);     /* 0x0B0D58 */
                        wr8(m, a1 + 0u, 0u);        /* 0x0B0D5E, 0x0B0D60 */
                    } else if (mode == 0u) {        /* 0x0B0D4E, 0x0B0D56 */
                        wr8(m, a1 + 2u, 0xFFu);     /* 0x0B0D58 */
                        wr8(m, a1 + 0u, 0u);        /* 0x0B0D5E, 0x0B0D60 */
                    } else {
                        wr8(m, a1 + 2u, 0x20u);     /* 0x0B0D62 */
                        wr8(m, a1 + 0u, 0x80u);     /* 0x0B0D68 */
                    }
                    if (r->pc == 0x000B0D44u) {
                        r->pc = 0x000B0D6Cu;
                        return 0;
                    }
                }
            }
        }

adjust_x:
        {
            int odd_row = ((rd8(m, a2 + 5u) & 1u) != 0u);
            int flip = ((rd8(m, 0x0041F838u) & 2u) != 0u);
            uint8_t col = rd8(m, a2 + 4u);
            uint8_t maxc = (uint8_t)(w - 1u);
            int check_max_only;
            if (!flip) {                            /* 0x0B0D6C, 0x0B0D74 */
                check_max_only = !odd_row;          /* 0x0B0D76, 0x0B0D7C, 0x0B0D7E */
            } else {
                check_max_only = odd_row;           /* 0x0B0D80, 0x0B0D86 */
            }
            if (check_max_only) {
                if (col == maxc) {                  /* 0x0B0D88, 0x0B0D8E, 0x0B0D92, 0x0B0D96, 0x0B0D98 */
                    wr8(m, a2 + 2u, 0xFFu);         /* 0x0B0DB8 */
                    wr8(m, a2 + 0u, 0u);            /* 0x0B0DBE */
                }
            } else {
                if (col == 0u) {                    /* 0x0B0D9A, 0x0B0D9E */
                    if (rd8(m, a2 + 2u) != 0x20u) { /* 0x0B0DB0, 0x0B0DB6 */
                        wr8(m, a2 + 2u, 0xFFu);     /* 0x0B0DB8 */
                        wr8(m, a2 + 0u, 0u);        /* 0x0B0DBE */
                    }
                } else if (col == maxc) {           /* 0x0B0DA0, 0x0B0DA6, 0x0B0DAA, 0x0B0DAE */
                    if (rd8(m, a2 + 2u) != 0x20u) { /* 0x0B0DB0, 0x0B0DB6 */
                        wr8(m, a2 + 2u, 0xFFu);     /* 0x0B0DB8 */
                        wr8(m, a2 + 0u, 0u);        /* 0x0B0DBE */
                    }
                }
            }

            if (!flip) {                            /* 0x0B0DC0, 0x0B0DC8 */
                if (odd_row) {                      /* 0x0B0DCA, 0x0B0DD0, 0x0B0DD2 */
                    wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) - 8u)); /* 0x0B0DDC, 0x0B0DE2 */
                } else {
                    wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) + 8u)); /* 0x0B0DE4 */
                }
            } else {
                if (!odd_row) {                     /* 0x0B0DD4, 0x0B0DDA */
                    wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) - 8u)); /* 0x0B0DDC, 0x0B0DE2 */
                } else {
                    wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) + 8u)); /* 0x0B0DE4 */
                }
            }
        }

        a1 -= 0x10u;                                /* 0x0B0DEA */
        a2 -= 0x10u;                                /* 0x0B0DF0 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B0DF6 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];                                   /* 0x0B0DFA */
    d0 = (uint16_t)(w - 1u);                        /* 0x0B0DFC..0x0B0E04 */
    for (;;) {
        if ((rd8(m, 0x0041F838u) & 2u) != 0u) {     /* 0x0B0E08, 0x0B0E10 */
            wr16(m, a1 + 12u, (uint16_t)(rd16(m, a1 + 12u) - 8u)); /* 0x0B0E12, 0x0B0E18 */
        } else {
            wr16(m, a1 + 12u, (uint16_t)(rd16(m, a1 + 12u) + 8u)); /* 0x0B0E1A */
        }
        a1 += 0x10u;                                /* 0x0B0E20 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B0E26 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)(uint8_t)(w - 1u);
    r->a[7] += 4u;                                  /* 0x0B0E2A rts */
    return 0;
}

/* 0x0B0FCE (no capture reaches it yet, not counted) */
static int pb_0B0FCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1, a2;
    uint16_t w = (uint16_t)rd8(m, 0x0041F828u);
    uint16_t lim = (uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 6u);

    r->a[7] -= 8u;                                  /* 0x0B0FCE movem.l a1-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[1]);
    wr32(m, r->a[7] + 4u, r->a[2]);

    if (lim < rd16(m, 0x0041F7E0u)) {               /* 0x0B0FD2..0x0B0FE4 cmp/bcc $b1050 */
        a2 = a4 + (uint32_t)(w << 4);               /* 0x0B0FE8..0x0B0FF8 */
        uint16_t cnt = (uint16_t)(w - 1u);          /* 0x0B0FFE */
        for (;;) {
            wr8(m, a2 + 2u, 0u);                    /* 0x0B1002 */
            wr8(m, a2 + 0u, 0u);                    /* 0x0B1008 */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B100A */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B100E */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B1012 */
            a2 += 0x10u;                            /* 0x0B1016 */
            cnt = (uint16_t)(cnt - 1u);             /* 0x0B101C */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
        a2 = a4;                                    /* 0x0B1020 */
        cnt = (uint16_t)(w - 1u);                   /* 0x0B102A */
        for (;;) {
            wr8(m, a2 + 2u, 0u);                    /* 0x0B102E */
            wr8(m, a2 + 0u, 0u);                    /* 0x0B1034 */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B1036 */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B103A */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B103E */
            a2 += 0x10u;                            /* 0x0B1042 */
            cnt = (uint16_t)(cnt - 1u);             /* 0x0B1048 */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    } else {
        push_long(m, r, 0x000B1056u);               /* 0x0B1050 jsr $a7bdc.l */
        if (pb_0A7BDC(m, r) < 0) return -1;
        a1 = r->a[1];
        a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)rd16(m, 0x0041F77Eu) * 4)); /* 0x0B1056..0x0B105C */
        a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)rd16(m, 0x0041F780u) * 4)); /* 0x0B1060..0x0B1066 */
        a1 += 2u;                                   /* 0x0B106A */
        a1 += (uint32_t)(int32_t)(int16_t)rd16(m, 0x0041F7DEu); /* 0x0B1070..0x0B1076 */
        a2 = a4 + (uint32_t)(w << 4);               /* 0x0B1078..0x0B1088 */
        uint16_t cnt = (uint16_t)(w - 1u);          /* 0x0B108E */
        for (;;) {
            uint8_t b = rd8(m, a1++);               /* 0x0B1092 */
            if (b == 0x10u) {                       /* 0x0B1094 */
                push_long(m, r, 0x000B10A0u);       /* 0x0B109A jsr $f1e.l */
                if (pb_000F1E(m, r) < 0) return -1;
                b = (uint8_t)((r->d[0] & 7u) + 1u); /* 0x0B10A0..0x0B10A4 */
                if (rd16(m, 0x0041F76Cu) != 1u && b == 8u) { /* 0x0B10A8..0x0B10B6 */
                    b = 3u;                         /* 0x0B10B8 */
                }
            }
            wr8(m, a2 + 2u, b);                     /* 0x0B10BC */
            if (b == 0u || b == 0xFFu) {            /* 0x0B10C0..0x0B10CE */
                wr8(m, a2 + 0u, 0u);                /* 0x0B10D0 */
            } else {
                wr8(m, a2 + 0u, 0x80u);             /* 0x0B10D4 */
            }
            wr8(m, a2 + 1u, 0u);                    /* 0x0B10D8 */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B10DC */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B10E0 */
            a2 += 0x10u;                            /* 0x0B10E4 */
            cnt = (uint16_t)(cnt - 1u);             /* 0x0B10EA */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
        wr16(m, 0x0041F7DEu, (uint16_t)(rd16(m, 0x0041F7DEu) - w)); /* 0x0B10EE..0x0B10FE */
    }

    uint16_t step = (uint16_t)(rd16(m, 0x0041F7E0u) + 1u); /* 0x0B1104 */
    wr16(m, 0x0041F7E0u, step);
    if (lim <= step) {                              /* 0x0B110C..0x0B1122 */
        a2 = a4;                                    /* 0x0B1126 */
        uint16_t cnt = (uint16_t)(w - 1u);          /* 0x0B1130 */
        for (;;) {
            wr8(m, a2 + 2u, 0u);                    /* 0x0B1134 */
            wr8(m, a2 + 0u, 0u);                    /* 0x0B113A */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B113C */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B1140 */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B1144 */
            a2 += 0x10u;                            /* 0x0B1148 */
            cnt = (uint16_t)(cnt - 1u);             /* 0x0B114E */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    }

    r->d[0] = (uint32_t)lim;
    r->d[1] = 0xFFFFu;
    r->a[1] = rd32(m, r->a[7] + 0u);                /* 0x0B1152 movem.l (a7)+, a1-a2 */
    r->a[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0B1156 rts */
    return 0;
}

/* 0x0B11AE (no capture reaches it yet, not counted) */
static int pb_0B11AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];
    uint16_t d0 = (uint16_t)rd8(m, 0x0041F828u);
    uint16_t d1 = (uint16_t)(d0 << 4);
    uint16_t mode = rd16(m, 0x0041F76Cu);

    a2 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x0B11B0..0x0B11BC */
    if (mode != 1u && (rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0B11BE..0x0B11D0 */
        a2 += (uint32_t)(int32_t)(int16_t)d1;       /* 0x0B11D2 */
        a2 -= 0x10u;                                /* 0x0B11D4 */
    }
    d0 = (uint16_t)(d0 - 1u);                       /* 0x0B11DA */

    for (;;) {
        push_long(m, r, (r->d[0] & 0xFFFF0000u) | d0); /* 0x0B11DE movem.l d0, -(a7) */
        uint8_t col = rd8(m, a2 + 4u);
        uint8_t maxc = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
        if (((rd8(m, 0x0041F838u) & 2u) == 0u && col == 0u) || col == maxc) { /* 0x0B11E2..0x0B1200 */
            wr8(m, a2 + 0u, 0u);                    /* 0x0B1202 */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B1204 */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B1208 */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B120C */
            wr8(m, a2 + 2u, 0xFFu);                 /* 0x0B1210 */
        } else if ((rd8(m, 0x0041F847u) & 0x08u) != 0u) { /* 0x0B121A */
            wr8(m, a2 + 2u, 0x24u);                 /* 0x0B1226 */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B1294 */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B1298 */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B129C */
        } else {
            if (mode == 1u) {                       /* 0x0B122E */
                push_long(m, r, 0x000B1258u);       /* 0x0B1252 jsr $f1e.l */
                if (pb_000F1E(m, r) < 0) return -1;
            } else if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) { /* 0x0B1238 */
                push_long(m, r, 0x000B1248u);       /* 0x0B1242 jsr $b4c8a.l */
                if (pb_0B4C8A(m, r) < 0) return -1;
            } else {
                push_long(m, r, 0x000B1250u);       /* 0x0B124A jsr $b4ca4.l */
                if (pb_0B4CA4(m, r) < 0) return -1;
            }
            push_long(m, r, 0x000B125Eu);           /* 0x0B1258 jsr $a80aa.l */
            if (pb_0A80AA(m, r) < 0) return -1;
            wr8(m, a2 + 2u, (uint8_t)(r->d[0] & 0xFFu)); /* 0x0B128C */
            wr8(m, a2 + 0u, 0x80u);                 /* 0x0B1290 */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B1294 */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B1298 */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B129C */
        }
        d0 = (uint16_t)(rd32(m, r->a[7]) & 0xFFFFu); /* 0x0B12A0 movem.l (a7)+, d0 */
        r->a[7] += 4u;

        if (mode != 1u && (rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0B12A4..0x0B12B6 */
            a2 -= 0x10u;                            /* 0x0B12B8 */
        } else {
            a2 += 0x10u;                            /* 0x0B12C0 */
        }
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B12C6 dbra d0, $b11de */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[2] = a2;
    r->d[0] = (uint32_t)d0;
    r->a[7] += 4u;                                  /* 0x0B12CA rts */
    return 0;
}

/* ROM 0x0B4D40: Count distinct active bubble colors (1..8) into D0.b and $41CDB0[0..7]. */
static int pb_0B4D40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x0041CDB0u;
    uint32_t a2 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint8_t cnt;

    r->a[7] -= 12u;                                 /* 0x0B4D40 movem.l d1/a1-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    wr32(m, a1 + 0u, 0u);                           /* 0x0B4D4A clr.l (a1) */
    wr32(m, a1 + 4u, 0u);                           /* 0x0B4D4C clr.l $4(a1) */

    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {           /* 0x0B4D58 */
            uint8_t t = rd8(m, a2 + 2u);            /* 0x0B4D5E */
            if (t != 0u && t < 9u) {                /* 0x0B4D62..0x0B4D6A */
                int16_t idx = (int16_t)(int8_t)((t - 1u) & 0xFFu); /* 0x0B4D6C..0x0B4D6E */
                wr8(m, a1 + (uint32_t)idx, (uint8_t)(rd8(m, a1 + (uint32_t)idx) + 1u)); /* 0x0B4D70 */
            }
        }
        a2 += 0x10u;                                /* 0x0B4D76 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B4D7C */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    cnt = 0u;                                       /* 0x0B4D80 clr.b d0 */
    for (int i = 0; i < 8; i++) {                   /* 0x0B4D82..0x0B4D92 */
        if (rd8(m, a1 + (uint32_t)i) != 0u) {
            cnt = (uint8_t)(cnt + 1u);
        }
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cnt;

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x0B4D96 movem.l (a7)+, d1/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B4D9A rts */
    return 0;
}

int Pb_0B0906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int mid_dead = 0;

    /* Dead code at 0B09C0..0B09EA behind 0B09BE bra.b $b0a06 (game never jumps here);
     * dead code at 0B0CE2..0B0CE8 and 0B0D44..0B0D68 inside 0B0C38 behind impossible $5(a1) tests;
     * reachable only via MODE=seg injection. */
    switch (r->pc) {
    case 0x000B09C0u:
        mid_dead = 1;
        goto L_0B09C0;
    case 0x000B0CE2u:
    case 0x000B0D44u:
        return pb_0B0C38(m, r);
    default:
        break;
    }

    r->a[7] -= 20u;                                 /* 0x0B0906 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (rd16(m, 0x0041F76Eu) == 2u && (rd8(m, 0x0041F844u) & 2u) != 0u) { /* 0x0B090A..0x0B091C */
        goto exit_pop;
    }
    if ((rd8(m, 0x0041F83Bu) & 0x20u) == 0u) {      /* 0x0B0920..0x0B0928 */
        goto exit_pop;
    }

    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x04u)); /* 0x0B092C */
    push_word(m, r, 0x0011u);                       /* 0x0B0934 move.w #$11, -(a7) */
    push_long(m, r, 0x000B093Eu);                   /* 0x0B0938 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x0B093E lea.l $2(a7), a7 */

    push_long(m, r, 0x000B0946u);                   /* 0x0B0942 bsr.w $b4d40 */
    if (Pb_0B4D40(m, r) < 0) return -1;

    if ((rd8(m, 0x0041F841u) & 0x20u) != 0u) {      /* 0x0B0946..0x0B094E */
        uint8_t cnt = (uint8_t)(rd8(m, 0x0041F85Du) + 1u); /* 0x0B0950 */
        wr8(m, 0x0041F85Du, cnt);
        if (cnt < 6u) {                             /* 0x0B0958..0x0B0960 */
            goto skip_clear_flags;
        }
    }

clear_flags_loop:
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x20u)); /* 0x0B0962 */
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) & ~0x20u)); /* 0x0B096A */

skip_clear_flags:
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x80u)); /* 0x0B0972 */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x40u)); /* 0x0B097A */
    wr8(m, a0 + 0x16u, 0u);                         /* 0x0B0982 */
    wr8(m, a0 + 0x17u, 0u);                         /* 0x0B0986 */
    push_long(m, r, 0x000B098Eu);                   /* 0x0B098A bsr.w $b0c38 */
    if (pb_0B0C38(m, r) < 0) return -1;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0B098E..0x0B0996 */
        push_long(m, r, 0x000B099Cu);               /* 0x0B0998 bsr.w $b0fce */
        if (Pb_0B0FCE(m, r) < 0) return -1;
        push_long(m, r, 0x000B09A0u);               /* 0x0B099C bsr.w $b1780 */
        if (pb_0B1780(m, r) < 0) return -1;
        push_long(m, r, 0x000B09A4u);               /* 0x0B09A0 bsr.w $b1b52 */
        if (pb_0B1B52(m, r) < 0) return -1;
        push_long(m, r, 0x000B09A8u);               /* 0x0B09A4 bsr.w $b1f9c */
        if (pb_0B1F9C(m, r) < 0) return -1;
        push_long(m, r, 0x000B09ACu);               /* 0x0B09A8 bsr.w $b0a14 */
        if (Pb_0B0A14(m, r) < 0) return -1;
        if ((rd8(m, 0x0041F841u) & 0x20u) != 0u) {  /* 0x0B09AC..0x0B09B4 */
            push_long(m, r, 0x000B09BAu);           /* 0x0B09B6 bsr.w $b0c06 */
            if (Pb_0B0C06(m, r) < 0) return -1;
            if ((r->d[0] & 0xFFFFu) != 0u) {        /* 0x0B09BA..0x0B09BC */
                goto clear_flags_loop;
            }
            goto done_branches;                     /* 0x0B09BE bra.b $b0a06 */
        }
        goto done_branches;
    } else {
        uint16_t mode = rd16(m, 0x0041F76Cu);
        if (mode == 3u || mode == 2u) {             /* 0x0B09EE..0x0B0A00 */
            push_long(m, r, 0x000B0A06u);           /* 0x0B0A02 bsr.w $b11ae */
            if (pb_0B11AE(m, r) < 0) return -1;
        }
        goto done_branches;
    }

L_0B09C0:
    {
        uint32_t a1 = r->a[4];                      /* 0x0B09C0 movea.l a4, a1 */
        uint16_t d0 = rd16(m, 0x0041F788u);         /* 0x0B09C2 move.w $41f788.l, d0 */
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u) {       /* 0x0B09C8..0x0B09CC btst.b #$7, (a1) ; beq.b $b09e0 */
                if (rd8(m, a1 + 5u) == 0u) {        /* 0x0B09CE..0x0B09D2 tst.b $5(a1) ; bne.b $b09e0 */
                    wr8(m, a1 + 0u, 0u);            /* 0x0B09D4 clr.b (a1) */
                    wr8(m, a1 + 1u, 0u);            /* 0x0B09D6 clr.b $1(a1) */
                    wr8(m, a1 + 2u, 0u);            /* 0x0B09DA move.b #$0, $2(a1) */
                }
            }
            a1 += 0x10u;                            /* 0x0B09E0 adda.l #$10, a1 */
            d0 = (uint16_t)(d0 - 1u);               /* 0B09E6 dbra d0, $b09c8 (separate extra_code entry, not counted) */
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0);
        /* 0B09EA bra.w $b0a06 (separate extra_code entry, not counted) */
    }

done_branches:
    push_long(m, r, 0x000B0A0Au);                   /* 0x0B0A06 bsr.w $b4d40 */
    if (Pb_0B4D40(m, r) < 0) return -1;
    wr8(m, a0 + 0x3Eu, (uint8_t)(r->d[0] & 0xFFu)); /* 0x0B0A0A move.b d0, $3e(a0) */

    if (mid_dead) {
        r->pc = 0x000B0A0Eu;
        return 0;
    }

exit_pop:
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0B0A0E movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0B0A12 rts */
    return 0;
}
