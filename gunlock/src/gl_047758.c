/* ROM 0x047758: Set the A4+0x214 handler callback to A0 when A4+0x212 is non-negative. */
#include "gl_auto.h"

int Gl_047758(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x0212u) >= 0)       /* 0x047758 tst.w $212(a4) ; 0x04775C bmi.b $47762 */
        wr32(m, a4 + 0x0214u, r->a[0]);             /* 0x04775E move.l a0, $214(a4) */
    r->a[7] += 4u;                                  /* 0x047762 rts */
    return 0;
}
