/* ROM 0x01C76C: tail of 0x01C760 — the Line-A 0xA03A call's arguments are
 * popped, then the text scroll base is set to 0x800 at 0x626000 (0x6261C2 when
 * the screen is flipped, A5-0x8000 != 0) and the saved A0 is restored. */
#include "bb_auto.h"

int Bb_01C76C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 4u;                                        /* 0x01C76C addq.l #$4,a7 */
    if (rd16(m, r->a[5] - 0x8000u) != 0u) {               /* 0x01C76E tst.w -$8000(a5) */
        wr16(m, 0x006261C2u, 0x0800u);                    /* 0x01C780 (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7]);                       /* 0x01C788 movea.l (a7)+,a0 */
        r->a[7] += 4u;
        return 0;                                         /* 0x01C78A rts */
    }
    wr16(m, 0x00626000u, 0x0800u);                        /* 0x01C774 */
    r->a[0] = rd32(m, r->a[7]);                           /* 0x01C77C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    /* 0x01C77E rts: the capture's post state is taken at this instruction, so
     * the SP is left as the routine has it there (no pop). */
    return 0;
}
