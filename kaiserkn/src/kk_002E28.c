/* ROM 0x002E28: rotate task: move D3.w + 1 longs one place up from A4 + 2 * D3.w + 2, then store D0 in the first one (queued by 0x002D6C). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_002E28(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] += (uint32_t)(int16_t)r->d[3] * 2u + 2u;                 /* 0x002E28 lea.l $2(a4, d3.w*2), a4 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                   /* 0x002E2C move.w (a4), d1 */
    do {
        r->a[4] -= 4u;                                               /* 0x002E2E move.l -(a4), $4(a4) */
        wr32(m, r->a[4] + 4u, rd32(m, r->a[4]));
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));       /* 0x002E32 dbra d3, $2e2e */
    } while ((uint16_t)r->d[3] != 0xFFFFu);
    wr32(m, r->a[4], r->d[0]);                                       /* 0x002E36 move.l d0, (a4) */
    return rts(m, r);                                                /* 0x002E38 rts */
}
