/* ROM 0x0474DC: Set the A4+0x1E4 handler callback to A0 when A4+0x1E2 is non-negative. */
#include "gl_auto.h"

int Gl_0474DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x01E2u) >= 0)       /* 0x0474DC tst.w $1e2(a4) ; 0x0474E0 bmi.b $474e6 */
        wr32(m, a4 + 0x01E4u, r->a[0]);             /* 0x0474E2 move.l a0, $1e4(a4) */
    r->a[7] += 4u;                                  /* 0x0474E6 rts */
    return 0;
}
