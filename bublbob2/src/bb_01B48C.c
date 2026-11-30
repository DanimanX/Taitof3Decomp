/* ROM 0x01B48C: write D3.w+1 pairs (attribute word D0.w, then a word from
 * (A0)+) forward to (A2)+ (one tilemap row, used by 0x01B434). */
#include "bb_auto.h"

int Bb_01B48C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], d3 = r->d[3];

    for (;;) {
        wr16(m, a2, (uint16_t)r->d[0]);         /* 0x01B48C move.w d0,(a2)+ */
        wr16(m, a2 + 2u, rd16(m, a0));          /* 0x01B48E move.w (a0)+,(a2)+ */
        a0 += 2u;
        a2 += 4u;
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u); /* 0x01B490 dbra d3 */
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[2] = a2;
    r->d[3] = d3;
    r->a[7] += 4u;                              /* 0x01B494 rts */
    return 0;
}
