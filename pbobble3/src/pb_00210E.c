/* ROM 0x00210E: bit-bang 10-bit serial word from SP+4 out to A5-0x69A and 0x4A0013. */
#include "pb_auto.h"

int Pb_00210E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x069Au;            /* 0x00210E lea -$69a(a5),a0 */
    uint32_t a1 = 0x4A0013u;                    /* 0x002112 lea $4a0013.l,a1 */
    uint16_t d0 = rd16(m, r->a[7] + 4u);        /* 0x002118 move.w $4(a7),d0 */
    uint16_t d1 = 9u;                           /* 0x00211C moveq #$9,d1 */
    uint8_t latch;

    do {                                        /* 0x00211E-0x00213C */
        uint16_t c = d0 & 1u;
        d0 >>= 1;
        latch = rd8(m, a0);
        if (c) {
            latch |= 0x01u;                     /* 0x00212A bset #0,(a0) */
        } else {
            latch &= (uint8_t)~0x01u;           /* 0x002122 bclr #0,(a0) */
        }
        wr8(m, a0, latch);
        wr8(m, a1, latch);                      /* 0x002126/0x00212E move.b (a0),(a1) */
        latch &= (uint8_t)~0x02u;               /* 0x002130 bclr #1,(a0) */
        wr8(m, a0, latch);
        wr8(m, a1, latch);                      /* 0x002134 */
        latch |= 0x02u;                         /* 0x002136 bset #1,(a0) */
        wr8(m, a0, latch);
        wr8(m, a1, latch);                      /* 0x00213A */
    } while (d1-- != 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x002140 rts */
    return 0;
}
