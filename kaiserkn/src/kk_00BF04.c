/* ROM 0x00BF04: (mid-instruction entry inside 0x00BF02 addq.b #$1,$2(a1)) OR 0x42 into D2.b, store D2.w to $4(a1), and fall through into Kk_00BF0C. */
#include "kk_auto.h"

int Kk_00BF04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2 = r->d[2];

    d2 = (d2 & 0xFFFFFF00u) | ((d2 & 0xFFu) | 0x42u);              /* 0x00BF04 ori.b #$42,d2 */
    r->d[2] = d2;
    wr16(m, r->a[1] + 4u, (uint16_t)d2);                           /* 0x00BF08 move.w d2,$4(a1) */
    return Kk_00BF0C(m, r);                                        /* 0x00BF0C fall through */
}
