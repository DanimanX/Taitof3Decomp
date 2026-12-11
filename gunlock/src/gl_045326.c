/* ROM 0x045326: arm left-wing sub-object slot A4+0x240 and set handler A4+0x248 to 0x045336. */
#include "gl_auto.h"

int Gl_045326(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x248u, 0x00045336u);             /* 0x045326 move.l #$45336,$248(a4) */
    wr16(m, a4 + 0x240u, 0xFFFFu);                 /* 0x04532E move.w #$ffff,$240(a4) */
    r->a[7] += 4u;                                 /* 0x045334 rts */
    return 0;
}
