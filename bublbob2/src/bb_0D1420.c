/* ROM 0x0D1420: toggle bit 2 of (A6) and set A6 position words to A0 + (+0x62, +0x64). */
#include "bb_auto.h"

int Bb_0D1420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint16_t d0;

    wr8(m, a6, rd8(m, a6) ^ 0x04u);            /* 0x0D1420 bchg.b #$2,(a6) */
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D1424-0x0D1428 */
    wr16(m, a6 + 6u, d0);                      /* 0x0D142C */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D1430-0x0D1434 */
    wr16(m, a6 + 0x0Au, d0);                   /* 0x0D1438 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                             /* 0x0D143C rts */
    return 0;
}
