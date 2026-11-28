/* ROM 0x0B9F90: clear the word at A5-0x60B6 */
#include "ea_auto.h"

int Ea_0B9F90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr16(m, a5 - 0x60B6u, 0u);               /* 0x0B9F90 clr.w -$60b6(a5) */

    r->a[7] = sp + 4u;                        /* 0x0B9F94 rts */
    return 0;
}
