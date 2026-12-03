/* ROM 0x0A78B6: cycle the enemy variant counter A5+0x6A45 (0..3) and store 9..12 into A6+0x61. */
#include "bb_auto.h"

int Bb_0A78B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t v = (uint8_t)((rd8(m, a5 + 0x6A45u) + 1u) & 3u); /* 0x0A78B6-0x0A78BA */

    wr8(m, a5 + 0x6A45u, v);                       /* 0x0A78BA */
    wr8(m, a6 + 0x61u, (uint8_t)(v + 9u));         /* 0x0A78C0-0x0A78C6 */
    r->a[7] += 4u;                                 /* 0x0A78CC rts */
    return 0;
}
