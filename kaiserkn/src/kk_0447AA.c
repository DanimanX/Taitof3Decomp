/* ROM 0x0447AA: increment word at A2+0x08 and tail-branch to 0x04474E. */
#include "kk_auto.h"

int Kk_0447AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 1u));     /* 0x0447AA addq.w #$1, $8(a2) */
    return Kk_04474E(m, r);                                        /* 0x0447AE bra.b $4474e */
}
