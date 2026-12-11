/* ROM 0x0AADEE: initialize object slot 0x413008 with handler 0x0AAE0E, id 1, and clear slots +0x300/+0x600/+0x900. */
#include "gl_auto.h"

int Gl_0AADEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x00413008u;                  /* 0x0AADEE lea.l $413008.l, a1 */

    r->a[1] = a1;
    wr32(m, a1 + 4u, 0x000AAE0Eu);              /* 0x0AADF4 move.l #$aae0e, $4(a1) */
    r->d[0] = 1u;                               /* 0x0AADFC moveq #$1, d0 */
    wr16(m, a1, 1u);                            /* 0x0AADFE move.w d0, (a1) */
    wr16(m, a1 + 0x300u, 0u);                   /* 0x0AAE00 clr.w $300(a1) */
    wr16(m, a1 + 0x600u, 0u);                   /* 0x0AAE04 clr.w $600(a1) */
    wr16(m, a1 + 0x900u, 0u);                   /* 0x0AAE08 clr.w $900(a1) */

    r->a[7] += 4u;                              /* 0x0AAE0C rts */
    return 0;
}
