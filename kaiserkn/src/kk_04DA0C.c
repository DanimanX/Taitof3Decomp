/* ROM 0x04DA0C: initialize palette-cycle task fields on object A2. */
#include "kk_auto.h"

int Kk_04DA0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6;
    uint32_t a0;

    wr32(m, a2 - 0x0Cu, 0x0004DA2Cu);                              /* 0x04DA0C move.l #$4da2c,-$c(a2) */
    wr16(m, a2 - 0x04u, 0x0006u);                                  /* 0x04DA14 move.w #$6,-$4(a2) */
    a6 = rd32(m, a2 - 0x08u);                                      /* 0x04DA1A movea.l -$8(a2),a6 */
    a0 = a6 + 8u;                                                  /* 0x04DA1E lea.l $8(a6),a0 */
    wr32(m, a2 + 2u, a0);                                          /* 0x04DA22 move.l a0,$2(a2) */
    wr16(m, a2, 0x0001u);                                          /* 0x04DA26 move.w #$1,(a2) */
    r->a[6] = a6;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x04DA2A rts */
    return 0;
}
