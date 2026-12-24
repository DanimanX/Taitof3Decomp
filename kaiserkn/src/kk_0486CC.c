/* ROM 0x0486CC: add +4(A2).w to D2.w and tail-call 0x04DBB6 (cull & enqueue sprite). */
#include "kk_auto.h"

int Kk_0486CC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 4u)); /* 0x0486CC add.w $4(a2), d2 */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    return Kk_04DBB6(m, r);                          /* 0x0486D0 jmp $4dbb6.l */
}
