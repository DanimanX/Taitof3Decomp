/* ROM 0x01BA8E: sink the object A6 one line (y +0xA) until it reaches the
 * floor +0x5A, then clear its falling bit 6 of +2. */
#include "bb_auto.h"

int Bb_01BA8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x0Au) + 1u); /* 0x01BA8E-0x01BA92 */

    wr16(m, a6 + 0x0Au, d0);                   /* 0x01BA94 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (!((uint16_t)(d0 - rd16(m, a6 + 0x5Au)) & 0x8000u)) { /* 0x01BA98 cmp.w ; bmi */
        wr16(m, a6 + 0x0Au, rd16(m, a6 + 0x5Au)); /* 0x01BA9E */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x01BAA4 */
    }
    r->a[7] += 4u;                             /* 0x01BAAA rts */
    return 0;
}
