/* ROM 0x04BEA4: subtract 0x1000 from D0.w and mask to 14 bits (atan2 octant 5 adjustment) */
#include "gl_auto.h"

int Gl_04BEA4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];

    (void)m;
    /* 0x04BEA4  subi.w #$1000, d0 */
    d0 = (uint16_t)(d0 - 0x1000u);
    /* 0x04BEA8  bra.b $4beb6 */
    /* 0x04BEB6  andi.w #$3fff, d0 */
    d0 &= 0x3FFFu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x04BEBA  rts */
    r->a[7] += 4u;
    return 0;
}
