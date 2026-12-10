/* ROM 0x092BC6: Advance the trail head and shift its 32 history entries. */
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

int Gl_092BC6(const f3mem_t *m, f3regs_t *r)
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
