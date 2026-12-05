/* ROM 0x0E9BC4: CHK-instruction exception handler: push A0, load the
 * "CHK INSTRUCTION" banner at 0x0EA14A into A0 and tail-jump to the shared
 * exception reporter at 0x0E9BF6 (a Line-A message printer, not decompiled:
 * the capture ends at that PC). */
#include "bb_auto.h"

int Bb_0E9BC4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);              /* 0x0E9BC4 move.l a0,-(a7) */
    r->a[0] = 0x0EA14Au;                /* 0x0E9BC6 lea.l 0x0EA14A(pc),a0 */
    /* 0x0E9BCA bra.w 0x0E9BF6 -- shared reporter, not translated */
    return 0;
}
