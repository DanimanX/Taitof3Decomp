/* ROM 0x0B9E0E: spawn 8 ring sparkles around object A6 using offset tables
 * at 0x0B9E52 (dx) and 0x0B9E62 (dy) via 0x0AFC24; each spawned sparkle gets
 * +0x2C = 8 and +0x12 = *(A5+0x6E36) - index. */
#include "bb_auto.h"

int Bb_0B9E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int i;

    for (i = 7; i >= 0; i--) {                      /* 0x0B9E0E move.w #7,d7 ... dbra */
        uint16_t dx = rd16(m, 0x000B9E52u + (uint32_t)i * 2u); /* 0x0B9E12 */
        uint16_t dy = rd16(m, 0x000B9E62u + (uint32_t)i * 2u); /* 0x0B9E18 */
        uint16_t x = (uint16_t)(dx + rd16(m, a6 + 6u));        /* 0x0B9E1E */
        uint16_t y = (uint16_t)(rd16(m, a6 + 0x0Au) - dy);     /* 0x0B9E22-0x0B9E26 */

        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)i;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | x;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | y;

        push_word(m, r, 0x0134u);                   /* 0x0B9E28 */
        push_word(m, r, x);                         /* 0x0B9E2C */
        push_word(m, r, y);                         /* 0x0B9E2E */
        push_long(m, r, 0x000B9E36u);               /* 0x0B9E30 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                              /* 0x0B9E36 */

        if (!(r->sr & 1u)) {                        /* 0x0B9E3A bcs */
            uint16_t prio = (uint16_t)(rd16(m, a5 + 0x6E36u) - (uint16_t)i); /* 0x0B9E42-0x0B9E46 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | prio;
            wr16(m, r->a[3] + 0x2Cu, 8u);           /* 0x0B9E3C */
            wr16(m, r->a[3] + 0x12u, prio);         /* 0x0B9E48 */
        }
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;    /* dbra finish */
    r->a[7] += 4u;                                  /* 0x0B9E50 rts */
    return 0;
}
