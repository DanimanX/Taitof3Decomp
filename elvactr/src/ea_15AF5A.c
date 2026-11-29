/* ROM 0x15AF5A: set object field pointers at A4+0xDA and A4+0xD8 */
#include "ea_auto.h"

int Ea_15AF5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x15AF7A;

    r->a[0] = a0;
    wr32(m, a4 + 0xDAu, a0);          /* 0x15AF5E move.l a0, $da(a4) */
    wr16(m, a4 + 0xD8u, rd16(m, a0 + 2)); /* 0x15AF62 move.w $2(a0), $d8(a4) */

    r->a[7] = sp + 4u;                /* 0x15AF68 rts */
    return 0;
}
