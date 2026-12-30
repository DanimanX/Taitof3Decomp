/* ROM 0x0973C4: look up table pointer from 0x0987AC indexed by word A5+0x305C into A0. */
#include "pb_auto.h"

int Pb_0973C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t idx;

    /* 0x0973C4 movem.l d0, -(a7) */
    push_long(m, r, r->d[0]);

    /* 0x0973C8..0x0973D2 lea.l $987ac.l, a0 ; move.w $305c(a5), d0 ; movea.l (a0, d0.w * 4), a0 */
    idx = (int16_t)rd16(m, a5 + 0x305Cu);
    r->a[0] = rd32(m, (uint32_t)(0x000987AC + (int32_t)idx * 4));

    /* 0x0973D6..0x0973DA movem.l (a7)+, d0 ; rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
    return 0;
}
