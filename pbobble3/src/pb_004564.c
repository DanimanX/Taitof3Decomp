/* ROM 0x004564: restore D2 and A6 from stack and return. */
#include "pb_auto.h"

int Pb_004564(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[2] = rd32(m, sp + 0u);                     /* 0x004564 movem.l (a7)+, d2/a6 */
    r->a[6] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    r->a[7] += 4u;                                  /* 0x004568 rts */
    return 0;
}
