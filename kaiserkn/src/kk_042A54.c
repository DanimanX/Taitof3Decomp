/* ROM 0x042A54: set up 1P HUD/portrait frame (clr -$c(a6), sf -$2(a6), slot 0 locals at 0x042A60), run 0x042AEA portrait/palette setup, and yield at 0x000A86. */
#include "kk_auto.h"

int Kk_042A54(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x042A54u: break;
    default: return Kk_042AC2(m, r);                                 /* the waits of the rest of the task */
    }

    push_long(m, r, r->a[6]);                                        /* 0x042A54 link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 0x20u;
    wr32(m, r->a[6] - 0x0Cu, 0x00000000u);                           /* 0x042A58 clr.l -$c(a6) */
    wr8(m, r->a[6] - 0x02u, 0x00u);                                  /* 0x042A5C sf.b -$2(a6) */

    wr16(m, r->a[6] - 0x20u, 0x0000u);                               /* 0x042A60 clr.w -$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x004140E6u);                           /* 0x042A64 move.l #$4140e6, -$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00611650u);                           /* 0x042A6C move.l #$611650, -$18(a6) */
    wr16(m, r->a[6] - 0x14u, 0xC6C2u);                               /* 0x042A74 move.w #$c6c2, -$14(a6) */

    r->pc = 0x00042AEAu;                                             /* 0x042A7A bra.w $42aea: the rest of the task is in Kk_042AC2 */
    return Kk_042AC2(m, r);
}
