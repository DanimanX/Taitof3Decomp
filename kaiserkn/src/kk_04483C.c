/* ROM 0x04483C: viewer handler: toggle bit 8 of A2+0x16 and return. */
#include "kk_auto.h"

int Kk_04483C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) ^ 0x0100u)); /* 0x04483C eori.w #$100, $16(a2) */
    r->a[7] += 4u;                                                  /* 0x044842 bra.w $44786 -> rts */
    return 0;
}
