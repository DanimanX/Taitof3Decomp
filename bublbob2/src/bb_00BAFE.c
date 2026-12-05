/* ROM 0x00BAFE: prefix of the stage-flow fragment resumed after the $A010 yield
 * at 0x00BAFA: it drops that yield's already-popped word argument and clears the
 * byte flag A5+0x1FA, then hands 5 to the Line-A $A042 service (0x00BB0A).
 * The $A042 service is BIOS coroutine machinery (the same handler 0x0EA3EC is
 * inlined in Bb_00CD8E) and is not modelled here, so the capture and this
 * translation stop at the push that feeds it. */
#include "bb_auto.h"

int Bb_00BAFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                     /* 0x00BAFE addq.l #$2,a7 */
    wr8(m, r->a[5] + 0x01FAu, 0u);     /* 0x00BB00 move.b #$0,$1fa(a5) */
    /* 0x00BB06 move.w #$5,-(a7) ; 0x00BB0A dc.w $a042: end of the fragment */
    return 0;
}
