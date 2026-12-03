/* ROM 0x0A2AA4: write 0x7002 to playfield/scroll RAM 0x627200 + table[A5-0x8000]. */
#include "bb_auto.h"

int Bb_0A2AA4(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0 = (int16_t)rd16(m, r->a[5] - 0x8000u); /* 0x0A2AAE move.w -$8000(a5),d0 */
    int16_t off = (int16_t)rd16(m, 0x000064F8u + (uint32_t)((int32_t)d0 * 2)); /* 0x0A2AB6 */
    uint32_t a0 = 0x00627200u + (uint32_t)(int32_t)off; /* 0x0A2AA8 / 0x0A2AB6 */

    wr16(m, a0, 0x7002u);                      /* 0x0A2ABE move.w #$7002,(a0) */
    r->a[7] += 4u;                             /* 0x0A2AC6 rts */
    return 0;
}
