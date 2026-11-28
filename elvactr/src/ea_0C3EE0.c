/* ROM 0x0C3EE0: store the routine's own address + 6 into A2+4 */
#include "ea_auto.h"

int Ea_0C3EE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr32(m, a2 + 4u, 0x000C3EEAu);   /* 0x0C3EE0 move.l #$c3eea, $4(a2) */

    r->a[7] = r->a[7] + 4u;          /* 0x0C3EE8 rts */
    return 0;
}
