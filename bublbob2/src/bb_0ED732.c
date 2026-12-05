/* ROM 0x0ED732: flush the pending sound requests (0x0F4580) and rebuild the
 * whole video layout for the stage (0x0E9224); returns through the caller's
 * frame with no register of its own changed. */
#include "bb_auto.h"

int Bb_0ED732(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0ED738u);                 /* 0x0ED732 jsr $0F4580 */
    Bb_0F4580(m, r);
    push_long(m, r, 0x0ED73Eu);                 /* 0x0ED738 jsr $0E9224 */
    Bb_0E9224(m, r);
    r->a[7] += 4u;                              /* 0x0ED73E rts */
    return 0;
}
