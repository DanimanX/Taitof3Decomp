/* ROM 0x0C4990: flicker and move a fragment while advancing its
 * animation, and release the slot when its timer expires. */
#include "bb_auto.h"

int Bb_0C4990(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    uint16_t timer;

    wr8(m, effect, rd8(m, effect) ^ 4u);       /* 0x0C4990 */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C4994 */
    timer = (uint16_t)(rd16(m, effect + 0x24u) - 1u); /* 0x0C499A */
    wr16(m, effect + 0x24u, timer);
    if (timer & 0x8000u)                      /* 0x0C499E */
        wr32(m, effect, 0u);                   /* 0x0C49A0 */
    r->d[0] = rd32(m, effect + 0x2Cu);         /* 0x0C49A2 */
    wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C49A6 */
    r->d[0] = rd32(m, effect + 0x28u);         /* 0x0C49AA */
    wr32(m, effect + 10u, rd32(m, effect + 10u) + r->d[0]); /* 0x0C49AE */
    push_long(m, r, effect);                    /* 0x0C49B2 */
    push_long(m, r, 0x0C49BAu);                 /* 0x0C49B4 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C49BA */
    r->a[7] += 4u;                             /* 0x0C49BE rts */
    return 0;
}
