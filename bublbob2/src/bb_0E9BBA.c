/* ROM 0x0E9BBA: zero-divide exception handler: push A0, load the
 * "ZERO DIVIDE" banner at 0x0EA121 into A0 and tail-jump to the shared
 * exception reporter at 0x0E9BF6 (a Line-A message printer, not decompiled:
 * the capture ends at that PC). */
#include "bb_auto.h"

int Bb_0E9BBA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);              /* 0x0E9BBA move.l a0,-(a7) */
    r->a[0] = 0x0EA121u;                /* 0x0E9BBC lea.l 0x0EA121(pc),a0 */
    /* 0x0E9BC0 bra.w 0x0E9BF6 -- shared reporter, not translated */
    return 0;
}
