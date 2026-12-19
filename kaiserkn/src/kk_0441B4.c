/* ROM 0x0441B4: call Kk_003E3C with D4 = 0x00000410, leaving D4 = 0x00410000 on return */
#include "kk_auto.h"

int Kk_0441B4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0441B4  clr.w    d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u);

    /* 0x0441B6  swap     d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);

    /* 0x0441B8  move.w   #$410, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0410u;

    /* 0x0441BC  jsr      $3e3c.w */
    push_long(m, r, 0x0441C0u);
    Kk_003E3C(m, r);

    /* 0x0441C0  swap     d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);

    /* 0x0441C2  rts */
    r->a[7] += 4u;
    return 0;
}
