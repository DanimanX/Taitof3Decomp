/* ROM 0x01D31A: update facing bit 1 of object A6 from x (+6) vs previous x
 * (+0x1A): moving left (x - px < 0) sets bit 1, moving right clears it,
 * stationary leaves it unchanged. */
#include "bb_auto.h"

int Bb_01D31A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a6 + 6u);            /* 0x01D31A */
    uint32_t px = rd32(m, a6 + 0x1Au);         /* 0x01D31E */

    r->d[0] = d0;
    if (d0 != px) {                            /* 0x01D322 beq */
        if ((d0 - px) & 0x80000000u)           /* 0x01D324 bmi */
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x02u)); /* 0x01D32C bset #1,(a6) */
        else
            wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x02u)); /* 0x01D326 bclr #1,(a6) */
    }
    r->a[7] += 4u;                             /* 0x01D330 rts */
    return 0;
}
