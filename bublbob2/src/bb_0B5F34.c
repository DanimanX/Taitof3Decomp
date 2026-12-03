/* ROM 0x0B5F34: map each player with a ranked score to its one-based row. */
#include "bb_auto.h"

int Bb_0B5F34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x6DC8u, 0u);                            /* 0x0B5F34 */
    for (int row = 5; row >= 0; --row) {                  /* 0x0B5F38, 0x0B5F54 */
        unsigned player = rd8(m, a5 + 0x6E02u + row);    /* 0x0B5F3C */
        player &= 3u;                                     /* 0x0B5F42 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | player;
        if (player == 0u)                                 /* 0x0B5F46 */
            continue;
        --player;                                         /* 0x0B5F48 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | player;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (unsigned)(row + 1); /* 0x0B5F4A-0x0B5F4C */
        wr8(m, a5 + 0x6DC8u + player, (uint8_t)r->d[2]);  /* 0x0B5F4E */
    }
    r->d[0] |= 0xFFFFu;                                   /* 0x0B5F54 */
    r->a[7] += 4u;                                        /* 0x0B5F58 */
    return 0;
}
