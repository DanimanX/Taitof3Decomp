/* ROM 0x0A2AC8: write 0x7000 to playfield/scroll RAM 0x627200 + table[A5-0x8000]. */
#include "bb_auto.h"

int Bb_0A2AC8(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0 = (int16_t)rd16(m, r->a[5] - 0x8000u); /* 0x0A2AD2 move.w -$8000(a5),d0 */
    int16_t off = (int16_t)rd16(m, 0x000064F8u + (uint32_t)((int32_t)d0 * 2)); /* 0x0A2ADA */
    uint32_t a0 = 0x00627200u + (uint32_t)(int32_t)off; /* 0x0A2ACC / 0x0A2ADA */

    wr16(m, a0, 0x7000u);                      /* 0x0A2AE2 move.w #$7000,(a0) */
    r->a[7] += 4u;                             /* 0x0A2AEA rts */
    return 0;
}
