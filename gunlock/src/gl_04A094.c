/* ROM 0x04A094: case 2 of the 0x4A038 dispatch: check Z distance against (a0)+4, branch to 0x04A0FA or 0x04A0C4, and run the 0x4A33A tail. */
#include "gl_auto.h"

/* ROM 0x04A33A: common tail: collision tally, energy +0x36, two sprites around 0xC1078/0xC10D8, hit test 0x03058A. */
static int tail_4A33A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x0004A340u);                                       /* 0x04A33A jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x04A340 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);        /* 0x04A342 */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                                             /* 0x04A346 */
            return -1;                                                  /* 0x04A46A (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                           /* 0x04A34A */
            wr16(m, a4 + 0x3Au, 1u);                                    /* 0x04A350 */
    }

    r->d[5] = rd8(m, a4 + 0x38u);                                       /* 0x04A356..0x04A358 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x04A35C */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] >> 4));    /* 0x04A360 */
    r->a[0] = 0x000C1078u;                                              /* 0x04A362 */

    if (rd32(m, a4 + 0x10u) != 0x00008000u) {                           /* 0x04A368 */
        r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x04A372 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], 0x002Cu);                           /* 0x04A378 */
        push_long(m, r, 0x0004A382u);                                   /* 0x04A37C jsr $2b310.l */
        if (Gl_02B310(m, r) < 0)
            return -1;
    }

    r->d[3] = set_word(r->d[3], 0x002Cu);                               /* 0x04A382 */
    w = rd16(m, a4 + 0x3Au);                                            /* 0x04A386 */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                                         /* 0x04A38C */
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)                                            /* 0x04A390 */
            r->d[3] = 2u;                                               /* 0x04A392 */
    }

    if (rd32(m, a4 + 0x10u) == 0x00008000u)                             /* 0x04A394 */
        return -1;                                                      /* 0x04A3CE (no capture reaches it yet, not counted) */

    r->d[0] = rd32(m, a4 + 0x08u);                                      /* 0x04A39E */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x0004A3AAu);                                       /* 0x04A3A4 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                             /* 0x04A3AA */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                               /* 0x04A3B0 */

    r->d[0] = rd32(m, a4 + 0x08u);                                      /* 0x04A3B4 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x00000100u;                        /* 0x04A3BA */
    r->a[0] = 0x000C10D8u;                                              /* 0x04A3C0 */
    push_long(m, r, 0x0004A3CCu);                                       /* 0x04A3C6 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                             /* 0x04A438 */
        r->a[7] += 4u;                                                  /* 0x04A468 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                                      /* 0x04A43E */
        return -1;                                                      /* 0x04A444 (no capture reaches it yet, not counted) */

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);             /* 0x04A44A */
    r->d[2] = set_word(r->d[2], 5u);                                    /* 0x04A44E */
    push_long(m, r, 0x0004A458u);                                       /* 0x04A452 jsr $3058a.l */
    if (Gl_03058A(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0x0F000F00u;                        /* 0x04A458..0x04A45C */
    if (r->d[0] != 0u)                                                  /* 0x04A462 */
        wr8(m, a4 + 0x76u, 0xFFu);                                      /* 0x04A464 */
    r->a[7] += 4u;                                                      /* 0x04A468 rts */
    return 0;
}

/* ROM 0x04A166: move the object by its velocity and run the sprite tail. */
static int s_4A166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x18u);                                      /* 0x04A166 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                 /* 0x04A16C */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + r->d[1]);                 /* 0x04A170 */
    return tail_4A33A(m, r);                                            /* 0x04A174 */
}

/* ROM 0x04A178: damp the velocity while close, then move and run the sprite tail. */
static int s_4A178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x04u, 0x0004A180u);                                   /* 0x04A178 */
    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 4);            /* 0x04A180..0x04A186 */
    if ((int32_t)r->d[0] <= 8 && (int32_t)r->d[0] >= -8)                /* 0x04A188..0x04A196 */
        r->d[0] = 0u;
    r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 4);            /* 0x04A19A */
    if ((int32_t)r->d[1] <= 8 && (int32_t)r->d[1] >= -8)                /* 0x04A19C..0x04A1AA */
        r->d[1] = 0u;
    wr32(m, a4 + 0x18u, r->d[0]);                                       /* 0x04A1AE */
    wr32(m, a4 + 0x1Cu, r->d[1]);
    return s_4A166(m, r);                                               /* 0x04A1B4 */
}

int Gl_04A094(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x14u);                                      /* 0x04A094 move.l $14(a4), d0 */
    r->d[1] = rd32(m, r->a[0] + 4u) & 0x7FFFFFFFu;                      /* 0x04A098..0x04A09C */
    r->d[0] -= r->d[1];                                                 /* 0x04A0A0 */
    if ((int32_t)r->d[0] >= 0x00000800) {                               /* 0x04A0A2..0x04A0A8 */
        /* 0x04A0FA */
        wr32(m, a4 + 0x04u, 0x0004A102u);                               /* 0x04A0FA */
        r->a[0] = rd32(m, a4 + 0x64u);                                  /* 0x04A102 */
        r->d[0] = rd32(m, a4 + 0x14u);                                  /* 0x04A106 */
        r->d[1] = rd32(m, r->a[0] + 4u) & 0x7FFFFFFFu;                  /* 0x04A10A..0x04A10E */
        r->d[0] -= r->d[1];                                             /* 0x04A112 */
        if (r->d[0] > 0x00001400u)                                      /* 0x04A114..0x04A11A */
            return s_4A166(m, r);
        return s_4A178(m, r);                                           /* 0x04A11C */
    }

    /* 0x04A0C4 */
    r->d[0] = rd32(m, a4 + 0x14u);                                      /* 0x04A0C4 */
    r->d[0] -= rd32(m, r->a[0]);                                        /* 0x04A0C8 sub.l (a0), d0 */
    if ((int32_t)r->d[0] > 0x00001400)                                  /* 0x04A0CA..0x04A0D0 */
        return s_4A166(m, r);

    /* 0x04A11E */
    wr32(m, a4 + 0x04u, 0x0004A126u);                                   /* 0x04A11E */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);             /* 0x04A126 */
    if ((uint8_t)r->d[2] == rd8(m, a4 + 0x38u))                         /* 0x04A12A..0x04A12E */
        return -1;                                                      /* 0x04A1B6 (no capture reaches it yet, not counted) */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u));                   /* 0x04A132 */
    r->d[1] = set_word(r->d[1], 0x0280u);                               /* 0x04A136 */
    push_long(m, r, 0x0004A140u);                                       /* 0x04A13A jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                             /* 0x04A140 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);             /* 0x04A144 */
    r->d[1] = set_word(r->d[1], 0x0040u);                               /* 0x04A148 */
    push_long(m, r, 0x0004A152u);                                       /* 0x04A14C jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, a4 + 0x18u)) >> 4); /* 0x04A152..0x04A15A */
    r->d[1] = (uint32_t)((int32_t)(r->d[1] - rd32(m, a4 + 0x1Cu)) >> 4); /* 0x04A156..0x04A15C */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                 /* 0x04A15E */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                 /* 0x04A162 */
    return s_4A166(m, r);
}
