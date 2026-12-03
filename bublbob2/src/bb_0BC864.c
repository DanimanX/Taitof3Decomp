/* ROM 0x0BC864: initialize enemy via 0x0BC1DA, set flags/type, and pick random speeds via Rng. */
#include "bb_auto.h"

/* ROM 0x0BC1DA: set base enemy flags, sprite, frame timer, and call 0x01BE54. */
static int h_0BC1DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];

    wr8(m, a6 + 3u, 0x80u);                    /* 0x0BC1DA */
    wr8(m, a6 + 0xFu, 1u);                     /* 0x0BC1E0 */
    wr16(m, a6 + 0x18u, 0x797Au);              /* 0x0BC1E6 */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0BC1EC */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0BC1F2 */
    wr16(m, a6 + 0x12u, rd16(m, a5 + 0x6E6Au)); /* 0x0BC1F6 */
    wr16(m, a6 + 0x60u, 1u);                   /* 0x0BC1FC */
    wr16(m, a6 + 0x66u, 0u);                   /* 0x0BC202 */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0BC206 */
    wr32(m, a6 + 0x6Cu, 0u);                   /* 0x0BC20A */
    wr16(m, a6 + 0x6Cu, rd16(m, a6 + 6u));     /* 0x0BC20E */
    push_long(m, r, a6);                       /* 0x0BC214 */
    push_word(m, r, 4u);                       /* 0x0BC216 */
    push_long(m, r, 0x0BC220u);                /* 0x0BC21A */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0BC220 */
    r->a[7] += 4u;                             /* 0x0BC224 */
    return 0;
}

int Bb_0BC864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    uint32_t d5;

    push_long(m, r, 0x0BC868u);                /* 0x0BC864 */
    if (h_0BC1DA(m, r) < 0)
        return -1;
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);  /* 0x0BC868 */
    wr8(m, a6 + 2u, 0x50u);                    /* 0x0BC86E */
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);  /* 0x0BC874 */
    wr8(m, a6 + 0xEu, 0u);                     /* 0x0BC87A */
    push_long(m, r, 0x0BC884u);                /* 0x0BC87E */
    if (Bb_00657A(m, r) < 0)
        return -1;
    d5 = rd32(m, a5 - 0xAFAu) & 7u;            /* 0x0BC884-0x0BC888 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 - 3u); /* 0x0BC88E */
    wr16(m, a6 + 0x68u, (uint16_t)d5);         /* 0x0BC890 */
    wr16(m, a6 + 0x6Au, 0u);                   /* 0x0BC894 */
    push_long(m, r, 0x0BC89Eu);                /* 0x0BC898 */
    if (Bb_00657A(m, r) < 0)
        return -1;
    d5 = rd32(m, a5 - 0xAFAu) & 3u;            /* 0x0BC89E-0x0BC8A2 */
    d5 = (d5 << 16) | (d5 >> 16);              /* 0x0BC8A8 swap d5 */
    d5 = 0u - d5;                              /* 0x0BC8AA */
    wr32(m, a6 + 0x6Cu, d5);                   /* 0x0BC8AC */
    r->d[5] = d5;
    r->a[7] += 4u;                             /* 0x0BC8B0 */
    return 0;
}
