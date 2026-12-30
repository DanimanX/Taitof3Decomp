/* ROM 0x04AA14: load palette-fade table pointer from 0x04AA2A[D0.w*4] and enqueue via Pb_04A94E. */
#include "pb_auto.h"

int Pb_04AA14(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[0]);                       /* 0x04AA14 movem.l a0, -(a7) */
    r->a[0] = rd32(m, (uint32_t)(0x0004AA2A + (int32_t)(int16_t)r->d[0] * 4)); /* 0x04AA18 movea.l $4aa2a(pc, d0.w*4), a0 */
    push_long(m, r, 0x0004AA24u);                   /* 0x04AA20 bsr.w $4a94e */
    if ((rc = Pb_04A94E(m, r)) < 0) {
        return rc;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x04AA24 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x04AA28 rts */
    return 0;
}
