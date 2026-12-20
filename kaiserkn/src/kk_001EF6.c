/* ROM 0x001EF6: (mid-instruction entry inside 0x001EF2 move.l #$4000000,$13c2(a5)) OR 0xC2 into D0.b and return. */
#include "kk_auto.h"

int Kk_001EF6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] | 0xC2u); /* 0x001EF6 0000 13c2: ori.b #$c2,d0 */
    r->a[7] += 4u;                                                  /* 0x001EFA 4e75: rts */
    return 0;
}
