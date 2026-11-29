/* ROM 0x1355BE: arm the A5+0x3626 retry block -- 12 frames of the countdown at
 * A5+0x3628 and a zeroed sub-state at A5+0x362C:
 *
 *   1355BE  move.w #$c,$3626(a5)
 *   1355C4  move.w #$0,$3628(a5)
 *   1355CA  move.w #$0,$362c(a5)
 *   1355D0  rts
 *
 * No register changes; only those three Work RAM words. */
#include "ea_auto.h"

int Ea_1355BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x3626u, 0x000Cu);                /* 0x1355BE */
    wr16(m, a5 + 0x3628u, 0x0000u);                /* 0x1355C4 */
    wr16(m, a5 + 0x362Cu, 0x0000u);                /* 0x1355CA */

    r->a[7] += 4u;                                 /* 0x1355D0 rts */
    return 0;
}
