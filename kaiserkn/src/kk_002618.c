/* ROM 0x002618: set A0 to 0x615000, D1 to 0x1000, then tail-jump to 0x1FC4 */
#include "kk_auto.h"

int Kk_002618(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00615000u;                         /* 0x002618 lea.l $615000, A0 */
    r->d[1] = 0x00001000u;                         /* 0x00261E move.l #$1000, D1 */
    /* 0x002624 jmp $1FC4 — tail call; callee returns directly to our caller */
    return Kk_001FC4(m, r);
}
