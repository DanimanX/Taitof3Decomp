/* ROM 0x0B62B0: set up sprite record pointer A0, name pointer A2, score D0,
 * and colour index D1 for high-score entry D6, then draw via 0x0B67D0. */
#include "bb_auto.h"

int Bb_0B62B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d6 = (int16_t)r->d[6];

    r->a[0] = rd32(m, 0x000B670Cu + (uint32_t)(d6 * 4)); /* 0x0B62B0 */
    r->a[2] = a5 + 0x6DCCu + (uint32_t)(d6 * 8);          /* 0x0B62B6 */
    r->d[0] = rd32(m, a5 + 0x6D6Cu + (uint32_t)(d6 * 4)); /* 0x0B62BC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x6DFCu + (uint32_t)d6); /* 0x0B62C2 */
    r->d[1] = set_word(r->d[1], r->d[1] & 7u);            /* 0x0B62C8 andi.w #7 */
    push_long(m, r, 0x000B62D0u);                         /* 0x0B62CC bsr.w 0x0B67D0 */
    Bb_0B67D0_draw(m, r);
    r->a[7] += 4u;                                        /* 0x0B62D0 rts */
    return 0;
}
