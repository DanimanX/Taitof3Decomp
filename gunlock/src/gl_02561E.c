/* ROM 0x02561E: recompute the scroll-table entry index from the cursor at
 * A5-0x3CF4 (distance from 0x404310 / 32, minus one) into A5-0x3CF8. */
#include "gl_auto.h"

int Gl_02561E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    d0 = rd32(m, a5 - 0x3CF4u);                     /* 0x02561E move.l -$3cf4(a5),d0 */
    d0 -= 0x00404310u;                              /* 0x025622 subi.l #$404310,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);              /* 0x025628 asr.l #$5,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x02562A subq.w #$1,d0 */
    r->d[0] = d0;
    wr16(m, a5 - 0x3CF8u, (uint16_t)d0);            /* 0x02562C move.w d0,-$3cf8(a5) */
    r->a[7] += 4u;                                  /* 0x025630 rts */
    return 0;
}
