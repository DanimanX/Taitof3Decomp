/* partial 0x0A6BA0: start/initialize round state, bubble grid, player objects, and transition to gameplay loop Pb_0A0C98. */
#include "pb_auto.h"

/* ROM 0x0A77DC: initialize bubble grid (0x413610 or 0x4148D0) and level metadata from level layout tables. */
static int pb_0A77DC_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1, a2;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint16_t mode;
    uint8_t flags;
    uint32_t save_sp;
    int rc;

    wr8(m, 0x0041F87Eu, 0xFFu);                     /* 0x0A77DC */
    a0 = 0x00413610u;                               /* 0x0A77E4 */
    mode = rd16(m, 0x0041F76Cu);                    /* 0x0A77EA */
    if (mode == 1u) {
        if (rd8(m, 0x0040AFE4u) != 0u) {            /* 0x0A77F4 */
            /* 0x0A780E (no capture reaches it yet, not counted) */
            a1 = 0x000CF1C8u;
            d0 = set_word(d0, rd16(m, 0x0041F776u));
        } else {
            if (rd8(m, 0x0041F85Eu) != 1u) {        /* 0x0A77FC */
                /* 0x0A7806 (no capture reaches it yet, not counted) */
                a0 = 0x004148D0u;
            }
            r->d[0] = d0;
            r->a[0] = a0;
            push_long(m, r, 0x000A7820u);           /* 0x0A781C bsr.w $a7bdc */
            rc = Pb_0A7BDC(m, r);
            if (rc < 0) {
                return rc;
            }
            a1 = r->a[1];
            d0 = set_word(r->d[0], rd16(m, 0x0041F77Eu));
            a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 4u);
            d0 = set_word(d0, rd16(m, 0x0041F780u));
        }
    } else if (mode == 3u) {                        /* 0x0A7832 */
        /* 0x0A783C (no capture reaches it yet, not counted) */
        r->d[0] = d0;
        r->a[0] = a0;
        push_long(m, r, 0x000A7840u);               /* 0x0A783C bsr.w $a7c9c */
        rc = Pb_0A7C9C(m, r);
        if (rc < 0) {
            return rc;
        }
        a1 = r->a[1];
        d0 = set_word(r->d[0], rd16(m, 0x0041F776u));
    } else {                                        /* 0x0A7848 (no capture reaches it yet, not counted) */
        r->d[0] = d0;
        r->a[0] = a0;
        push_long(m, r, 0x000A784Cu);               /* 0x0A7848 bsr.w $a7c3c */
        rc = Pb_0A7C3C(m, r);
        if (rc < 0) {
            return rc;
        }
        a1 = r->a[1];
        d0 = set_word(r->d[0], rd16(m, 0x0041F810u) & 0x000Fu);
    }

    a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0A7856 */
    flags = rd8(m, a1++);                           /* 0x0A785A */
    d0 = (d0 & 0xFFFFFF00u) | flags;
    wr8(m, 0x0041F877u, flags);                     /* 0x0A785C */

    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0A7862 (no capture reaches it yet, not counted) */
        wr16(m, 0x0041F76Eu, 0x0000u);
        wr16(m, 0x0041F784u, 0x0010u);
        wr16(m, 0x0041F786u, 0x000Au);
        wr8(m, 0x0041F828u, 0x09u);
    } else {
        uint8_t low2 = flags & 0x03u;               /* 0x0A786C */
        d0 = (d0 & 0xFFFFFF00u) | low2;
        if (low2 == 0u) {
            wr16(m, 0x0041F76Eu, 0x0000u);          /* 0x0A78F4 */
            wr16(m, 0x0041F784u, 0x0058u);
            wr16(m, 0x0041F786u, 0x000Au);
            wr8(m, 0x0041F828u, 0x09u);
        } else if (low2 == 1u) {                    /* 0x0A7916 (no capture reaches it yet, not counted) */
            wr16(m, 0x0041F76Eu, 0x0001u);
            wr16(m, 0x0041F784u, 0x0010u);
            wr16(m, 0x0041F786u, 0x000Au);
            wr8(m, 0x0041F828u, 0x12u);
        } else if (low2 == 2u) {                    /* 0x0A78A8 (no capture reaches it yet, not counted) */
            wr16(m, 0x0041F804u, (uint16_t)(rd16(m, 0x0041F804u) + 1u));
            wr16(m, 0x0041F76Eu, 0x0002u);
            wr16(m, 0x0041F784u, 0x0058u);
            wr16(m, 0x0041F786u, 0x000Au);
            wr8(m, 0x0041F828u, 0x09u);
        } else {                                    /* 0x0A7884 (no capture reaches it yet, not counted) */
            wr16(m, 0x0041F76Eu, 0x0003u);
            wr16(m, 0x0041F784u, 0x0058u);
            wr16(m, 0x0041F786u, 0x000Au);
            wr8(m, 0x0041F828u, 0x09u);
        }
    }

    a2 = 0x0041F550u;                               /* 0x0A7936 */
    wr32(m, a2 + 0u, 0u);
    wr32(m, a2 + 4u, 0u);
    wr32(m, a2 + 8u, 0u);
    wr32(m, a2 + 12u, 0u);

    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(rd8(m, 0x0041F877u) & 0xFCu); /* 0x0A794A */
    if ((d0 & 0xFFu) != 0u) {                       /* 0x0A7956 (no capture reaches it yet, not counted) */
        uint8_t b = rd8(m, a1++);
        wr8(m, 0x0041F878u, b);
        if (b != 0u) {
            d1 &= 0xFFFFFF00u;
            for (;;) {
                uint8_t ch = rd8(m, a1++);
                d0 = (d0 & 0xFFFFFF00u) | ch;
                if (ch == 0u) {
                    break;
                }
                wr8(m, a2++, ch);
                d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 + 1u);
                if ((uint8_t)d1 >= 0x10u) {
                    do {
                        ch = rd8(m, a1++);
                        d0 = (d0 & 0xFFFFFF00u) | ch;
                    } while (ch != 0u);
                    break;
                }
            }
        }
    }

    d0 = rd8(m, 0x0041F828u);                       /* 0x0A7974 */
    d1 = rd8(m, a1++);                              /* 0x0A797C */
    wr8(m, 0x0041F829u, (uint8_t)d1);               /* 0x0A7980 */
    d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1; /* 0x0A7986 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x0A7988 */
    wr16(m, 0x0041F78Au, (uint16_t)d0);             /* 0x0A798C */

    d2 = 0u;                                        /* 0x0A7992 */
    d3 = 0u;                                        /* 0x0A7994 */
    save_sp = r->a[7] - 12u;                        /* 0x0A7996 movem.l d2-d3/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, d2);
    wr32(m, save_sp + 4u, d3);
    wr32(m, save_sp + 8u, a0);

    d0 = rd8(m, 0x0041F828u);                       /* 0x0A799A */
    d1 = set_word(d1, 0x000Fu);                     /* 0x0A79A2 */
    d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1; /* 0x0A79A6 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x0A79A8 */
    wr16(m, 0x0041F788u, (uint16_t)d0);             /* 0x0A79AC */

    do {                                            /* 0x0A79B2..0x0A7A6C */
        uint8_t cols = rd8(m, 0x0041F828u);
        uint16_t w1;
        wr32(m, a0 + 0u, 0u);
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);

        if ((uint8_t)d3 == 0u) {
            uint16_t submode = rd16(m, 0x0041F76Eu);
            if ((submode != 2u && mode == 1u) ||
                ((rd8(m, 0x0041F838u) & 0x02u) == 0u && (uint8_t)d2 == (uint8_t)(cols - 1u))) {
                wr8(m, a0 + 2u, 0xFFu);
            } else {
                wr8(m, a0 + 0u, 0x80u);
                wr8(m, a0 + 2u, 0x20u);
            }
        } else {
            if (((uint8_t)d3 & 0x01u) != 0u &&
                ((uint8_t)d2 == 0u || (uint8_t)d2 == (uint8_t)(cols - 1u))) {
                wr8(m, a0 + 2u, 0xFFu);
            }
        }

        wr8(m, a0 + 4u, (uint8_t)d2);
        wr8(m, a0 + 5u, (uint8_t)d3);
        w1 = (uint16_t)((uint16_t)d2 << 4);
        if ((rd8(m, a0 + 5u) & 0x01u) == 0u) {
            w1 = (uint16_t)(w1 + 8u);
        }
        wr16(m, a0 + 12u, w1);

        w1 = (uint16_t)d3;
        d4 = set_word(d4, (uint16_t)(w1 << 1));
        w1 = (uint16_t)((uint16_t)(w1 << 4) - (uint16_t)d4);
        d1 = set_word(d1, w1);
        wr16(m, a0 + 14u, w1);

        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d2 + 1u);
        if ((uint8_t)d2 >= cols) {
            d2 &= 0xFFFFFF00u;
            if ((rd8(m, a0 + 5u) & 0x01u) == 0u) {
                wr8(m, a0 + 2u, 0xFFu);
            }
            d3 = (d3 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d3 + 1u);
            if ((uint8_t)d3 >= 0x0Fu) {
                break;
            }
        }
        a0 += 0x10u;
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
    } while ((uint16_t)d0 != 0xFFFFu);

    d2 = rd32(m, save_sp + 0u);                     /* 0x0A7A70 movem.l (a7)+, d2-d3/a0 */
    d3 = rd32(m, save_sp + 4u);
    a0 = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;

    if (rd16(m, 0x0041F76Eu) != 2u) {               /* 0x0A7A74 */
        d0 = set_word(d0, rd16(m, 0x0041F78Au));
        for (;;) {
            uint8_t cell = rd8(m, a1++);
            d1 = (d1 & 0xFFFFFF00u) | cell;
            if (cell != 0u) {
                if (cell != 0xFFu) {
                    if (cell == 0x10u) {
                        do {
                            r->d[0] = d0;
                            r->d[1] = d1;
                            r->d[2] = d2;
                            r->d[3] = d3;
                            r->d[4] = d4;
                            r->a[0] = a0;
                            r->a[1] = a1;
                            r->a[2] = a2;
                            push_long(m, r, 0x000A7AA0u); /* 0x0A7A9C bsr.w $a7cfc */
                            rc = Pb_0A7CFC(m, r);
                            if (rc < 0) {
                                return rc;
                            }
                            d1 = r->d[1];
                        } while ((uint8_t)d1 == rd8(m, 0x0041F87Eu));
                        wr8(m, 0x0041F87Eu, (uint8_t)d1);
                    }
                    wr8(m, a0, 0x80u);
                }
                if (rd8(m, a0 + 2u) != 0xFFu || (uint8_t)d1 == 0x20u) {
                    wr8(m, a0 + 2u, (uint8_t)d1);
                }
            }
            d2 = set_word(d2, (uint16_t)(d2 + 1u));
            if ((uint8_t)d2 >= rd8(m, 0x0041F828u)) {
                d2 &= 0xFFFF0000u;
                d3 = set_word(d3, (uint16_t)(d3 + 1u));
                if ((uint8_t)d3 >= rd8(m, 0x0041F829u)) {
                    break;
                }
            }
            a0 += 0x10u;
            d0 = set_word(d0, (uint16_t)(d0 - 1u));
            if ((uint16_t)d0 == 0xFFFFu) {
                break;
            }
        }
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x0A7AE4 rts */
        return 0;
    }

    /* 0x0A7AE6 (no capture reaches it yet, not counted) */
    d0 = (uint32_t)(uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 8u);
    if ((uint16_t)d0 < rd16(m, 0x0041F7E0u)) {
        wr16(m, 0x0041F7E0u, (uint16_t)d0);
    }
    d0 = set_word(d0, rd16(m, 0x0041F7E0u) & 0x0001u);
    if ((uint16_t)d0 != 0u) {
        wr16(m, 0x0041F772u, 0x0000u);
    }
    wr16(m, 0x0041F7E0u, (uint16_t)(rd16(m, 0x0041F7E0u) & 0xFFFEu));

    d0 = set_word(d0, (uint16_t)(rd16(m, 0x0041F78Au) + 1u));
    d1 = rd8(m, 0x0041F828u);
    d2 = set_word(d2, rd16(m, 0x0041F7E0u));
    do {
        d0 = set_word(d0, (uint16_t)(d0 - (uint16_t)d1));
        d2 = set_word(d2, (uint16_t)(d2 - 1u));
    } while ((uint16_t)d2 != 0xFFFFu);

    d2 = set_word(d2, 0x0006u);
    d1 = set_word(d1, (uint16_t)(d1 << 4));
    push_long(m, r, d2);
    d2 = (uint32_t)(uint16_t)d2 * (uint32_t)(uint16_t)d1;
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2;
    d2 = rd32(m, r->a[7]);
    r->a[7] += 4u;

    d1 = (uint32_t)(uint16_t)((uint16_t)rd8(m, 0x0041F828u) - 1u);
    d2 = set_word(d2, (uint16_t)(d2 - 1u));
    do {
        uint32_t save_a0_sp = r->a[7] - 4u;
        r->a[7] = save_a0_sp;
        wr32(m, save_a0_sp, a0);
        a2 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        d3 = set_word(d3, (uint16_t)d1);
        do {
            uint32_t loop_sp = r->a[7] - 20u;
            uint8_t cell;
            r->a[7] = loop_sp;
            wr32(m, loop_sp + 0u, d0);
            wr32(m, loop_sp + 4u, d1);
            wr32(m, loop_sp + 8u, d2);
            wr32(m, loop_sp + 12u, d3);
            wr32(m, loop_sp + 16u, a1);
            cell = rd8(m, a2++);
            d1 = (d1 & 0xFFFFFF00u) | cell;
            if (cell != 0u) {
                if (cell != 0xFFu) {
                    if (cell == 0x10u) {
                        do {
                            r->d[0] = d0;
                            r->d[1] = d1;
                            r->d[2] = d2;
                            r->d[3] = d3;
                            r->d[4] = d4;
                            r->a[0] = a0;
                            r->a[1] = a1;
                            r->a[2] = a2;
                            push_long(m, r, 0x000A7B7Eu);
                            rc = Pb_0A7CFC(m, r);
                            if (rc < 0) {
                                return rc;
                            }
                            d1 = r->d[1];
                        } while ((uint8_t)d1 == rd8(m, 0x0041F87Eu));
                        wr8(m, 0x0041F87Eu, (uint8_t)d1);
                    }
                    wr8(m, a0, 0x80u);
                }
                if (rd8(m, a0 + 2u) != 0xFFu || (uint8_t)d1 == 0x20u) {
                    wr8(m, a0 + 2u, (uint8_t)d1);
                }
            }
            d0 = rd32(m, loop_sp + 0u);
            d1 = rd32(m, loop_sp + 4u);
            d2 = rd32(m, loop_sp + 8u);
            d3 = rd32(m, loop_sp + 12u);
            a1 = rd32(m, loop_sp + 16u);
            r->a[7] = loop_sp + 20u;
            a0 += 0x10u;
            d3 = set_word(d3, (uint16_t)(d3 - 1u));
        } while ((uint16_t)d3 != 0xFFFFu);

        a0 = rd32(m, save_a0_sp);
        r->a[7] = save_a0_sp + 4u;
        d3 = rd8(m, 0x0041F828u);
        d0 = set_word(d0, (uint16_t)(d0 - (uint16_t)d3));
        d3 = set_word(d3, (uint16_t)(d3 << 4));
        a0 -= (uint32_t)(int32_t)(int16_t)(uint16_t)d3;
        d2 = set_word(d2, (uint16_t)(d2 - 1u));
    } while ((uint16_t)d2 != 0xFFFFu);

    wr16(m, 0x0041F7DEu, (uint16_t)d0);
    d0 = set_word(d0, rd16(m, 0x0041F7E0u));
    wr16(m, 0x0041F7E0u, (uint16_t)(d0 + 1u));

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0A7BDA rts */
    return 0;
}

/* ROM 0x0A81DC: dispatch to Pb_0A81E8 (player 1) or Pb_0A829E (player 2). */
static int pb_0A81DC_sub(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);                         /* 0x0A81E4 (no capture reaches it yet, not counted) */
}

/* ROM 0x0A842A: dispatch to Pb_0A8436 (player 1) or Pb_0A8474 (player 2). */
static int pb_0A842A_sub(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);                         /* 0x0A8432 (no capture reaches it yet, not counted) */
}

/* 0x0B0C38 (no capture reaches it yet, not counted) */
static int pb_0B0C38_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1, a2;
    uint32_t d0, d1;

    wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x02u)); /* 0x0B0C38 */
    wr16(m, a0 + 0x1Au, 0u);                        /* 0x0B0C40 */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & 0x3Fu)); /* 0x0B0C44..0x0B0C4C */
    wr8(m, a0 + 0x16u, 0u);                         /* 0x0B0C54 */
    wr8(m, a0 + 0x17u, 0u);                         /* 0x0B0C58 */

    a1 = a4;                                        /* 0x0B0C5C */
    d0 = set_word(r->d[0], rd16(m, 0x0041F788u));   /* 0x0B0C5E */
    d1 = (uint16_t)d0;                              /* 0x0B0C64..0x0B0C66 */
    d1 = set_word(d1, (uint16_t)(d1 << 4));         /* 0x0B0C68 */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0B0C6A */
    a2 = a1;                                        /* 0x0B0C6C */
    d1 = rd8(m, 0x0041F828u);                       /* 0x0B0C6E..0x0B0C70 */
    d1 = set_word(d1, (uint16_t)(d1 << 4));         /* 0x0B0C76 */
    a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0B0C78 */

    do {                                            /* 0x0B0C7A..0x0B0DF6 */
        uint8_t cols_m1 = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
        uint16_t mode = rd16(m, 0x0041F76Eu);
        uint8_t row = rd8(m, a1 + 5u);

        d1 = (d1 & 0xFFFFFF00u) | cols_m1;
        if (row == 0u) {
            if (mode == 2u && ((rd8(m, 0x0041F838u) & 0x02u) != 0u || rd8(m, a1 + 4u) != cols_m1)) {
                wr8(m, a1 + 0u, 0x80u);
                wr8(m, a1 + 2u, 0x20u);
                wr8(m, a2 + 2u, 0x00u);
                wr8(m, a2 + 0u, 0x00u);
                wr8(m, a2 + 1u, 0x00u);
                goto shift_x;
            }
            wr32(m, a2 + 0u, rd32(m, a1 + 0u));
            wr16(m, a2 + 6u, rd16(m, a1 + 6u));
            wr32(m, a2 + 8u, rd32(m, a1 + 8u));
            if (rd8(m, a2 + 2u) == 0xFFu) {
                wr8(m, a2 + 2u, 0x00u);
            }
            if (rd8(m, a1 + 5u) != 0u) {
                wr8(m, a1 + 2u, 0x00u);
                wr8(m, a1 + 0u, 0x00u);
                wr8(m, a1 + 1u, 0x00u);
            } else if (mode == 1u || mode == 0u) {
                wr8(m, a1 + 2u, 0xFFu);
                wr8(m, a1 + 0u, 0x00u);
                wr8(m, a1 + 1u, 0x00u);
            } else {
                wr8(m, a1 + 2u, 0x20u);
                wr8(m, a1 + 0u, 0x80u);
                wr8(m, a1 + 1u, 0x00u);
            }
        } else {
            wr32(m, a2 + 0u, rd32(m, a1 + 0u));
            wr16(m, a2 + 6u, rd16(m, a1 + 6u));
            wr32(m, a2 + 8u, rd32(m, a1 + 8u));
            if (rd8(m, a2 + 2u) == 0xFFu) {
                wr8(m, a2 + 2u, 0x00u);
            }
            if (rd8(m, a1 + 5u) != 0u) {
                wr8(m, a1 + 2u, 0x00u);
            } else if (mode == 1u || mode == 0u) {
                wr8(m, a1 + 2u, 0xFFu);
                wr8(m, a1 + 0u, 0x00u);
            } else {
                wr8(m, a1 + 2u, 0x20u);
                wr8(m, a1 + 0u, 0x80u);
            }
        }

    shift_x:
        {
            uint8_t parity = rd8(m, a2 + 5u) & 0x01u;
            uint8_t flag = rd8(m, 0x0041F838u) & 0x02u;
            int need_check = (flag == 0u) ? (parity == 0u) : (parity != 0u);
            if (need_check) {
                if (rd8(m, a2 + 4u) == cols_m1) {
                    wr8(m, a2 + 2u, 0xFFu);
                    wr8(m, a2 + 0u, 0x00u);
                }
            } else {
                if ((rd8(m, a2 + 4u) == 0u || rd8(m, a2 + 4u) == cols_m1) && rd8(m, a2 + 2u) != 0x20u) {
                    wr8(m, a2 + 2u, 0xFFu);
                    wr8(m, a2 + 0u, 0x00u);
                }
            }

            if ((flag == 0u) ? (parity != 0u) : (parity == 0u)) {
                wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) - 8u));
            } else {
                wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) + 8u));
            }
        }
        a1 -= 0x10u;
        a2 -= 0x10u;
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
    } while ((uint16_t)d0 != 0xFFFFu);

    a1 = a4;
    d0 = set_word(d0, (uint16_t)(rd8(m, 0x0041F828u) - 1u));
    do {
        if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) {
            wr16(m, a1 + 12u, (uint16_t)(rd16(m, a1 + 12u) - 8u));
        } else {
            wr16(m, a1 + 12u, (uint16_t)(rd16(m, a1 + 12u) + 8u));
        }
        a1 += 0x10u;
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
    } while ((uint16_t)d0 != 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B0A14 (no capture reaches it yet, not counted) */
static int pb_0B0A14_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    if (rd16(m, 0x0041F76Eu) == 2u) {
        d0 = rd8(m, 0x0041F829u);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 7u);
        if ((uint16_t)d0 == rd16(m, 0x0041F7E0u)) {
            a2 = a4;
            if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) {
                wr8(m, a2 + 0u, 0x00u);
                wr8(m, a2 + 1u, 0x00u);
                wr8(m, a2 + 2u, 0xFFu);
                a2 += 0x10u;
                for (int i = 0; i < 7; i++) {
                    wr8(m, a2 + 0u, 0x80u);
                    wr8(m, a2 + 1u, 0x00u);
                    wr8(m, a2 + 2u, 0x20u);
                    a2 += 0x10u;
                }
                wr8(m, a2 + 0u, 0x00u);
                wr8(m, a2 + 1u, 0x00u);
                wr8(m, a2 + 2u, 0xFFu);
                a2 += 0x10u;
            } else {
                for (int i = 0; i < 8; i++) {
                    wr8(m, a2 + 0u, 0x80u);
                    wr8(m, a2 + 1u, 0x00u);
                    wr8(m, a2 + 2u, 0x20u);
                    a2 += 0x10u;
                }
                wr8(m, a2 + 0u, 0x00u);
                wr8(m, a2 + 1u, 0x00u);
                wr8(m, a2 + 2u, 0xFFu);
                a2 += 0x10u;
            }
            r->d[0] = d0;
            r->a[2] = a2;
            r->a[7] += 4u;
            return 0;
        }
    }

    a2 = a4;
    if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) {
        wr8(m, a2 + 0u, 0x00u);
        wr8(m, a2 + 1u, 0x00u);
        wr8(m, a2 + 2u, 0xFFu);
    }
    d1 = rd8(m, 0x0041F828u);
    d1 = set_word(d1, (uint16_t)(d1 - 1u));
    d1 = set_word(d1, (uint16_t)(d1 << 4));
    a2 += d1;
    wr8(m, a2 + 0u, 0x00u);
    wr8(m, a2 + 1u, 0x00u);
    wr8(m, a2 + 2u, 0xFFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x08CC16 (no capture reaches it yet, not counted) */
static int pb_08CC16_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);
    r->a[0] = 0x000BA306u;
    push_long(m, r, 0x0008CC24u);
    rc = Pb_08CC2A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[0] = rd32(m, save_sp);
    r->a[7] = save_sp + 8u;
    return 0;
}

/* 0x08CC02 (no capture reaches it yet, not counted) */
static int pb_08CC02_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);
    r->a[0] = 0x000B9CAEu;
    push_long(m, r, 0x0008CC10u);
    rc = Pb_08CC2A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[0] = rd32(m, save_sp);
    r->a[7] = save_sp + 8u;
    return 0;
}

/* 0x08C658 (no capture reaches it yet, not counted) */
static int pb_08C658_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    uint16_t idx = (uint16_t)r->d[0] & 0x0003u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->d[0]);
    r->d[0] = set_word(r->d[0], idx);
    push_long(m, r, 0x0008C666u);
    switch (idx) {
    case 0u:
        rc = Pb_08C67E(m, r);
        break;
    case 1u:
        rc = Pb_08C6C4(m, r);
        break;
    case 2u:
        rc = Pb_08C6E4(m, r);
        break;
    default:
        return -1;
    }
    if (rc < 0) {
        return rc;
    }
    r->d[0] = rd32(m, save_sp);
    r->a[7] = save_sp + 8u;
    return 0;
}

/* 0x003F14 (no capture reaches it yet, not counted) */
static int pb_003F14_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7] - 32u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a2;
    uint16_t d1w, d2w, d3w;
    uint8_t d4b;
    int rc;

    r->a[7] = save_sp;
    for (int i = 0; i < 5; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->d[i]);
    }
    for (int i = 0; i < 3; i++) {
        wr32(m, save_sp + 20u + (uint32_t)(i * 4), r->a[i]);
    }

    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    d3w = 0u;
    d2w = 0x007Fu;
    do {
        a2 = a5 - 0x1B54u;
        d4b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w);
        if (d4b != 0u) {
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2 + 0u, 0x0486u);
            wr8(m, a2 + 2u, d4b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            r->d[0] = 0u;
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2w;
            r->d[3] = d3w;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
            r->a[1] = a1;
            push_long(m, r, 0x00003F4Au);
            rc = Pb_003C32(m, r);
            if (rc < 0) {
                return rc;
            }
            a2 = a5 - 0x1AD4u;
            wr16(m, a2 + 0u, 0x0382u);
            wr8(m, a2 + 2u, d4b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003F58u);
            rc = Pb_003C32(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        d3w = (uint16_t)(d3w + 1u);
        d2w = (uint16_t)(d2w - 1u);
    } while (d2w != 0xFFFFu);

    d2w = 1u;
    for (int outer = 0; outer < 3; outer++) {
        for (d3w = 1u; d3w <= 8u; d3w++) {
            uint16_t idx = (uint16_t)(((uint16_t)(d2w - 1u) << 3));
            uint8_t val;
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((uint8_t)idx + (uint8_t)d3w));
            a2 = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)idx;
            val = rd8(m, a2);
            if (val != 0u) {
                a2 = a5 - 0x1AD4u;
                wr16(m, a2 + 0u, 0x058Fu);
                wr8(m, a2 + 2u, (uint8_t)d2w);
                wr8(m, a2 + 3u, (uint8_t)d3w);
                wr8(m, a2 + 4u, val);
                r->a[2] = a2 + 5u;
                r->d[0] = (r->d[0] & 0xFFFF0000u) | val;
                r->d[1] = set_word(r->d[1], d1w);
                r->d[2] = set_word(r->d[2], d2w);
                r->d[3] = set_word(r->d[3], d3w);
                push_long(m, r, 0x00003F90u);
                rc = Pb_003C32(m, r);
                if (rc < 0) {
                    return rc;
                }
            }
        }
        d2w = (uint16_t)(d2w + 1u);
    }

    wr16(m, a1 + 0x480u, (uint16_t)(d1w + d1w));
    for (int i = 0; i < 5; i++) {
        r->d[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    for (int i = 0; i < 3; i++) {
        r->a[i] = rd32(m, save_sp + 20u + (uint32_t)(i * 4));
    }
    r->a[7] = save_sp + 36u;
    return 0;
}

int Pb_0A6BA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0;
    int rc;

    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0A6BA0 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A6BAEu);
        rc = Pb_0B4C5A(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x0007u);
        wr8(m, 0x0041F858u, (uint8_t)r->d[0]);

        push_long(m, r, 0x000A6BBEu);
        rc = Pb_0B4C5A(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x0007u);
        wr8(m, 0x0041F859u, (uint8_t)r->d[0]);
    }

    wr8(m, 0x0041F85Fu, rd8(m, 0x0041F85Eu));       /* 0x0A6BC8 */
    wr8(m, 0x0040AFCAu, 0u);                        /* 0x0A6BD2 */
    wr8(m, 0x0041F863u, 0u);                        /* 0x0A6BD8 */
    wr8(m, 0x0041F864u, 0u);                        /* 0x0A6BDE */
    wr8(m, 0x0041F862u, 0u);                        /* 0x0A6BE4 */

    save_sp = r->a[7] - 20u;                        /* 0x0A6BEA movem.l a0-a4, -(a7) */
    r->a[7] = save_sp;
    for (int i = 0; i < 5; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->a[i]);
    }
    push_long(m, r, 0x000A6BF2u);                   /* 0x0A6BEE bsr.w $a75c4 */
    rc = Pb_0A75C4(m, r);
    if (rc < 0) {
        return rc;
    }
    for (int i = 0; i < 5; i++) {                   /* 0x0A6BF2 movem.l (a7)+, a0-a4 */
        r->a[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    r->a[7] = save_sp + 20u;

    wr16(m, 0x0041F7DEu, 0u);                       /* 0x0A6BF6 */
    wr16(m, 0x0041F7E0u, 0u);                       /* 0x0A6BFC */

    push_long(m, r, 0x000A6C06u);                   /* 0x0A6C02 bsr.w $a77dc */
    rc = pb_0A77DC_sub(m, r);
    if (rc < 0) {
        return rc;
    }
    push_long(m, r, 0x000A6C0Au);                   /* 0x0A6C06 bsr.w $a7776 */
    rc = Pb_0A7776(m, r);
    if (rc < 0) {
        return rc;
    }

    if (rd8(m, 0x0040AFE4u) == 0u) {                /* 0x0A6C0A..0x0A6C10 */
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A6C14..0x0A6C1C */
            a0 = 0x00413410u;                       /* 0x0A6C1E */
            wr16(m, a0 + 0x30u, rd16(m, 0x0041F784u));
            r->d[0] = rd8(m, 0x0041F858u);
            wr8(m, a0 + 0x3Fu, (uint8_t)r->d[0]);
            wr8(m, a0 + 0x15u, 0xFFu);
            r->a[0] = a0;
            push_long(m, r, 0x000A6C42u);           /* 0x0A6C3E bsr.w $a726a */
            rc = Pb_0A726A(m, r);
            if (rc < 0) {
                return rc;
            }
            a0 = r->a[0];
            wr32(m, a0 + 0x78u, rd32(m, 0x0041F6B0u)); /* 0x0A6C42 */
            wr16(m, a0 + 0x8Au, 0xFFFFu);           /* 0x0A6C4A */
            wr16(m, a0 + 0x8Cu, 0xFFFFu);           /* 0x0A6C50 */
            wr16(m, 0x0041F774u, 0u);               /* 0x0A6C56 */
            if ((rd16(m, 0x0040B05Cu) == 0u ||
                 (rd8(m, 0x0041F865u) == 0u && rd16(m, 0x0041F76Eu) != 2u)) &&
                rd8(m, 0x0040AFE5u) == 0u) {
                wr8(m, 0x0041F836u, (uint8_t)(rd8(m, 0x0041F836u) | 0x80u)); /* 0x0A6C7E */
            }
            wr8(m, 0x0041F865u, 1u);                /* 0x0A6C86 */
        } else {                                    /* 0x0A6C90 (no capture reaches it yet, not counted) */
            a0 = 0x00413510u;
            wr16(m, a0 + 0x30u, rd16(m, 0x0041F784u));
            r->d[0] = rd8(m, 0x0041F859u);
            wr8(m, a0 + 0x3Fu, (uint8_t)r->d[0]);
            wr8(m, a0 + 0x15u, 0xFFu);
            r->a[0] = a0;
            push_long(m, r, 0x000A6CB4u);           /* 0x0A6CB0 bsr.w $a726a */
            rc = Pb_0A726A(m, r);
            if (rc < 0) {
                return rc;
            }
            a0 = r->a[0];
            wr32(m, a0 + 0x78u, rd32(m, 0x0041F6B4u));
            wr16(m, a0 + 0x8Au, 0xFFFFu);
            wr16(m, a0 + 0x8Cu, 0xFFFFu);
            wr16(m, 0x0041F774u, 0u);
            if ((rd16(m, 0x0040B05Cu) == 0u ||
                 (rd8(m, 0x0041F865u) == 0u && rd16(m, 0x0041F76Eu) != 2u)) &&
                rd8(m, 0x0040AFE5u) == 0u) {
                wr8(m, 0x0041F837u, (uint8_t)(rd8(m, 0x0041F837u) | 0x80u));
            }
            wr8(m, 0x0041F865u, 1u);
        }

        if (rd16(m, 0x0041F76Eu) == 2u) {           /* 0x0A6D00 (no capture reaches it yet, not counted) */
            if (rd16(m, 0x0041F772u) != 0x12u) {    /* 0x0A6D0A */
                push_long(m, r, 0x000A6D1Au);
                rc = pb_0A81DC_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
                wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu));
                push_long(m, r, 0x000A6D28u);
                rc = pb_0B0C38_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D2Eu);
                rc = Pb_0B0FCE(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D34u);
                rc = pb_0B0A14_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
                if (rd8(m, 0x0041F864u) != 0u) {
                    push_long(m, r, 0x000A6D40u);
                    rc = Pb_0A6E52(m, r);
                    if (rc < 0) {
                        return rc;
                    }
                }
                push_long(m, r, 0x000A6D46u);
                rc = Pb_0B4D40(m, r);
                if (rc < 0) {
                    return rc;
                }
                wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]);
                push_long(m, r, 0x000A6D50u);
                rc = Pb_0B0784(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D56u);
                rc = pb_0A842A_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
            } else {                                /* 0x0A6D58 */
                push_long(m, r, 0x000A6D5Eu);
                rc = pb_0A81DC_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D62u);
                rc = Pb_0A6E52(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D68u);
                rc = Pb_0B4D40(m, r);
                if (rc < 0) {
                    return rc;
                }
                wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]);
                push_long(m, r, 0x000A6D72u);
                rc = Pb_0B0784(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D78u);
                rc = pb_0A842A_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
            }
        } else {                                    /* 0x0A6D7A */
            push_long(m, r, 0x000A6D80u);           /* 0x0A6D7A jsr $a81dc.l */
            rc = pb_0A81DC_sub(m, r);
            if (rc < 0) {
                return rc;
            }
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu)); /* 0x0A6D80 */
            push_long(m, r, 0x000A6D8Eu);           /* 0x0A6D88 jsr $b0e2c.l */
            rc = Pb_0B0E2C(m, r);
            if (rc < 0) {
                return rc;
            }
            push_long(m, r, 0x000A6D94u);           /* 0x0A6D8E jsr $b4d40.l */
            rc = Pb_0B4D40(m, r);
            if (rc < 0) {
                return rc;
            }
            wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]); /* 0x0A6D94 */
            push_long(m, r, 0x000A6D9Eu);           /* 0x0A6D98 jsr $a842a.l */
            rc = pb_0A842A_sub(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        push_long(m, r, 0x000A6DA4u);               /* 0x0A6D9E jsr $a6e88.l */
        rc = Pb_0A6E88(m, r);
        if (rc < 0) {
            return rc;
        }
    } else {                                        /* 0x0A6DA8 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F836u, (uint8_t)(rd8(m, 0x0041F836u) | 0x80u));
        a0 = 0x00413410u;
        wr16(m, a0 + 0x30u, rd16(m, 0x0041F784u));
        r->d[0] = rd8(m, 0x0041F858u);
        wr8(m, a0 + 0x3Fu, (uint8_t)r->d[0]);
        wr8(m, a0 + 0x15u, 0xFFu);
        wr16(m, a0 + 0x8Au, 0xFFFFu);
        wr16(m, a0 + 0x8Cu, 0xFFFFu);
        r->a[0] = a0;

        push_long(m, r, 0x000A6DE2u);
        rc = pb_0A81DC_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu));
        push_long(m, r, 0x000A6DF0u);
        rc = Pb_0B0E2C(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6DF6u);
        rc = pb_0A842A_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        wr16(m, 0x00407990u, 0u);
        wr16(m, 0x00407998u, 0u);
        r->d[0] = set_word(r->d[0], 0u);
        r->d[1] = set_word(r->d[1], 0u);
        push_long(m, r, 0x000A6E14u);
        rc = pb_08CC16_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6E1Au);
        rc = pb_08CC02_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6E20u);
        rc = Pb_08CD7C(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6E26u);
        rc = Pb_08CDAA(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[0] = set_word(r->d[0], 0u);
        push_long(m, r, 0x000A6E30u);
        rc = pb_08C658_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        wr32(m, r->a[0] + 0x78u, rd32(m, 0x0041F6B0u));
        wr16(m, 0x0041F774u, 0u);
        push_long(m, r, 0x000A6E44u);
        rc = pb_003F14_sub(m, r);
        if (rc < 0) {
            return rc;
        }
    }

    wr16(m, 0x0041F772u, 1u);                       /* 0x0A6E44 */
    rc = Pb_0A0C98(m, r);                           /* 0x0A6E4C jmp $a0c98.l */
    if (rc < 0 && rd16(m, 0x0041F772u) == 1u) {
        return Pb_0B5D60(m, r);
    }
    return rc;
}
