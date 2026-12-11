/* ROM 0x04BE9C: negate D0.w, add 0x1000, and mask to 14 bits (atan2 octant 4 adjustment) */
#include "gl_auto.h"

int Gl_04BE9C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];

    (void)m;
    /* 0x04BE9C  neg.w d0 */
    d0 = (uint16_t)(0u - d0);
    /* 0x04BE9E  addi.w #$1000, d0 */
    d0 = (uint16_t)(d0 + 0x1000u);
    /* 0x04BEA2  bra.b $4beb6 */
    /* 0x04BEB6  andi.w #$3fff, d0 */
    d0 &= 0x3FFFu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x04BEBA  rts */
    r->a[7] += 4u;
    return 0;
}
