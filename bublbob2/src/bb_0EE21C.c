/* ROM 0x0EE21C: tail of the line-RAM rebuild loop 0x0EE1D4 — dispose of the
 * two words pushed for the Line-A 0xA039 call, then repeat the loop from
 * 0x0EE1E0 (dbra d0) or return to the caller. Captured path: D0.w = 0, so the
 * dbra underflows to 0xFFFF and the routine returns. */
#include "bb_auto.h"

int Bb_0EE21C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0;

    (void)m;
    r->a[7] += 8u;                             /* 0x0EE21C addq.l #8,a7 */
    d0 = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x0EE21E dbra d0,$ee1e0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0xFFFFu) {
        /* back into the loop body at 0x0EE1E0 (inside 0x0EE1D4, which is not
         * translated): no capture reaches this path. */
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0EE222 rts */
    return 0;
}
