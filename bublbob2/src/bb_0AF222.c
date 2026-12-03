/* ROM 0x0AF222: raise the player's pickup level by one and clear the pickup. */
#include "bb_auto.h"

int Bb_0AF222(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] &= 0xFFFF0000u;                    /* 0x0AF222 move.w #0,d5 */
    push_long(m, r, 0x000AF22Au);             /* 0x0AF226 bsr.w 0x0AE84C */
    if (Bb_0AE84C(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0u);                     /* 0x0AF22A clr.l */
    r->a[7] += 4u;                            /* 0x0AF22C rts */
    return 0;
}
