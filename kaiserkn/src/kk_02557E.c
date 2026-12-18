/* ROM 0x02557E: write 2x2 tilemap block (0x95CA..0x95DB) at A0 and row above. */
#include "kk_auto.h"

int Kk_02557E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr16(m, a0, 0x95CAu);                                          /* 0x02557E move.w #$95ca,(a0) */
    wr16(m, a0 - 2u, 0x95CBu);                                     /* 0x025582 move.w #$95cb,-$2(a0) */
    wr16(m, a0 - 0x80u, 0x95DAu);                                  /* 0x025588 move.w #$95da,-$80(a0) */
    wr16(m, a0 - 0x82u, 0x95DBu);                                  /* 0x02558E move.w #$95db,-$82(a0) */
    r->a[7] += 4u;                                                 /* 0x025594 rts */
    return 0;
}
