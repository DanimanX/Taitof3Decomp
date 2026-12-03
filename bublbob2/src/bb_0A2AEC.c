/* ROM 0x0A2AEC: write 0x3001 to playfield/scroll RAM 0x62B400 + table[A5-0x8000]. */
#include "bb_auto.h"

int Bb_0A2AEC(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0 = (int16_t)rd16(m, r->a[5] - 0x8000u); /* 0x0A2AF6 move.w -$8000(a5),d0 */
    int16_t off = (int16_t)rd16(m, 0x000064F8u + (uint32_t)((int32_t)d0 * 2)); /* 0x0A2AFE */
    uint32_t a0 = 0x0062B400u + (uint32_t)(int32_t)off; /* 0x0A2AF0 / 0x0A2AFE */

    wr16(m, a0, 0x3001u);                      /* 0x0A2B06 move.w #$3001,(a0) */
    r->a[7] += 4u;                             /* 0x0A2B0E rts */
    return 0;
}
