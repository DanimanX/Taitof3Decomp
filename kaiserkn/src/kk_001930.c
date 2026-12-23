/* ROM 0x001930: set bits 0 and 1 of the coin/lock-out ports 0x4A0004 and 0x4A0014 (0x001942 clears them). Nothing known calls it. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_001930(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x4A0004u, (uint8_t)(rd8(m, 0x4A0004u) | 3u));            /* 0x001930 ori.b #$3, $4a0004.l */
    wr8(m, 0x4A0014u, (uint8_t)(rd8(m, 0x4A0014u) | 3u));            /* 0x001938 ori.b #$3, $4a0014.l */
    return rts(m, r);                                                /* 0x001940 rts */
}
