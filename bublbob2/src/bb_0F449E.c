/* ROM 0x0F449E: copy the length-prefixed byte string at A0 into the 1 KiB
 * ring at A1 from index D1.w (wrapping & 0x3FF); A0 ends past the string. */
#include "bb_auto.h"

int Bb_0F449E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0, d1 = r->d[1];

    d0 = rd8(m, a0);                            /* 0x0F449E moveq ; move.b (a0)+,d0 */
    a0 += 1u;
    for (;;) {                                  /* 0x0F44A2 bra 0x0F44AE */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x0F44AE dbra d0 */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, rd8(m, a0)); /* 0x0F44A4 */
        a0 += 1u;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu); /* 0x0F44A8 ; 0x0F44AA */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0F44B2 rts */
    return 0;
}
