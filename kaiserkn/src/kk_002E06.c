/* ROM 0x002E06: rotate (D3.w + 2) longs at (A4) right by one position (last moves to index 0). */
#include "kk_auto.h"

int Kk_002E06(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3w = (uint16_t)r->d[3];
    uint32_t a4 = (uint32_t)((int32_t)r->a[4] + 4 + (int32_t)(int16_t)d3w * 4); /* 0x002E06 lea.l $4(a4,d3.w*4),a4 */
    uint32_t d1 = rd32(m, a4);                                     /* 0x002E0A move.l (a4),d1 */

    do {
        a4 -= 4u;                                                  /* 0x002E0C move.l -(a4),$4(a4) */
        wr32(m, a4 + 4u, rd32(m, a4));
    } while (d3w-- != 0u);                                         /* 0x002E10 dbra d3,$2e0c */

    wr32(m, a4, d1);                                               /* 0x002E14 move.l d1,(a4) */
    r->d[1] = d1;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x002E16 rts */
    return 0;
}
