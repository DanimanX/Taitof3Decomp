/* ROM 0x131BE8: swap the two 16-bit words at A0 and A0+2 */
#include "ea_auto.h"

int Ea_131BE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t w0, w1;

    w1 = rd16(m, a0 + 2u);          /* 0x131BE8 move.w $2(a0), d0 */
    d0 = (d0 & 0xFFFF0000u) | w1;
    w0 = rd16(m, a0);              /* 0x131BEC move.w (a0), $2(a0) */
    wr16(m, a0 + 2u, w0);
    wr16(m, a0, (uint16_t)d0);     /* 0x131BF0 move.w d0, (a0) */

    r->d[0] = d0;                  /* 0x131BF2 rts */
    r->a[7] = sp + 4u;
    return 0;
}
