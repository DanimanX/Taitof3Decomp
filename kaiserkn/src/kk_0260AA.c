/* ROM 0x0260AA: clear 3 longs at A5-0x7EE4/-0x7EE0/-0x7EEC and set A5+0x40C8 and A5+0x40D0 to 0x0080. */
#include "kk_auto.h"

int Kk_0260AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                                  /* 0x0260AA moveq #$0, d0 */
    wr32(m, a5 - 0x7EE4u, 0u);                                     /* 0x0260AC move.l d0, -$7ee4(a5) */
    wr32(m, a5 - 0x7EE0u, 0u);                                     /* 0x0260B0 move.l d0, -$7ee0(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                     /* 0x0260B4 move.l d0, -$7eec(a5) */
    wr16(m, a5 + 0x40C8u, 0x0080u);                                /* 0x0260B8 move.w #$80, $40c8(a5) */
    wr16(m, a5 + 0x40D0u, 0x0080u);                                /* 0x0260BE move.w #$80, $40d0(a5) */
    r->a[7] += 4u;                                                 /* 0x0260C4 rts */
    return 0;
}
