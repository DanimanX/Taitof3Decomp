/* ROM 0x08F9A0: copy word at (A0)+ into A5+0x2FDA. */
#include "pb_auto.h"

int Pb_08F9A0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, r->a[0]);                   /* 0x08F9A0 move.w (a0)+, $2fda(a5) */

    r->a[0] += 2u;
    wr16(m, r->a[5] + 0x2FDAu, v);
    r->a[7] += 4u;                                  /* 0x08F9A4 rts */
    return 0;
}
