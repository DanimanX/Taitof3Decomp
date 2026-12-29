/* ROM 0x0016C2: compute rising/falling input edges for 6 port bytes (A5-0x6B4..0x69D). */
#include "pb_auto.h"

int Pb_0016C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0 = 0, d1 = 0, d2 = 0;

    static const uint16_t offs[6] = {
        0x06B4u, 0x06B0u, 0x06ACu, 0x06A8u, 0x06A4u, 0x06A0u
    };
    /* 0x0016C2..0x00175A: for each port slot (cur at -off, prev at -(off-2)):
     * rising = cur & ~prev at -(off-1); falling = ~cur & prev at -(off-3). */
    for (int i = 0; i < 6; i++) {
        uint16_t off = offs[i];
        d1 = rd8(m, a5 - (off - 2u));
        d0 = rd8(m, a5 - off);
        d2 = (uint8_t)((uint8_t)~d1 & d0);
        wr8(m, a5 - (off - 1u), d2);
        d0 = (uint8_t)~d0;
        d1 &= d0;
        wr8(m, a5 - (off - 3u), d1);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    r->a[7] += 4u;                              /* 0x00175E rts */
    return 0;
}
