/* ROM 0x0400F8: bra into 0x040104 (thunk: transition to state 0x040176):
 *
 *   0400F8  bra.b $40104
 */
#include "gl_auto.h"

int Gl_0400F8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0400F8 bra.b $40104: 0x040104's rts returns to our caller */
    return Gl_040104(m, r);
}
