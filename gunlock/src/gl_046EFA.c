/* ROM 0x046EFA: Set the A4+0x1B4 handler callback to A0 when A4+0x1B2 is non-negative. */
#include "gl_auto.h"

int Gl_046EFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x01B2u) >= 0)       /* 0x046EFA tst.w $1b2(a4) ; 0x046EFE bmi.b $46f04 */
        wr32(m, a4 + 0x01B4u, r->a[0]);             /* 0x046F00 move.l a0, $1b4(a4) */
    r->a[7] += 4u;                                  /* 0x046F04 rts */
    return 0;
}
