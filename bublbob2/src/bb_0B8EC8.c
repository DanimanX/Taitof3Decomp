/* ROM 0x0B8EC8: select the boss animation table entry from A5+0x6E38/0x6E39, face left or right from angle A5+0x6E3A, and compute velocity (+0x68/+0x6C) via 0x0BDD3E. */
#include "bb_auto.h"

int Bb_0B8EC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0 = (uint16_t)(rd8(m, a5 + 0x6E38u) & 3u); /* 0x0B8EC8-0x0B8ECC */
    uint16_t d1 = (uint16_t)((rd8(m, a5 + 0x6E39u) & 7u) << 2); /* 0x0B8ED0-0x0B8ED8 */
    uint16_t idx = (uint16_t)(d0 + d1);                  /* 0x0B8EDA */
    uint32_t anim = rd32(m, 0x000B8E48u + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0B8EDC */
    uint8_t ang;
    uint16_t spd;

    r->d[0] = anim;                                      /* 0x0B8EDC */
    wr32(m, a6 + 0x26u, anim);                           /* 0x0B8EE2 */
    wr32(m, a6 + 0x2Au, anim);                           /* 0x0B8EE6 */
    wr16(m, a6 + 0x2Eu, 0u);                             /* 0x0B8EEA */
    ang = rd8(m, a5 + 0x6E3Au);                          /* 0x0B8EEE */
    r->d[0] = set_word(r->d[0], ang);                    /* 0x0B8EF2 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u));   /* 0x0B8EF6 */
    if (ang < 0x40u || ang >= 0xC0u)                     /* 0x0B8EFC-0x0B8F06 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0B8F08 */
    d1 = (uint16_t)(rd8(m, a5 + 0x6E39u) & 7u);          /* 0x0B8F0E-0x0B8F12 */
    spd = rd16(m, 0x000B8F42u + (uint32_t)(int32_t)(int16_t)d1 * 2u); /* 0x0B8F16 */
    r->d[1] = set_word(r->d[1], spd);
    push_word(m, r, ang);                                /* 0x0B8F1C */
    push_word(m, r, spd);                                /* 0x0B8F1E */
    push_long(m, r, 0u);                                 /* 0x0B8F20 */
    push_long(m, r, 0u);                                 /* 0x0B8F26 */
    push_long(m, r, 0x000B8F32u);                        /* 0x0B8F2C jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u));          /* 0x0B8F32 */
    wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));               /* 0x0B8F38 */
    r->a[7] += 12u + 4u;                                 /* 0x0B8F3C-0x0B8F40 */
    return 0;
}
