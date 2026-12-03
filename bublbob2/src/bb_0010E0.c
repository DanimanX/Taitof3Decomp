/* ROM 0x0010E0: commit the new accumulator value, using the limit when
 * the preceding comparison left the negative flag clear. */
#include "bb_auto.h"

int Bb_0010E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (!(r->sr & 0x08u))                                 /* 0x0010E0 bmi.b */
        r->d[0] = rd32(m, a5 - 0x328Cu);                  /* 0x0010E2 move.l */

    wr32(m, a5 - 0x3290u, r->d[0]);                        /* 0x0010E6 move.l */
    r->sr &= (uint16_t)~0x0Fu;                             /* MOVE clears N, Z, V, C, preserves X */
    if (r->d[0] == 0u)
        r->sr |= 0x04u;
    else if (r->d[0] & 0x80000000u)
        r->sr |= 0x08u;

    r->a[7] += 4u;                                         /* 0x0010EA rts */
    return 0;
}
