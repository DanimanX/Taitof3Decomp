/* ROM 0x0ADDAC: set the flag for the player selected by D0.w. */
#include "bb_auto.h"

int Bb_0ADDAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t player = (uint32_t)(int32_t)(int16_t)r->d[0];
    wr8(m, r->a[5] + 0x6CB8u + player, 1u);   /* 0x0ADDAC */
    r->a[7] += 4u;                             /* 0x0ADDB4 rts */
    return 0;
}
