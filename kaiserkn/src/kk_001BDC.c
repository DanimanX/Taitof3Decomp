/* ROM 0x001BDC: wait for the next vertical interrupt: clear the flag A5-0x7EF0 and spin until the interrupt handler sets it.
 * One turn of the wait loop 0x001BE0 per call (r->pc stays there while the flag is clear). */
#include "kk_auto.h"

int Kk_001BDC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x001BE0u) {
        wr8(m, r->a[5] - 0x7EF0u, 0u);                               /* 0x001BDC sf.b -$7ef0(a5) */
        r->pc = 0x001BE0u;
        return 0;
    }
    if (rd8(m, r->a[5] - 0x7EF0u) == 0u) return 0;                   /* 0x001BE0 tst.b -$7ef0(a5) ; 0x001BE4 beq.b $1be0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001BE6 rts */
    r->a[7] += 4u;
    return 0;
}
