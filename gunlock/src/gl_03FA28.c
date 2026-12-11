/* ROM 0x03FA28: arm the next state at 0x03FA30 and fall straight into it:
 *
 *   03FA28  move.l #$3fa30, $4(a4)
 *   03FA30  (body of the 0x03FA30 bob/seek tick)
 */
#include "gl_auto.h"

int Gl_03FA28(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03FA28 move.l #$3fa30, $4(a4) */
    wr32(m, r->a[4] + 0x0004u, 0x0003FA30u);
    /* falls through into 0x03FA30 */
    return Gl_03FA30(m, r);
}
