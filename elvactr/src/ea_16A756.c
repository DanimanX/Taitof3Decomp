/* ROM 0x16A756: arm an object's state handler — store the code pointer
 * 0x00036E86 in the +0xF2 dispatch slot of the object at A4:
 *
 *   16A756  move.l #$36e86,$f2(a4)
 *   16A75E  rts
 *
 * One of a run of identical stubs (0x16A71A -> $36E32, 0x16A792 -> $3702A)
 * that object init tables (e.g. the table entry at 0x16A74C) install as the
 * per-object step routine. Only those four bytes change; no register is
 * touched, so only SP advances past the popped return address. */
#include "ea_auto.h"

int Ea_16A756(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 0xF2u, 0x00036E86u);  /* 0x16A756 move.l #$36e86,$f2(a4) */

    r->a[7] += 4u;                     /* 0x16A75E rts pops the return address */
    return 0;
}
