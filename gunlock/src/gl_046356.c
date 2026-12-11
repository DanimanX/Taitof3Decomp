/* ROM 0x046356: arm the third shadow sub-block's retract-in motion script
 * (handler 0x046376, state 4, script at ROM 0x4648C, initial angle 0xC000) and
 * fall straight into 0x046376. */
#include "gl_auto.h"

int Gl_046356(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x013Cu, 0x00046376u);                 /* 0x046356 move.l #$46376,$13c(a4) */
    wr16(m, a4 + 0x0138u, 0x0004u);                     /* 0x04635E move.w #$4,$138(a4) */
    wr16(m, a4 + 0x0176u, 0xC000u);                     /* 0x046364 move.w #$c000,$176(a4) */
    wr32(m, a4 + 0x017Cu, 0x0004648Cu);                 /* 0x04636A move.l #$4648c,$17c(a4) */
    wr16(m, a4 + 0x0170u, 0x0000u);                     /* 0x046372 clr.w $170(a4) */
    return Gl_046376(m, r);                             /* falls through into 0x046376 */
}
