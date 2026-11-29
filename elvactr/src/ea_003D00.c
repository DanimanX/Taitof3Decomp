/* ROM 0x003D00: copy the word at (A3)+ into A4+0x7E, then store the
 * post-incremented A3 into A4+0x1C through the shared tail at 0x003DBE
 * (move.l A3,$1C(A4) ; rts).
 *
 *   003D00  move.w (A3)+,$7E(A4)
 *   003D04  bra.w  $3DBE
 *   003DBE  move.l A3,$1C(A4)      (tail, then rts)
 *
 * Only A3 (+2 from its own post-increment) and those two Work RAM fields
 * change; every other register is left as it was at entry. */
#include "ea_auto.h"

int Ea_003D00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint16_t v;

    v = rd16(m, a3);                        /* 0x003D00 move.w (A3)+,$7E(A4) */
    a3 += 2u;
    wr16(m, a4 + 0x007Eu, v);
    r->a[3] = a3;

    wr32(m, a4 + 0x001Cu, a3);              /* 0x003D04 bra.w $3DBE -> 003DBE move.l A3,$1C(A4) */

    r->a[7] += 4u;                          /* rts pops the caller's PC */
    return 0;
}
