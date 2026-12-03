/* ROM 0x0C9EB6: process a pending jump, check range, and update the shot timer. */
#include "bb_auto.h"

int Bb_0C9EB6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C9EBAu);                  /* 0x0C9EB6 */
    if (Bb_0CA2AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EBEu);                  /* 0x0C9EBA */
    if (Bb_0CA1E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EC2u);                  /* 0x0C9EBE */
    if (Bb_0CA256(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                /* 0x0C9EC2 rts */
    return 0;
}
