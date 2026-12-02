/* ROM 0x0EF10A: flip the sprite bank A5-0x7385 and point the sprite list
 * A5-0x7394 at the bank's buffer (0x0EF186 + 4*A5-0x7386) + 6, with the
 * list length A5-0x73A2 = 0x312. */
#include "bb_auto.h"

int Bb_0EF10A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    wr8(m, a5 - 0x7385u, (uint8_t)(rd8(m, a5 - 0x7385u) ^ 1u)); /* 0x0EF10A bchg #0 */
    d0 = rd16(m, a5 - 0x7386u);                /* 0x0EF110 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr32(m, a5 - 0x7394u, rd32(m, 0x000EF186u + (uint32_t)(int32_t)(int16_t)d0 * 4u) + 6u); /* 0x0EF114-0x0EF11E */
    wr16(m, a5 - 0x73A2u, 0x0312u);            /* 0x0EF122 */
    r->a[7] += 4u;                             /* 0x0EF128 rts */
    return 0;
}
