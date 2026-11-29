/* ROM 0x0AEE48: reset the step counter word at A4+0x94 (the phase counter that
 * 0x0AEE4E / 0x0AEE80 increment for the object driven by script 0xAF716 or
 * 0xAF73A). Nothing else changes: no register, no neighbouring byte.
 *
 *   0AEE48  426c 0094   clr.w $94(a4)
 *   0AEE4C  4e75        rts
 *
 * A4+0x94 is the only input; the whole body is one 16-bit store. */
#include "ea_auto.h"

int Ea_0AEE48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr16(m, a4 + 0x0094u, 0u);                     /* 0x0AEE48 clr.w $94(a4) */

    r->a[7] = sp + 4u;                             /* 0x0AEE4C rts pops the return address */
    return 0;
}
