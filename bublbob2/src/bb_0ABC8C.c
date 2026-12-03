/* ROM 0x0ABC8C: configure special item A4 (type +0x22 in 0xE8..0xEF): hit box
 * 0x1717, bit 7 of +1, timer from 0x0AC24C[d0*2], param from 0x0AC22C[d0*4],
 * +0x28 = 0, state = 2. Modifies d0. */
#include "bb_auto.h"

int Bb_0ABC8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0 = (int16_t)(rd16(m, a4 + 0x22u) - 0x00E8u); /* 0x0ABC98-0x0ABC9C */

    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABC8C */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABC92 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    wr16(m, a4 + 0x26u, rd16(m, 0x000AC24Cu + (int32_t)d0 * 2)); /* 0x0ABCA0 */
    wr32(m, a4 + 0x2Cu, rd32(m, 0x000AC22Cu + (int32_t)d0 * 4)); /* 0x0ABCA8 */
    wr8(m, a4 + 0x28u, 0u);                    /* 0x0ABCB0 */
    wr8(m, a4 + 0x24u, 2u);                    /* 0x0ABCB4 */
    r->a[7] += 4u;                             /* 0x0ABCBA rts */
    return 0;
}
