/* ROM 0x00268E: zero scroll/layer control slots at A5-0x7EEC..A5-0x7EA8 and clear D0. */
#include "kk_auto.h"

int Kk_00268E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                  /* 0x00268E moveq #$0, d0 */
    wr32(m, a5 - 0x7EECu, 0u);                     /* 0x002690 move.l d0, -$7eec(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                     /* 0x002694 move.l d0, -$7edc(a5) */
    wr32(m, a5 - 0x7ECCu, 0u);                     /* 0x002698 move.l d0, -$7ecc(a5) */
    wr32(m, a5 - 0x7EBCu, 0u);                     /* 0x00269C move.l d0, -$7ebc(a5) */
    wr16(m, a5 - 0x7EACu, 0u);                     /* 0x0026A0 move.w d0, -$7eac(a5) */
    wr32(m, a5 - 0x7EE4u, 0u);                     /* 0x0026A4 move.l d0, -$7ee4(a5) */
    wr32(m, a5 - 0x7ED4u, 0u);                     /* 0x0026A8 move.l d0, -$7ed4(a5) */
    wr32(m, a5 - 0x7EC4u, 0u);                     /* 0x0026AC move.l d0, -$7ec4(a5) */
    wr32(m, a5 - 0x7EB4u, 0u);                     /* 0x0026B0 move.l d0, -$7eb4(a5) */
    wr16(m, a5 - 0x7EA8u, 0u);                     /* 0x0026B4 move.w d0, -$7ea8(a5) */
    r->a[7] += 4u;                                 /* 0x0026B8 rts */
    return 0;
}
