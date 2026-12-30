/* ROM 0x004604: return A0 in D0 and pop D2/A6 before returning. */
#include "pb_auto.h"

int Pb_004604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[0] = r->a[0];                              /* 0x004604 move.l a0, d0 */
    r->d[2] = rd32(m, sp + 0u);                     /* 0x004606 movem.l (a7)+, d2/a6 */
    r->a[6] = rd32(m, sp + 4u);
    r->a[7] = sp + 12u;                             /* 0x00460A rts (after +8 movem) */
    return 0;
}
