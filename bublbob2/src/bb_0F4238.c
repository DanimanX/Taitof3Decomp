/* ROM 0x0F4238: copy the length-prefixed byte string at A5-0x72C0 into the
 * 1 KiB ring at A1, starting at index D1.w (the length byte is written
 * first; the index wraps with & 0x3FF). Same shape as elvactr 0x002E8C. */
#include "bb_auto.h"

int Bb_0F4238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] - 0x72C0u;            /* 0x0F4238 lea -$72c0(a5),a2 */
    uint32_t d0, d1 = r->d[1];

    d0 = rd8(m, a2);                            /* 0x0F423C moveq #0 ; move.b (a2)+,d0 */
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, (uint8_t)d0); /* 0x0F4240 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x0F4244 subq.w #1,d0 */
    for (;;) {                                  /* 0x0F4246 bra 0x0F424C */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu); /* 0x0F424C ; 0x0F424E */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x0F4252 dbra d0 */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, rd8(m, a2)); /* 0x0F4248 move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x0F4256 rts */
    return 0;
}
