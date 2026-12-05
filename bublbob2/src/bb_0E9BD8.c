/* ROM 0x0E9BD8: privilege-violation exception handler: push A0, load the
 * "PRIVILEGE INSTRUCTION" banner at 0x0EA19C into A0 and tail-jump to the shared
 * exception reporter at 0x0E9BF6 (a Line-A message printer, not decompiled:
 * the capture ends at that PC). */
#include "bb_auto.h"

int Bb_0E9BD8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);              /* 0x0E9BD8 move.l a0,-(a7) */
    r->a[0] = 0x0EA19Cu;                /* 0x0E9BDA lea.l 0x0EA19C(pc),a0 */
    /* 0x0E9BDE bra.w 0x0E9BF6 -- shared reporter, not translated */
    return 0;
}
