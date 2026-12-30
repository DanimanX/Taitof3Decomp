/* ROM 0x090496: advance foreground/background scroll accumulators at A5+0x2FF6/+0x2FFA and subtract deltas from A5+0x3006/+0x300A. */
#include "pb_auto.h"

int Pb_090496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 + 0x2FFEu);                /* 0x090496 move.l $2ffe(a5), d0 */
    uint32_t d1 = rd32(m, a5 + 0x3002u);                /* 0x09049A move.l $3002(a5), d1 */

    wr32(m, a5 + 0x2FF6u, rd32(m, a5 + 0x2FF6u) + d0);  /* 0x09049E add.l d0, $2ff6(a5) */
    wr32(m, a5 + 0x2FFAu, rd32(m, a5 + 0x2FFAu) + d1);  /* 0x0904A2 add.l d1, $2ffa(a5) */
    wr32(m, a5 + 0x3006u, rd32(m, a5 + 0x3006u) - d0);  /* 0x0904A6 sub.l d0, $3006(a5) */
    wr32(m, a5 + 0x300Au, rd32(m, a5 + 0x300Au) - d1);  /* 0x0904AA sub.l d1, $300a(a5) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x0904AE rts */
    return 0;
}
