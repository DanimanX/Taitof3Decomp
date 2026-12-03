/* ROM 0x0D18D6: reset the controller byte at A5+0x6F14. */
#include "bb_auto.h"

int Bb_0D18D6(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6F14u, 0u);                    /* 0x0D18D6 */
    r->a[7] += 4u;                                     /* 0x0D18DA rts */
    return 0;
}
