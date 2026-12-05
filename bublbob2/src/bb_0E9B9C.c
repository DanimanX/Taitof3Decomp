/* ROM 0x0E9B9C: bus-error exception handler: push A0, load the
 * "BUS ERROR" banner at 0x0EA0A6 into A0 and tail-jump to the shared
 * exception reporter at 0x0E9BF6 (a Line-A message printer, not decompiled:
 * the capture ends at that PC). */
#include "bb_auto.h"

int Bb_0E9B9C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);              /* 0x0E9B9C move.l a0,-(a7) */
    r->a[0] = 0x0EA0A6u;                /* 0x0E9B9E lea.l 0x0EA0A6(pc),a0 */
    /* 0x0E9BA2 bra.w 0x0E9BF6 -- shared reporter, not translated */
    return 0;
}
