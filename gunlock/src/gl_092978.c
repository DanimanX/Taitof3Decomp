/* ROM 0x092978: Advance and project the 32 trail entries to sprite RAM. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t divs_word(uint32_t dividend, uint16_t divisor)
{
    int32_t n = (int32_t)dividend;
    int32_t d = (int16_t)divisor;
    if (!d || (n == INT32_MIN && d == -1))
        return dividend;
    int32_t q = n / d;
    if (q < INT16_MIN || q > INT16_MAX)
        return dividend;
    return ((uint32_t)(uint16_t)(n % d) << 16) | (uint16_t)q;
}

/* ROM 0x092BC6: Advance the trail head and shift its 32 history entries. */
static int advance_trail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];

    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = rd32(m, object + 0x08u + 4u * i);        /* 0x092BC6 */
        wr32(m, object + 0x28u + 4u * i, r->d[i]);         /* 0x092BCC */
    }
    for (unsigned i = 0; i < 3; ++i)
        r->d[i] = rd32(m, object + 0x18u + 4u * i);        /* 0x092BD2 */
    wr32(m, object + 0x08u, rd32(m, object + 0x08u) + r->d[0]); /* 0x092BD8 */
    wr32(m, object + 0x0Cu, rd32(m, object + 0x0Cu) + r->d[1]); /* 0x092BDC */
    if (rd8(m, object + 0x7Eu) == 0)                       /* 0x092BE0–0x092BE4 */
        wr32(m, object + 0x10u, rd32(m, object + 0x10u) + r->d[2]); /* 0x092BE6 */
    if ((int32_t)rd32(m, object + 0x10u) < 0) {           /* 0x092BEA–0x092BEE */
        wr32(m, object + 0x10u, 0);                        /* 0x092BF0 */
        wr32(m, object + 0x20u, 0);                        /* 0x092BF4 */
    }

    r->d[0] = set_word(r->d[0], rd16(m, object + 0x11u));  /* 0x092BF8 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);         /* 0x092BFC */
    r->d[1] = 0x10000u;                                   /* 0x092C00 */
    r->d[1] = divs_word(r->d[1], r->d[0]);                 /* 0x092C06 */
    r->d[0] = set_word(r->d[0], 0x100u);                   /* 0x092C08 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[1]);         /* 0x092C0C */
    wr8(m, object + 0x44u, r->d[0]);                       /* 0x092C0E */
    wr8(m, object + 0x45u, r->d[0]);                       /* 0x092C12 */

    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = rd32(m, object + 0x28u + 4u * i);        /* 0x092C16 */
        r->d[i] -= rd32(m, object + 0x08u + 4u * i);       /* 0x092C1C–0x092C24 */
        wr16(m, object + 0x80u + 2u * i, r->d[i]);         /* 0x092C28 */
    }

    r->a[3] = object + 0x178u;                             /* 0x092C2E */
    r->a[2] = r->a[3] - 8u;                                /* 0x092C32–0x092C34 */
    r->d[7] = set_word(r->d[7], 30u);                      /* 0x092C36 */
    do {
        wr32(m, r->a[3], rd32(m, r->a[2]));               /* 0x092C3A */
        wr32(m, r->a[3] + 4u, rd32(m, r->a[2] + 4u));     /* 0x092C3C */
        r->a[3] = r->a[2];                                 /* 0x092C42 */
        r->a[2] -= 8u;                                     /* 0x092C44 */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);         /* 0x092C46 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    wr16(m, r->a[3], 0);                                   /* 0x092C4A */
    wr16(m, r->a[3] + 2u, 0);                              /* 0x092C4E */
    wr16(m, r->a[3] + 4u, 0);                              /* 0x092C54 */
    r->d[0] = set_word(r->d[0], rd16(m, object + 0x44u));   /* 0x092C5A */
    r->d[0] = set_byte(r->d[0], rd8(m, object + 0x38u));    /* 0x092C5E */
    wr16(m, r->a[3] + 6u, r->d[0]);                        /* 0x092C62 */
    push_long(m, r, 0x092C6Au);                            /* 0x092C66 */
    if (Gl_092D18(m, r) < 0)
        return -1;
    if (rd8(m, object + 0x7Eu) != 0)                       /* 0x092C6A–0x092C6E */
        wr8(m, object + 0x7Eu, rd8(m, object + 0x7Eu) - 1u); /* 0x092C70 */

    r->d[0] = rd32(m, object + 0x08u);                     /* 0x092C74 */
    r->d[1] = rd32(m, object + 0x0Cu);                     /* 0x092C78 */
    r->d[0] -= rd32(m, r->a[5] - 0x2968u);                /* 0x092C7C */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);            /* 0x092C80 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);            /* 0x092C82 */
    r->d[0] = set_word(r->d[0], r->d[0] - 8u);             /* 0x092C84 */
    r->d[1] = set_word(r->d[1], r->d[1] - 8u);             /* 0x092C86 */
    wr16(m, object + 0x24u, r->d[0]);                      /* 0x092C88 */
    wr16(m, object + 0x26u, r->d[1]);                      /* 0x092C8C */
    r->a[7] += 4u;                                         /* 0x092C90 */
    return 0;
}

/* ROM 0x0928D4: Emit and advance the trail head's flash sprite. */
static void draw_flash(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint16_t frame = rd16(m, object + 0x3Au);              /* 0x0928D4 */
    r->d[0] = set_word(r->d[0], frame);
    if ((int16_t)frame >= 0) {                             /* 0x0928D8 */
        r->a[0] -= 8u;                                     /* 0x0928DA */
        wr16(m, r->a[0], 0xCu);                            /* 0x0928DC */
        for (unsigned i = 0; i < 3; ++i)
            r->d[5 + i] = rd32(m, object + 0x60u + 4u * i); /* 0x0928E0 */
        r->d[5] -= rd32(m, r->a[5] - 0x2968u);            /* 0x0928E6 */
        r->d[7] = (uint32_t)((int32_t)r->d[7] >> 8);        /* 0x0928EA */
        r->d[7] = set_word(r->d[7], r->d[7] + 0x100u);     /* 0x0928EC */
        r->d[5] = divs_word(r->d[5], r->d[7]);             /* 0x0928F0 */
        r->d[6] = divs_word(r->d[6], r->d[7]);             /* 0x0928F2 */
        r->d[4] = divs_word(r->d[4], r->d[7]);             /* 0x0928F4 */
        r->d[5] = set_word(r->d[5], (r->d[5] - 8u) & 0xFFFu); /* 0x0928F6, 0x0928FA */
        r->d[6] = set_word(r->d[6], (r->d[6] - 8u) & 0xFFFu); /* 0x0928F8, 0x0928FE */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[5]);                         /* 0x092902 */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[6]);                         /* 0x092904 */
        r->a[0] -= 2u;
        wr16(m, r->a[0], 0);                               /* 0x092906 */
        r->a[2] = 0xC0BB6u;                                /* 0x092908 */
        r->d[0] = set_word(r->d[0], rd16(m, 0x09292Eu + 2u * frame)); /* 0x09290E */
        r->a[0] -= 2u;
        wr16(m, r->a[0], rd16(m, rd32(m, r->a[2] + 4u * (int16_t)r->d[0]) + 2u)); /* 0x092914 */
        ++frame;                                          /* 0x09291A */
        wr16(m, object + 0x3Au, frame <= 0x24u ? frame : 0xFFFFu); /* 0x09291E–0x092926 */
    }
    r->a[7] += 4u;                                         /* 0x09292C */
}

int Gl_092978(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];

    push_long(m, r, 0x09297Cu);                            /* 0x092978 */
    if (advance_trail(m, r) < 0)
        return -1;
    if ((int32_t)r->a[0] <= (int32_t)rd32(m, rd32(m, r->a[5] + 0x6204u) + 0x200u)) /* 0x09297C–0x092984 */
        goto done;
    push_long(m, r, 0x09298Cu);                            /* 0x092988 */
    draw_flash(m, r);
    if ((int32_t)r->a[0] <= (int32_t)r->a[1])              /* 0x09298C–0x09298E */
        goto done;

    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = rd32(m, object + 8u + 4u * i);           /* 0x092992 */
        wr32(m, object + 0x28u + 4u * i, r->d[i]);         /* 0x092998 */
    }
    r->a[3] = object + 0x80u;                              /* 0x09299E */
    wr16(m, object + 0x46u, 0xE0u);                        /* 0x0929A2 */
    r->d[0] = set_word(r->d[0], 31);                       /* 0x0929A8 */
    wr8(m, object + 0x7Cu, 32);                            /* 0x0929AC */
    do {
        r->a[0] -= 8u;                                     /* 0x0929B2 */
        r->a[2] = 0x092B86u;                               /* 0x0929B4 */
        uint16_t angle = ((rd8(m, r->a[3] + 7u) + 4u) & 0xF8u) >> 3; /* 0x0929BA–0x0929C4 */
        r->d[7] = set_word(r->d[7], (rd16(m, r->a[2] + 2u * angle) +
                                    rd16(m, object + 0x46u)) & 0xFFFEu); /* 0x0929C6–0x0929CE */
        wr16(m, r->a[0], r->d[7]);                         /* 0x0929D2 */
        for (unsigned i = 0; i < 3; ++i) {
            r->d[5 + i] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 2u * i); /* 0x0929D4–0x0929DC */
            uint32_t position = rd32(m, object + 0x28u + 4u * i) + r->d[5 + i];
            wr32(m, object + 0x28u + 4u * i, position);     /* 0x0929DE–0x0929E6 */
            r->d[5 + i] = position;                       /* 0x0929EA */
        }
        r->d[5] -= rd32(m, r->a[5] - 0x2968u);            /* 0x0929F0 */
        r->d[7] = (uint32_t)((int32_t)r->d[7] >> 8);        /* 0x0929F4 */
        if (r->d[7] == 0) {                                /* 0x0929F6 */
            r->d[4] = set_word(r->d[4], 8u);               /* 0x0929F8 */
            r->d[5] = (uint32_t)((int32_t)r->d[5] >> 8);   /* 0x0929FC */
            r->d[6] = (uint32_t)((int32_t)r->d[6] >> 8);   /* 0x0929FE */
        } else {
            r->d[7] = set_word(r->d[7], r->d[7] + 0x100u); /* 0x092A02 */
            r->d[4] = divs_word(0x800u, r->d[7]);          /* 0x092A06, 0x092A10 */
            r->d[5] = divs_word(r->d[5], r->d[7]);         /* 0x092A0C */
            r->d[6] = divs_word(r->d[6], r->d[7]);         /* 0x092A0E */
        }
        r->d[5] = set_word(r->d[5], r->d[5] - r->d[4]);    /* 0x092A12 */
        r->d[6] = set_word(r->d[6], r->d[6] - r->d[4]);    /* 0x092A14 */
        r->d[3] = set_word(r->d[3], r->d[5]);              /* 0x092A16 */
        r->d[4] = set_word(r->d[4], r->d[6]);              /* 0x092A18 */
        r->d[5] = set_word(r->d[5], r->d[5] & 0xFFFu);     /* 0x092A1A */
        r->d[6] = set_word(r->d[6], r->d[6] & 0xFFFu);     /* 0x092A1E */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[5]);                         /* 0x092A22 */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[6]);                         /* 0x092A24 */
        r->d[7] = set_word(r->d[7], rd16(m, r->a[3] + 6u)); /* 0x092A26 */
        r->d[7] = set_byte(r->d[7], rd8(m, r->a[3] + 6u)); /* 0x092A2A */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[7]);                         /* 0x092A2E */
        r->a[2] = 0x092B46u;                               /* 0x092A30 */
        r->d[7] = set_word(r->d[7], rd16(m, r->a[2] + 2u * angle)); /* 0x092A36–0x092A42 */
        r->a[2] = 0xCD35Cu;                                /* 0x092A46 */
        r->a[0] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[2] + 2u + (int16_t)r->d[7])); /* 0x092A4C */
        r->d[3] = set_word(r->d[3], r->d[3] + 0x78u);     /* 0x092A50 */
        if ((uint16_t)r->d[3] <= 0xF0u)                   /* 0x092A54–0x092A58 */
            r->d[4] = set_word(r->d[4], r->d[4] + 0xA8u); /* 0x092A5A */
        if ((uint16_t)r->d[3] > 0xF0u || (uint16_t)r->d[4] > 0x150u) /* 0x092A5E–0x092A62 */
            wr8(m, object + 0x7Cu, rd8(m, object + 0x7Cu) - 1u); /* 0x092A64 */
        wr8(m, object + 0x47u, rd8(m, object + 0x47u) + 1u); /* 0x092A68 */
        r->a[3] += 8u;                                     /* 0x092A6C */
        r->d[0] = set_word(r->d[0], r->d[0] - 1u);         /* 0x092A6E */
    } while ((uint16_t)r->d[0] != 0xFFFFu);

done:
    r->a[7] += 4u;                                         /* 0x092A72 */
    return 0;
}
