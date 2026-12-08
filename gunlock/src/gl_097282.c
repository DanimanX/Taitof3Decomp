/* ROM 0x097282: subtract 1/64 of the counters at $18(A4)/$1C(A4) from themselves
 * and add the same amounts into the accumulators at $8(A4)/$C(A4) (fixed-point
 * fractional carry-over of two per-frame counters). */
#include "gl_auto.h"

int Gl_097282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int32_t d0, d1;

    /* 0x097282 move.l $18(a4),d0 */
    d0 = (int32_t)rd32(m, a4 + 0x18u);
    /* 0x097286 move.l d0,d1 */
    d1 = d0;
    /* 0x097288 asr.l #$6,d1 */
    d1 >>= 6;
    /* 0x09728A sub.l d1,d0 */
    d0 = (uint32_t)(d0 - d1);
    /* 0x09728C move.l d0,$18(a4) */
    wr32(m, a4 + 0x18u, (uint32_t)d0);
    /* 0x097290 add.l d0,$8(a4) */
    wr32(m, a4 + 0x08u, (uint32_t)((int32_t)rd32(m, a4 + 0x08u) + d0));

    /* 0x097294 move.l $1c(a4),d0 */
    d0 = (int32_t)rd32(m, a4 + 0x1Cu);
    /* 0x097298 move.l d0,d1 */
    d1 = d0;
    /* 0x09729A asr.l #$5,d1 */
    d1 >>= 5;
    /* 0x09729C sub.l d1,d0 */
    d0 = (uint32_t)(d0 - d1);
    /* 0x09729E move.l d0,$1c(a4) */
    wr32(m, a4 + 0x1Cu, (uint32_t)d0);
    /* 0x0972A2 add.l d0,$c(a4) */
    wr32(m, a4 + 0x0Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x0Cu) + d0));

    /* 0x0972A6 rts */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->a[7] = sp + 4u;
    return 0;
}
