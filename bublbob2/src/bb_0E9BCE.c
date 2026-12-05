/* ROM 0x0E9BCE: TRAPV-instruction exception handler: push A0, load the
 * "TRAPV INSTRUCTION" banner at 0x0EA173 into A0 and tail-jump to the shared
 * exception reporter at 0x0E9BF6 (a Line-A message printer, not decompiled:
 * the capture ends at that PC). */
#include "bb_auto.h"

int Bb_0E9BCE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);              /* 0x0E9BCE move.l a0,-(a7) */
    r->a[0] = 0x0EA173u;                /* 0x0E9BD0 lea.l 0x0EA173(pc),a0 */
    /* 0x0E9BD4 bra.w 0x0E9BF6 -- shared reporter, not translated */
    return 0;
}
