/* ROM 0x0E9B1E: random number step: seed (A5-0x7EE4) *= 5, also returned in
 * the caller's frame at A6-8. */
#include "bb_auto.h"

int Bb_0E9B1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = rd32(m, a5 - 0x7EE4u);        /* 0x0E9B1E ; 0x0E9B22 move.l d0,d1 */
    uint32_t d0 = d1 * 4u + d1;                 /* 0x0E9B24 add.l d0,d0 x2 ; add.l d1,d0 */

    wr32(m, a5 - 0x7EE4u, d0);                  /* 0x0E9B2A */
    wr32(m, r->a[6] - 8u, rd32(m, a5 - 0x7EE4u)); /* 0x0E9B2E */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x0E9B34 rts */
    return 0;
}
