/* ROM 0x0CBA64: diagonal/orthogonal wall-follow step for direction 0
 * using speed D5 and collision bits +0x1(bit 2) / +0x2(bit 0). */
#include "bb_auto.h"

int Bb_0CBA64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d5 = r->d[5];
    uint8_t f1 = rd8(m, a6 + 1u), f2 = rd8(m, a6 + 2u);

    if (f1 & 4u) {                             /* 0x0CBA64 btst #2,$1(a6) ; beq */
        if (f2 & 1u) {                         /* 0x0CBA6C btst #0,$2(a6) ; beq */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5); /* 0x0CBA74 */
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5); /* 0x0CBA78 */
            wr8(m, a6 + 0x62u, 2u);            /* 0x0CBA7C */
            r->a[7] += 4u;                     /* 0x0CBA82 rts */
            return 0;
        }
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5); /* 0x0CBA98 */
        wr8(m, a6 + 0x62u, 1u);                /* 0x0CBA9C */
        r->a[7] += 4u;                         /* 0x0CBAA2 rts */
        return 0;
    }
    if (f2 & 1u) {                             /* 0x0CBA84 btst #0,$2(a6) ; beq */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5); /* 0x0CBA8C */
        wr8(m, a6 + 0x62u, 3u);                /* 0x0CBA90 */
        r->a[7] += 4u;                         /* 0x0CBA96 rts */
        return 0;
    }
    r->a[7] += 4u;                             /* 0x0CBAA2 rts */
    return 0;
}
