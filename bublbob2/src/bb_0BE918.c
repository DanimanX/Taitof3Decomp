/* ROM 0x0BE918: clear two bits and periodically apply a horizontal step. */
#include "bb_auto.h"

int Bb_0BE918(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t mask = (uint8_t)~(1u << (r->d[0] & 7u));
    wr8(m, r->a[1] + 8u, rd8(m, r->a[1] + 8u) & mask);               /* 0x0BE918 */
    wr8(m, r->a[2] + 8u, rd8(m, r->a[2] + 8u) & mask);               /* 0x0BE91C */
    r->d[0] |= 0xFFu;                                                /* 0x0BE920 */
    uint8_t timer = (uint8_t)(rd8(m, a6 + 0x62u) - 1u);
    wr8(m, a6 + 0x62u, timer);                                       /* 0x0BE924 */
    if (timer & 0x80u) {                                             /* 0x0BE928 */
        wr8(m, a6 + 0x62u, 0x20u);                                  /* 0x0BE92A */
        uint8_t mode = rd8(m, a6 + 0x60u);                           /* 0x0BE930–0x0BE932 */
        r->d[0] = rd32(m, 0x0BE944u + 4u * mode);                   /* 0x0BE936–0x0BE93C */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]);               /* 0x0BE93E */
    }
    r->a[7] += 4u;                                                   /* 0x0BE942 */
    return 0;
}
