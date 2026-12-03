/* ROM 0x0CEA10: subtract half the signed vertical speed in D5 from the boss Y coordinate. */
#include "bb_auto.h"

int Bb_0CEA10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t y = r->a[6] + 0x0Au;

    r->d[0] = r->d[5];                               /* 0x0CEA10 move.l */
    r->d[0] = (r->d[0] >> 1) | (r->d[0] & 0x80000000u); /* 0x0CEA12 asr.l */
    wr32(m, y, rd32(m, y) - r->d[0]);                /* 0x0CEA14 sub.l */
    r->a[7] += 4u;                                    /* 0x0CEA18 rts */
    return 0;
}
