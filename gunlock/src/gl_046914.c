/* ROM 0x046914: Set the A4+0x184 handler callback to A0 when A4+0x182 is non-negative. */
#include "gl_auto.h"

int Gl_046914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x0182u) >= 0)       /* 0x046914 tst.w $182(a4) ; 0x046918 bmi.b $4691e */
        wr32(m, a4 + 0x0184u, r->a[0]);             /* 0x04691A move.l a0, $184(a4) */
    r->a[7] += 4u;                                  /* 0x04691E rts */
    return 0;
}
