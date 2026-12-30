/* ROM 0x08AC64: look up palette transfer table pointer at 0x08AC90[D0.w] and enqueue its entries via Pb_08AB8C. */
#include "pb_auto.h"

int Pb_08AC64(const f3mem_t *m, f3regs_t *r)
{
    int32_t idx = (int32_t)(int16_t)(uint16_t)r->d[0];

    push_long(m, r, r->a[0]);                       /* 0x08AC64 movem.l a0, -(a7) */
    r->a[0] = rd32(m, 0x0008AC90u + (uint32_t)(idx * 4)); /* 0x08AC68..0x08AC6E movea.l $8ac90(pc, d0.w * 4), a0 ; nop ; nop */

    push_long(m, r, 0x0008AC74u);                   /* 0x08AC70 bsr.w $8ab8c */
    if (Pb_08AB8C(m, r) < 0) {
        return -1;
    }

    r->a[0] = rd32(m, r->a[7]);                     /* 0x08AC74 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08AC78 rts */
    return 0;
}
