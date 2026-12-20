/* ROM 0x0447B6: viewer handler: toggle bit 9 of A2+0x16 and return. */
#include "kk_auto.h"

int Kk_0447B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) ^ 0x0200u)); /* 0x0447B6 eori.w #$200, $16(a2) */
    r->a[7] += 4u;                                                  /* 0x0447BC bra $44786 -> rts */
    return 0;
}
