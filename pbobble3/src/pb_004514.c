/* ROM 0x004514: move A1 to D0 and return via jmp (A0). */
#include "pb_auto.h"

int Pb_004514(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = r->a[1];                              /* 0x004514 move.l a1, d0 */
    r->pc = r->a[0];                                /* 0x004516 jmp (a0) */
    return 0;
}
