/* ROM 0x04A9FE: look up palette fade table pointer at 0x04AA2A[D0.w] and apply entries via Pb_04A926. */
#include "pb_auto.h"

int Pb_04A9FE(const f3mem_t *m, f3regs_t *r)
{
    int32_t idx = (int32_t)(int16_t)(uint16_t)r->d[0];

    push_long(m, r, r->a[0]);                       /* 0x04A9FE movem.l a0, -(a7) */
    r->a[0] = rd32(m, 0x0004AA2Au + (uint32_t)(idx * 4)); /* 0x04AA02..0x04AA08 movea.l $4aa2a(pc, d0.w * 4), a0 ; nop ; nop */

    push_long(m, r, 0x0004AA0Eu);                   /* 0x04AA0A bsr.w $4a926 */
    if (Pb_04A926(m, r) < 0) {
        return -1;
    }

    r->a[0] = rd32(m, r->a[7]);                     /* 0x04AA0E movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x04AA12 rts */
    return 0;
}
