/* ROM 0x0BC1AC: select the falling enemy's palette before initializing it. */
#include "bb_auto.h"

/* ROM 0x01BC70: return a cached enemy palette slot or zero if the cache is full. */
static int enemy_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], arg = r->a[7] + 4u;
    push_movem(m, r, 0x0107u);                            /* 0x01BC70 */
    int16_t group = (int16_t)rd16(m, arg);               /* 0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)group); /* 0x01BC78–0x01BC7E */

    if (slot != 0u) {
        wr16(m, arg, slot);                              /* 0x01BCCA–0x01BCCE */
    } else {
        if ((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) /* 0x01BC80–0x01BC8A */
            return -1; /* 0x01BC8C–0x01BCC8: allocation uses Line-A $A01F. */
        wr16(m, arg, 0u);                                /* 0x01BCD0 */
    }
    r->a[7] += 16u;                                      /* 0x01BCD6 */
    r->a[7] += 4u;                                       /* 0x01BCDA */
    return 0;
}

/* ROM 0x0BC1DA: initialize the falling enemy and enter mode 4. */
static int init_falling_enemy(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 3u, 0x80u);                              /* 0x0BC1DA */
    wr8(m, a6 + 0xFu, 1u);                               /* 0x0BC1E0 */
    wr16(m, a6 + 0x18u, 0x797Au);                        /* 0x0BC1E6 */
    wr16(m, a6 + 0x16u, 6u);                             /* 0x0BC1EC */
    wr16(m, a6 + 0x10u, 0u);                             /* 0x0BC1F2 */
    wr16(m, a6 + 0x12u, rd16(m, r->a[5] + 0x6E6Au));     /* 0x0BC1F6 */
    wr16(m, a6 + 0x60u, 1u);                             /* 0x0BC1FC */
    wr16(m, a6 + 0x66u, 0u);                             /* 0x0BC202 */
    wr32(m, a6 + 0x68u, 0u);                             /* 0x0BC206 */
    wr32(m, a6 + 0x6Cu, 0u);                             /* 0x0BC20A */
    wr16(m, a6 + 0x6Cu, rd16(m, a6 + 6u));               /* 0x0BC20E */

    push_long(m, r, a6);                                 /* 0x0BC214 */
    push_word(m, r, 4u);                                 /* 0x0BC216 */
    push_long(m, r, 0x0BC220u);                          /* 0x0BC21A */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* 0x0BC220 */
    r->a[7] += 4u;                                       /* 0x0BC224 */
    return 0;
}

int Bb_0BC1AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, r->d[0]);                            /* 0x0BC1AC */
    push_long(m, r, 0x0BC226u);                          /* 0x0BC1AE */
    push_word(m, r, 0x16u);                              /* 0x0BC1B2 */
    push_long(m, r, 0x0BC1BCu);                          /* 0x0BC1B6 */
    if (enemy_palette(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);                    /* 0x0BC1BC */
    r->d[0] = set_word(r->d[0], slot);
    r->a[7] += 6u;                                       /* 0x0BC1BE */
    if (slot == 0u) {                                    /* 0x0BC1C2–0x0BC1C4 */
        wr32(m, a6, 0u);                                 /* 0x0BC1C6–0x0BC1C8 */
    } else {
        wr8(m, a6 + 0xEu, (uint8_t)slot);                /* 0x0BC1CA */
        wr8(m, a6 + 0x5Eu, (uint8_t)slot);               /* 0x0BC1CE */
        push_long(m, r, 0x0BC1D6u);                      /* 0x0BC1D2 */
        if (init_falling_enemy(m, r) < 0)
            return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                          /* 0x0BC1D6 */
    r->a[7] += 8u;                                       /* 0x0BC1D6–0x0BC1D8 */
    return 0;
}
