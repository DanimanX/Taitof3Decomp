/* ROM 0x028CA8: compute camera scroll deltas and reset Z/scale state */
#include "gl_auto.h"

int Gl_028CA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    /* 0x028CA8 move.l -$2968(a5),d0 ; sub.l -$2948(a5),d0 ; move.l d0,-$2958(a5) */
    d0 = rd32(m, r->a[5] - 0x2968u) - rd32(m, r->a[5] - 0x2948u);
    wr32(m, r->a[5] - 0x2958u, d0);

    /* 0x028CB4 move.l -$2964(a5),d0 ; sub.l -$2944(a5),d0 ; move.l d0,-$2954(a5) */
    d0 = rd32(m, r->a[5] - 0x2964u) - rd32(m, r->a[5] - 0x2944u);
    wr32(m, r->a[5] - 0x2954u, d0);

    /* 0x028CC0 neg.l d0 ; move.l d0,-$294c(a5) */
    d0 = (uint32_t)(-(int32_t)d0);
    wr32(m, r->a[5] - 0x294Cu, d0);

    /* 0x028CC6 clr.l -$2960(a5) */
    wr32(m, r->a[5] - 0x2960u, 0u);

    /* 0x028CCA move.l -$2960(a5),d0 ; asr.l #$8,d0 ; subi.w #$100,d0 ; move.w d0,-$295c(a5) */
    d0 = (uint32_t)((int32_t)rd32(m, r->a[5] - 0x2960u) >> 8);
    d0 = set_word(d0, (uint16_t)(d0 - 0x100u));
    r->d[0] = d0;
    wr16(m, r->a[5] - 0x295Cu, (uint16_t)d0);

    /* 0x028CD8 rts */
    r->a[7] += 4u;
    return 0;
}
