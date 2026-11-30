/* ROM 0x01B496: mirrored row: write D3.w+1 pairs backwards to -(A2):
 * a word from (A0)+, then the attribute word D0.w (used by 0x01B434 for
 * flipped tilemaps). */
#include "bb_auto.h"

int Bb_01B496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], d3 = r->d[3];

    for (;;) {
        a2 -= 2u;                               /* 0x01B496 move.w (a0)+,-(a2) */
        wr16(m, a2, rd16(m, a0));
        a0 += 2u;
        a2 -= 2u;                               /* 0x01B498 move.w d0,-(a2) */
        wr16(m, a2, (uint16_t)r->d[0]);
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u); /* 0x01B49A dbra d3 */
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[2] = a2;
    r->d[3] = d3;
    r->a[7] += 4u;                              /* 0x01B49E rts */
    return 0;
}
