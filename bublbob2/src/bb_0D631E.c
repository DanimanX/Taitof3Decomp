/* ROM 0x0D631E: compare the enemy's height with its target's height. */
#include "bb_auto.h"

int Bb_0D631E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint32_t target = rd32(m, object + 0x7Cu); /* 0x0D631E */
    uint16_t dy = (uint16_t)(rd16(m, target + 0xAu) - rd16(m, object + 0xAu)); /* 0x0D6322-0x0D6326 */
    r->a[0] = target;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
    if (dy == 0u) { /* 0x0D632A */
        wr8(m, object + 0x6Fu, 1u); /* 0x0D633C */
    } else {
        wr8(m, object + 0x6Fu, 0u); /* 0x0D632C */
        wr8(m, object + 0x6Cu, 0u); /* 0x0D6332 */
        wr8(m, object + 0x66u, 0u); /* 0x0D6336 */
    }
    r->a[7] += 4u; /* 0x0D6342 */
    return 0;
}
