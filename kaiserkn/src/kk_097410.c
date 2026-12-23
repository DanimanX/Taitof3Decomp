/* ROM 0x097410: jump to 0x0011E0; 0x097416: empty routine. */
#include "kk_auto.h"

int Kk_097410(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x097416u: goto L_097416;
    default: goto L_097410;
    }
L_097410:
    r->pc = 0x0011E0u; return 0;                                       /* 0x097410 jmp $11e0.l */
L_097416:
    r->pc = rd32(m, r->a[7]);                                          /* 0x097416 rts */
    r->a[7] += 4u;
    return 0;
}
