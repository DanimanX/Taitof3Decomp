/* ROM 0x0447EE: viewer handler: decrement A2+0x08, then continue with the input bit tests at 0x04474E. */
#include "kk_auto.h"

int Kk_0447EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    wr16(m, a2 + 8u, (uint16_t)(rd16(m, a2 + 8u) - 1u));   /* 0x0447EE subq.w #$1, $8(a2) */
    return Kk_04474E(m, r);                                /* 0x0447F2 bra.w $4474e */
}
