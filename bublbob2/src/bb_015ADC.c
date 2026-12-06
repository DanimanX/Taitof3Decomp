/* ROM 0x015ADC: type 2 wall handler: bsr 0x015C7A, then rts. */
#include "bb_auto.h"

int Bb_015ADC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00015AE0u);               /* 0x015ADC bsr.w 0x015C7A */
    if (Bb_015C7A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x015AE0 rts */
    return 0;
}
