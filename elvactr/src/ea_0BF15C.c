/* ROM 0x0BF15C: write 0xFFFF to the word at A4+0x70 (d16(A4), signed
 * offset) and return. Leaf routine: no stack frame, no callees, and every
 * register except SP is left untouched.
 *
 *   0BF15C  move.w   #$FFFF,$70(A4)
 *   0BF162  rts
 */
#include "ea_auto.h"

int Ea_0BF15C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0BF15C move.w #$FFFF,$70(A4) -- $70 = +112 */
    wr16(m, r->a[4] + 0x0070u, 0xFFFFu);

    r->a[7] = r->a[7] + 4u;                        /* 0x0BF162 rts pops the caller's PC */
    return 0;
}
