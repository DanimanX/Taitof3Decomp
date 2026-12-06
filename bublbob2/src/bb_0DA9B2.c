/* ROM 0x0DA9B2: update the enemy movement, animation phase, and jump requests.
 * Fixed: 0x002160's movem.l {D0,A0} save and 0x042694's register values (D0/D1/D2/A0/A1/A6) at the callee call. */
#include "bb_auto.h"

/* ROM 0x002160: read a map cell indexed by the stack row and column. */
static int step_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                            /* 0x002160 */
    push_movem(m, r, 0x0101u);                        /* 0x002160 movem.l {D0,A0},-(a7) */
    uint32_t map = rd32(m, sp + 4u);                  /* 0x002164 */
    uint16_t cell = (uint16_t)(rd16(m, sp + 10u) * 36u + rd16(m, sp + 12u)); /* 0x002168-0x002170 */

    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)cell)); /* 0x002174-0x00217C */
    r->d[0] = rd32(m, r->a[7]);                       /* 0x002180 movem.l (a7)+,{D0,A0} */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                    /* 0x002184 rts */
    return 0;
}

/* Push the four arguments used by the two map scans. */
static uint16_t read_cell(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    push_word(m, r, col);                             /* 0x0DAAA8 / 0x0DAB58 / 0x0DABB6 */
    push_word(m, r, row);                             /* 0x0DAAAA / 0x0DAB64 / 0x0DABC2 */
    push_word(m, r, 0u);                              /* 0x0DAAAC / 0x0DAB66 / 0x0DABC4 */
    push_long(m, r, r->a[5] - 0xAD8u);               /* 0x0DAAB0 / 0x0DAB6A / 0x0DABC8 */
    push_long(m, r, ret);                             /* 0x0DAAB4 / 0x0DAB6E / 0x0DABCC */
    step_002160(m, r);
    uint16_t result = rd16(m, r->a[7] + 4u);          /* 0x0DAABA / 0x0DAB74 / 0x0DABD2 */
    r->a[7] += 10u;                                   /* 0x0DAABE / 0x0DAB78 / 0x0DABD6 */
    return result;
}

/* ROM 0x0DAA34: tick the movement timer, toggling the state selector on expiry. */
static int step_0DAA34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x6Cu) != 3u) {                  /* 0x0DAA34-0x0DAA3A */
        uint16_t timer = (uint16_t)(rd16(m, obj + 0x74u) - 1u);

        wr16(m, obj + 0x74u, timer);                  /* 0x0DAA3C */
        if (timer & 0x8000u) {                        /* 0x0DAA40 */
            wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) ^ 1u); /* 0x0DAA42 */
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, obj + 0x7Au) - 8u)); /* 0x0DAA48-0x0DAA4C */
            wr16(m, obj + 0x74u, (uint16_t)r->d[1]);  /* 0x0DAA4E */
        }
        if (rd8(m, obj + 0x6Du) & 1u) {              /* 0x0DAA52-0x0DAA58 */
            wr8(m, obj + 0x6Cu, 0u);                 /* 0x0DAA5A-0x0DAA60 */
        } else {
            wr8(m, obj + 0x64u, 0u);                 /* 0x0DAA62 */
            wr8(m, obj + 0x6Cu, 1u);                 /* 0x0DAA66 */
        }
    }
    r->a[7] += 4u;                                    /* 0x0DAA6C */
    return 0;
}

/* ROM 0x0DAA6E: on timer expiry, scan up to five map cells in the facing direction. */
static int step_0DAA6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x6Cu) == 3u)                    /* 0x0DAA6E-0x0DAA74 */
        goto done;

    uint16_t timer = (uint16_t)(rd16(m, obj + 0x76u) - 1u);

    wr16(m, obj + 0x76u, timer);                      /* 0x0DAA76 */
    if (!(timer & 0x8000u))                           /* 0x0DAA7A */
        goto done;

    timer = rd16(m, obj + 0x7Au) >> 2;               /* 0x0DAA7C-0x0DAA80 */
    r->d[0] = set_word(r->d[0], timer);
    wr16(m, obj + 0x76u, timer);                      /* 0x0DAA82 */
    if (rd8(m, obj + 0x66u) == 0u)                    /* 0x0DAA86-0x0DAA8A */
        r->d[4] = 1u;                                /* 0x0DAA8C-0x0DAA8E */
    else
        r->d[4] = set_word(r->d[4], 0xFFFFu);         /* 0x0DAA90 */

    uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 2u); /* 0x0DAA94-0x0DAA9A */
    uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - 1u); /* 0x0DAA9C-0x0DAAA2 */

    r->d[0] = set_word(r->d[0], col);
    r->d[1] = set_word(r->d[1], row);
    r->d[2] = set_word(r->d[2], 4u);                  /* 0x0DAAA4 */
    for (int i = 4; i >= 0; --i) {                    /* 0x0DAAA8-0x0DAAC8 */
        uint16_t cell = read_cell(m, r, col, row, 0x0DAABAu);

        r->d[3] = set_word(r->d[3], cell);            /* 0x0DAABA */
        if (cell != 0u)                               /* 0x0DAAC2-0x0DAAC4 */
            goto done;
        col = (uint16_t)(col + r->d[4]);              /* 0x0DAAC6 */
        r->d[0] = set_word(r->d[0], col);
        r->d[2] = set_word(r->d[2], (uint16_t)(i - 1)); /* 0x0DAAC8 */
    }
    wr8(m, obj + 0x6Cu, 3u);                         /* 0x0DAACC */
    wr8(m, obj + 0x6Eu, 0u);                         /* 0x0DAAD2 */
done:
    r->a[7] += 4u;                                    /* 0x0DAAD6 */
    return 0;
}

/* ROM 0x0DAA00: load the horizontal speed indexed by the enemy speed class. */
static int step_0DAA00(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed = rd16(m, r->a[6] + 0x4Cu);

    r->d[0] = set_word(r->d[0], speed);               /* 0x0DAA00 */
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed * 4u); /* 0x0DAA04 */
    r->a[7] += 4u;                                    /* 0x0DAA0C */
    return 0;
}

/* ROM 0x0DAAD8: reverse horizontal direction after hitting either wall. */
static int step_0DAAD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t contact = rd8(m, obj + 1u);               /* 0x0DAAD8, 0x0DAAF0 */

    if (contact & 4u)                                /* 0x0DAADE */
        wr32(m, obj + 6u, rd32(m, obj + 6u) - r->d[5]); /* 0x0DAAE0 */
    else if (contact & 8u)                           /* 0x0DAAF6 */
        wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[5]); /* 0x0DAAF8 */
    if (contact & 0xCu) {
        wr8(m, obj + 0x66u, rd8(m, obj + 0x66u) ^ 1u); /* 0x0DAAE4, 0x0DAAFC */
        wr8(m, obj + 0x6Au, rd8(m, obj + 0x6Au) + 1u); /* 0x0DAAEA, 0x0DAB02 */
    }
    r->a[7] += 4u;                                    /* 0x0DAAEE, 0x0DAB06 */
    return 0;
}

/* ROM 0x0DAB08: check wall contact and scan upward for the next opening. */
static int step_0DAB08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t y = rd16(m, obj + 0xAu);

    if (rd8(m, obj + 0x64u) == 1u) {                 /* 0x0DAB08-0x0DAB0E */
        uint16_t previous_y = rd16(m, obj + 0x62u);

        r->d[0] = set_word(r->d[0], previous_y);      /* 0x0DAB10 */
        if ((int16_t)previous_y <= (int16_t)y) {      /* 0x0DAB14-0x0DAB18 */
            wr8(m, obj + 0x64u, 2u);                 /* 0x0DAB1A */
            goto done;                               /* 0x0DAB20 */
        }
        wr8(m, obj + 0x64u, 0u);                      /* 0x0DAB22 */
    }
    int left = rd8(m, obj + 0x66u) != 0u;             /* 0x0DAB26-0x0DAB2A */
    uint8_t wall = left ? 8u : 4u;

    if (rd8(m, obj + 1u) & wall) {                   /* 0x0DAB2C-0x0DAB32 / 0x0DAB88-0x0DAB8E */
        uint32_t x = rd32(m, obj + 6u);

        wr32(m, obj + 6u, left ? x + r->d[5] : x - r->d[5]); /* 0x0DAB34 / 0x0DAB90 */
        wr8(m, obj + 0x66u, rd8(m, obj + 0x66u) ^ 1u); /* 0x0DAB38 / 0x0DAB94 */
        wr8(m, obj + 0x6Au, rd8(m, obj + 0x6Au) + 1u); /* 0x0DAB3E / 0x0DAB9A */
        goto done;                                   /* 0x0DAB42 / 0x0DAB9E */
    }
    if ((int16_t)y <= 0x38)                          /* 0x0DAB44-0x0DAB4A / 0x0DABA0-0x0DABA6 */
        goto done;

    uint16_t x_word = rd16(m, obj + 6u);
    uint16_t col = left ? (uint16_t)((uint16_t)(x_word - 0x10u) >> 3)
                        : (uint16_t)((x_word >> 3) - 2u); /* 0x0DAB4C-0x0DAB52 / 0x0DABA8-0x0DABB0 */
    uint32_t ret = left ? 0x0DABD2u : 0x0DAB74u;

    r->d[1] = set_word(r->d[1], col);
    r->d[2] = set_word(r->d[2], 4u);                  /* 0x0DAB54 / 0x0DABB2 */
    for (int i = 4; i >= 0; --i) {
        uint16_t row = (uint16_t)((y >> 3) - i - 2);  /* 0x0DAB5A-0x0DAB62 / 0x0DABB8-0x0DABC0 */

        r->d[0] = set_word(r->d[0], row);
        uint16_t cell = read_cell(m, r, col, row, ret);
        r->d[0] = set_word(r->d[0], cell);            /* 0x0DAB74 / 0x0DABD2 */
        if (cell == 0u) {                            /* 0x0DAB7C-0x0DAB7E / 0x0DABDA-0x0DABDC */
            wr8(m, obj + 0x64u, 1u);                 /* 0x0DABE4 */
            break;
        }
        r->d[2] = set_word(r->d[2], (uint16_t)(i - 1)); /* 0x0DAB82 / 0x0DABDE */
    }
done:
    r->a[7] += 4u;                                    /* 0x0DAB86 / 0x0DABE2 / 0x0DABEA */
    return 0;
}

/* ROM 0x042694: marshal the arguments of the slide's effect 0x54. */
static int slide_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);
    uint32_t descriptor = 0x0426DEu + 8u * id;        /* 0x04269C-0x0426A4 */

    if (rd16(m, sp + 18u) != 0u || rd32(m, descriptor + 4u) != 0x0C78B6u)
        return -1;                                   /* 0x0426B6-0x0426C4, 0x0426D2 */
    push_movem(m, r, 0x471Fu);                        /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                       /* 0x042698 movea.l 0x2a(a7),a6 */
    r->d[0] = set_word(r->d[0], id);                  /* 0x04269C move.w 0x28(a7),d0 */
    r->a[1] = rd32(m, descriptor);                    /* 0x0426A4 movea.l (a0)+,a1 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                      /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                      /* 0x0426AA */
    push_long(m, r, r->a[6]);                         /* 0x0426C8 pea.l (a6) */
    push_long(m, r, r->a[1]);                         /* 0x0426CA pea.l (a1) */
    push_long(m, r, r->d[1]);                         /* 0x0426CC */
    push_long(m, r, r->d[2]);                         /* 0x0426CE */
    push_word(m, r, (uint16_t)r->d[0]);               /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                       /* 0x0426D2 */
    if (Bb_0C78B6(m, r) < 0)
        return -1;
    r->a[7] += 18u;                                   /* 0x0426D6 adda.w d4,a7 */
    r->d[0] = rd32(m, r->a[7]);                       /* 0x0426D8 movem.l (a7)+,d0-d4/a0-a2/a6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[6] = rd32(m, r->a[7] + 32u);
    r->a[7] = sp + 4u;                                /* 0x0426DC rts */
    return 0;
}

/* ROM 0x0DAD02: restart the animation for the first phase of state 3. */
static int step_0DAD02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr32(m, obj + 0x26u, 0x0DA7F0u);                 /* 0x0DAD02 */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u));      /* 0x0DAD0A */
    wr16(m, obj + 0x2Eu, 0u);                        /* 0x0DAD10 */
    wr8(m, obj + 0x6Eu, rd8(m, obj + 0x6Eu) + 1u);  /* 0x0DAD14 */
    r->a[7] += 4u;                                    /* 0x0DAD18 */
    return 0;
}

/* ROM 0x0DAD1A: wait for the animation to finish before installing the slide velocity. */
static int step_0DAD1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 2u) & 0x80u) {                  /* 0x0DAD1A-0x0DAD20 */
        wr8(m, obj + 0x6Eu, rd8(m, obj + 0x6Eu) + 1u); /* 0x0DAD22 */
        wr32(m, obj + 0x26u, 0x0DA7FCu);             /* 0x0DAD26 */
        wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u));  /* 0x0DAD2E */
        wr16(m, obj + 0x2Eu, 0u);                    /* 0x0DAD34 */
        r->d[0] = r->d[5] << 1;                      /* 0x0DAD38-0x0DAD3A */
        wr32(m, obj + 0x70u, r->d[0]);               /* 0x0DAD3C */
    }
    r->a[7] += 4u;                                    /* 0x0DAD40 */
    return 0;
}

/* ROM 0x0DAD42: move the sliding enemy, handling wall contact, slowdown and its effect. */
static int step_0DAD42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6], cooldown = r->a[5] + 0x6F2Au;

    if (rd8(m, obj + 1u) & 2u) {                     /* 0x0DAD42-0x0DAD48 */
        wr8(m, obj + 0x66u, rd8(m, obj + 0x66u) ^ 1u); /* 0x0DAD4A */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 2u); /* 0x0DAD50 */
        wr8(m, obj + 0x6Eu, 0u);                     /* 0x0DAD56 */
        push_long(m, r, obj);                        /* 0x0DAD5A */
        push_word(m, r, 1u);                         /* 0x0DAD5C */
        push_long(m, r, 0x0DAD66u);                  /* 0x0DAD60 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0DAD66 */
        wr8(m, obj + 0x6Cu, (rd8(m, obj + 0x6Du) & 1u) ? 0u : 1u); /* 0x0DAD6A-0x0DAD80 */
    } else {
        uint32_t velocity = rd32(m, obj + 0x70u);     /* 0x0DAD82 */

        r->d[0] = rd8(m, obj + 0x66u) ? 0u - velocity : velocity; /* 0x0DAD86-0x0DAD8C */
        wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[0]); /* 0x0DAD8E */
        if (velocity & 0x80000000u) {                     /* 0x0DAD92-0x0DAD96 */
            wr8(m, obj + 0x6Eu, rd8(m, obj + 0x6Eu) + 1u); /* 0x0DAD98 */
            wr32(m, obj + 0x70u, 0u);                /* 0x0DAD9C */
            wr8(m, obj + 0x6Fu, 0x20u);              /* 0x0DADA0 */
            wr32(m, obj + 0x26u, 0x0DA7FCu);         /* 0x0DADA6 */
            wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DADAE */
            wr16(m, obj + 0x2Eu, 0u);                /* 0x0DADB4 */
        } else {
            if ((int32_t)velocity <= 0x18000) {      /* 0x0DADBA-0x0DADC2 */
                uint8_t delay = (uint8_t)(rd8(m, cooldown) - 1u);

                wr8(m, cooldown, delay);             /* 0x0DADC4 */
                if (delay & 0x80u) {                  /* 0x0DADC8 */
                    wr8(m, cooldown, 8u);            /* 0x0DADCA */
                    push_word(m, r, 0u);             /* 0x0DADD0 */
                    push_long(m, r, rd32(m, obj + 6u)); /* 0x0DADD4 */
                    push_long(m, r, rd32(m, obj + 0xAu)); /* 0x0DADD8 */
                    push_long(m, r, obj);            /* 0x0DADDC */
                    push_word(m, r, 0x54u);          /* 0x0DADDE */
                    push_long(m, r, 0x0DADE8u);      /* 0x0DADE2 */
                    if (slide_effect(m, r) < 0)
                        return -1;
                    r->a[7] += 16u;                   /* 0x0DADE8 */
                }
            }
            wr32(m, obj + 0x70u, rd32(m, obj + 0x70u) - 0x800u); /* 0x0DADEC */
        }
    }
    r->a[7] += 4u;                                    /* 0x0DADF4 */
    return 0;
}

/* ROM 0x0DADFC: finish state 3 and request a jump with no horizontal controls. */
static int step_0DADFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr8(m, obj + 0x6Eu, 0u);                         /* 0x0DADFC */
    wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 2u);   /* 0x0DAE00 */
    wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 4u);   /* 0x0DAE06 */
    wr8(m, obj + 0x6Cu, (rd8(m, obj + 0x6Du) & 1u) ? 0u : 1u); /* 0x0DAE0C-0x0DAE1C */
    r->a[7] += 4u;                                    /* 0x0DAE22 */
    return 0;
}

/* ROM 0x0DADF6: tick the recovery timer and finish state 3 on expiry. */
static int step_0DADF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t timer = (uint8_t)(rd8(m, obj + 0x6Fu) - 1u);

    wr8(m, obj + 0x6Fu, timer);                       /* 0x0DADF6 */
    if (timer & 0x80u)                                /* 0x0DADFA falls through */
        return step_0DADFC(m, r);
    r->a[7] += 4u;                                    /* 0x0DAE22 */
    return 0;
}

/* ROM 0x0DACDA: dispatch the active phase of state 3. */
static int step_0DACDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr8(m, obj + 0x64u, 0u);                         /* 0x0DACDA */
    r->d[0] = rd8(m, obj + 0x6Eu);                   /* 0x0DACDE-0x0DACE0 */
    uint32_t routine = rd32(m, 0x0DACEEu + 4u * r->d[0]);
    int rc;

    push_long(m, r, 0x0DACEAu);                       /* 0x0DACE4 */
    switch (routine) {
    case 0x0DAD02u: rc = step_0DAD02(m, r); break;
    case 0x0DAD1Au: rc = step_0DAD1A(m, r); break;
    case 0x0DAD42u: rc = step_0DAD42(m, r); break;
    case 0x0DADF6u: rc = step_0DADF6(m, r); break;
    case 0x0DADFCu: rc = step_0DADFC(m, r); break;
    default: return -1;
    }
    if (rc < 0)
        return -1;
    r->a[7] += 4u;                                    /* 0x0DACEA-0x0DACEC */
    return 0;
}

/* ROM 0x0DAA0E: move horizontally and set the facing bit outside state 3. */
static int step_0DAA0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x6Cu) != 3u) {                  /* 0x0DAA0E-0x0DAA14 */
        if (rd8(m, obj + 0x66u) == 0u) {              /* 0x0DAA16-0x0DAA1A */
            wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[5]); /* 0x0DAA1C */
            wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DAA20-0x0DAA26 */
        } else {
            wr32(m, obj + 6u, rd32(m, obj + 6u) - r->d[5]); /* 0x0DAA28 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u);  /* 0x0DAA2C */
        }
    }
    r->a[7] += 4u;                                    /* 0x0DAA32 */
    return 0;
}

/* ROM 0x0DACC0: start the pause after the thirtieth wall reversal. */
static int step_0DACC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x64u) == 0u && rd8(m, obj + 0x6Au) == 0x1Eu) { /* 0x0DACC0-0x0DACCC */
        wr8(m, obj + 0x6Au, 0u);                     /* 0x0DACCE */
        wr8(m, obj + 0x64u, 3u);                     /* 0x0DACD2 */
    }
    r->a[7] += 4u;                                    /* 0x0DACD8 */
    return 0;
}

/* ROM 0x01C1A6: install the airborne speed and reset the jump controls. */
static int step_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], obj = rd32(m, sp + 10u);
    uint32_t saved_d0 = r->d[0], saved_a6 = r->a[6];

    push_movem(m, r, 0x4001u);                        /* 0x01C1A6 */
    r->a[6] = obj;                                    /* 0x01C1AA */
    wr8(m, obj + 1u, rd8(m, obj + 1u) | 0x20u);      /* 0x01C1AE */
    wr32(m, obj + 0x40u, rd32(m, sp + 4u));           /* 0x01C1B4 */
    push_long(m, r, obj);                             /* 0x01C1BA */
    push_word(m, r, 2u);                              /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                       /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x01C1C4 */
    wr16(m, obj + 0x48u, rd16(m, obj + 0xAu));        /* 0x01C1C8 */
    uint16_t dir = rd16(m, sp + 8u);                  /* 0x01C1CE */
    wr8(m, obj + 0x52u, dir);                        /* 0x01C1D2 */
    wr8(m, obj + 0x53u, dir);                        /* 0x01C1D6 */
    wr16(m, obj + 0x56u, 0u);                        /* 0x01C1DA */
    r->d[0] = saved_d0; r->a[6] = saved_a6;          /* 0x01C1E0 */
    r->a[7] = sp + 4u;                                /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch an enemy with the alternate jump speed table. */
static int step_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], obj = rd32(m, sp + 6u);
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];

    push_movem(m, r, 0x4003u);                        /* 0x01C16C */
    r->a[6] = obj;                                    /* 0x01C170 */
    uint16_t dir = rd16(m, sp + 4u);                  /* 0x01C174 */
    r->d[0] = set_word(r->d[0], dir);
    int16_t speed_class = (int16_t)rd16(m, obj + 0x4Cu); /* 0x01C178 */
    r->d[1] = rd32(m, 0x01BDACu + (uint32_t)(int32_t)speed_class * 4u); /* 0x01C17C */
    push_long(m, r, obj);                             /* 0x01C184 */
    push_word(m, r, dir);                             /* 0x01C186 */
    push_long(m, r, r->d[1]);                         /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                       /* 0x01C18A */
    if (step_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                   /* 0x01C18E */
    push_long(m, r, obj);                             /* 0x01C192 */
    push_word(m, r, 2u);                              /* 0x01C194 */
    push_long(m, r, 0x01C19Cu);                       /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x01C19C */
    r->d[0] = saved_d0; r->d[1] = saved_d1; r->a[6] = saved_a6; /* 0x01C1A0 */
    r->a[7] = sp + 4u;                                /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0DAC80: consume the pending jump request with the selected horizontal controls. */
static int step_0DAC80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t flags = rd8(m, obj + 0x6Du);

    if (flags & 2u) {                                /* 0x0DAC80-0x0DAC86 */
        push_long(m, r, obj);                        /* 0x0DAC88 */
        uint16_t dir = 0u;                           /* 0x0DACA4 */
        if (!(flags & 4u))                            /* 0x0DAC8A-0x0DAC90 */
            dir = rd8(m, obj + 0x66u) ? 0xFFFFu : 1u; /* 0x0DAC92-0x0DACA2 */
        push_word(m, r, dir);
        push_long(m, r, 0x0DACAEu);                  /* 0x0DACA8 */
        if (step_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0DACAE */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~2u); /* 0x0DACB2 */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~4u); /* 0x0DACB8 */
    }
    r->a[7] += 4u;                                    /* 0x0DACBE */
    return 0;
}

/* ROM 0x0DA9EA: handle a pending jump at the end of the update. */
static int step_0DA9EA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0DA9EEu);                       /* 0x0DA9EA */
    if (step_0DAC80(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                    /* 0x0DA9EE */
    return 0;
}

/* ROM 0x0DABEC: change to the pause handler or process the queued jump. */
static int step_0DABEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x64u) != 0u) {                 /* 0x0DABEC-0x0DABF0 */
        wr16(m, obj + 0x62u, rd16(m, obj + 0xAu));   /* 0x0DABF2 */
        wr32(m, r->a[4], 0x0DAC3Eu);                 /* 0x0DABF8, 0x0DAC36 */
        r->a[7] += 4u;                                /* 0x0DAC3C */
        return 0;
    }
    return step_0DA9EA(m, r);                         /* 0x0DAC32 */
}

int Bb_0DA9B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr32(m, r->a[4], 0x0DA9B2u);                     /* 0x0DA9B2 */
    wr8(m, obj + 2u, rd8(m, obj + 2u) & ~0x10u);     /* 0x0DA9B8 */
    wr8(m, obj + 2u, rd8(m, obj + 2u) & ~8u);        /* 0x0DA9BE */
    push_long(m, r, 0x0DA9C8u);                       /* 0x0DA9C4 */
    step_0DAA34(m, r);
    push_long(m, r, 0x0DA9CCu);                       /* 0x0DA9C8 */
    step_0DAA6E(m, r);
    push_long(m, r, 0x0DA9D0u);                       /* 0x0DA9CC */
    step_0DAA00(m, r);
    r->d[0] = rd8(m, obj + 0x6Cu);                   /* 0x0DA9D0-0x0DA9D2 */
    uint32_t routine = rd32(m, 0x0DA9F0u + 4u * r->d[0]);
    int rc;

    push_long(m, r, 0x0DA9DCu);                       /* 0x0DA9D6 */
    switch (routine) {
    case 0x0DAB08u: rc = step_0DAB08(m, r); break;
    case 0x0DAAD8u: rc = step_0DAAD8(m, r); break;
    case 0x0DACDAu: rc = step_0DACDA(m, r); break;
    default: return -1;
    }
    if (rc < 0)
        return -1;
    push_long(m, r, 0x0DA9E2u);                       /* 0x0DA9DE */
    step_0DAA0E(m, r);
    push_long(m, r, 0x0DA9E6u);                       /* 0x0DA9E2 */
    step_0DACC0(m, r);
    return step_0DABEC(m, r);                         /* 0x0DA9E6 */
}
