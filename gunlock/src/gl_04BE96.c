/* ROM 0x04BE96: add 0x2000 to D0.w and mask to 14 bits (atan2 octant 3 adjustment) */
#include "gl_auto.h"

int Gl_04BE96(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];

    (void)m;
    /* 0x04BE96  addi.w #$2000, d0 */
    d0 = (uint16_t)(d0 + 0x2000u);
    /* 0x04BE9A  bra.b $4beb6 */
    /* 0x04BEB6  andi.w #$3fff, d0 */
    d0 &= 0x3FFFu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x04BEBA  rts */
    r->a[7] += 4u;
    return 0;
}
