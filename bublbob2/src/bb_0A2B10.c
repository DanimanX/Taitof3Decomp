/* ROM 0x0A2B10: write 0xA257 to playfield/scroll RAM 0x626000 + table[A5-0x8000]. */
#include "bb_auto.h"

int Bb_0A2B10(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0 = (int16_t)rd16(m, r->a[5] - 0x8000u); /* 0x0A2B1A move.w -$8000(a5),d0 */
    int16_t off = (int16_t)rd16(m, 0x000064F8u + (uint32_t)((int32_t)d0 * 2)); /* 0x0A2B22 */
    uint32_t a0 = 0x00626000u + (uint32_t)(int32_t)off; /* 0x0A2B14 / 0x0A2B22 */

    wr16(m, a0, 0xA257u);                      /* 0x0A2B2A move.w #$a257,(a0) */
    r->a[7] += 4u;                             /* 0x0A2B32 rts */
    return 0;
}
