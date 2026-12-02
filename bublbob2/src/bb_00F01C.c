/* ROM 0x00F01C: play-time counters: A5+0x164 / A5+0x168 count the frames
 * each player is in play (state 2). */
#include "bb_auto.h"

int Bb_00F01C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x3280u) == 2u)            /* 0x00F01C */
        wr32(m, a5 + 0x164u, rd32(m, a5 + 0x164u) + 1u); /* 0x00F024 */
    if (rd8(m, a5 - 0x327Fu) == 2u)            /* 0x00F028 */
        wr32(m, a5 + 0x168u, rd32(m, a5 + 0x168u) + 1u); /* 0x00F030 */
    r->a[7] += 4u;                             /* 0x00F034 rts */
    return 0;
}
