/* ROM 0x0C74DC: move along one axis at a time, steer toward the target at
 * each turn, and enter the ending animation when the owner or timer runs out. */
#include "bb_auto.h"

int Bb_0C74DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7];

    push_movem(m, r, 0x0303u); /* 0x0C74DC */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C74E0 */
    uint32_t parent = rd32(m, effect + 0x30u); /* 0x0C74E6 */
    uint32_t target = rd32(m, parent + 0x7Cu); /* 0x0C74EA */
    r->a[1] = parent;
    r->a[0] = target;

    uint32_t velocity = rd32(m, effect + 0x2Cu); /* 0x0C74EE */
    uint8_t axis = rd8(m, effect + 0x26u); /* 0x0C74F2 */
    uint32_t offset = axis ? 0xAu : 6u;
    uint32_t position = rd32(m, effect + offset);
    r->d[0] = velocity;
    if (rd8(m, effect + 0x23u)) /* 0x0C74F8–0x0C74FC, 0x0C750A–0x0C750E */
        wr32(m, effect + offset, position - velocity); /* 0x0C7504, 0x0C7516 */
    else
        wr32(m, effect + offset, position + velocity); /* 0x0C74FE, 0x0C7510 */

    uint16_t timer = (uint16_t)(rd16(m, effect + 0x24u) - 1u); /* 0x0C751A */
    wr16(m, effect + 0x24u, timer);
    if (timer & 0x8000u) { /* 0x0C751E */
        wr16(m, effect + 0x24u, 0x78u); /* 0x0C7520 */
        axis ^= 1u;
        wr8(m, effect + 0x26u, axis); /* 0x0C7526 */
        wr16(m, effect + 0x28u, rd16(m, effect + 0x28u) + 1u); /* 0x0C752C */
        offset = axis ? 0xAu : 6u; /* 0x0C7530–0x0C7534 */
        uint16_t delta = (uint16_t)(rd16(m, target + offset) - rd16(m, effect + offset)); /* 0x0C7536–0x0C753A, 0x0C754E–0x0C7552 */
        wr8(m, effect + 0x23u, (delta >> 15)); /* 0x0C753E–0x0C754C, 0x0C7556–0x0C755E */
    }

    if (!rd8(m, effect + 0x27u) && (rd8(m, effect + 2u) & 0x80u)) { /* 0x0C7564–0x0C7570 */
        wr8(m, effect + 0x27u, 1u); /* 0x0C7572 */
        wr32(m, effect + 0x38u, 0x0C3558u); /* 0x0C7578 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7580 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C7586 */
    }

    uint16_t limit = rd8(m, target + 0xEu) == 0x98u ? 2u : 3u; /* 0x0C758A–0x0C7596 */
    r->d[0] = set_word(r->d[0], limit);
    if ((int16_t)rd16(m, effect + 0x28u) > (int16_t)limit ||
        rd16(m, parent + 0x3Eu) == 0u) { /* 0x0C759A–0x0C75A6 */
        wr32(m, r->a[4], 0x0C75EAu); /* 0x0C75A8 */
        wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C75AE */
        wr8(m, effect + 0xEu, 0u); /* 0x0C75B4 */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) - 0x10u); /* 0x0C75B8 */
        wr32(m, effect + 0x38u, 0x0C3568u); /* 0x0C75BE */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C75C6 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C75CC */
    } else {
        wr8(m, effect + 0xEu, rd8(m, parent + 0xEu)); /* 0x0C75D2 */
    }
    push_long(m, r, effect); /* 0x0C75D8 */
    push_long(m, r, 0x0C75E0u); /* 0x0C75DA */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C75E0 */
    r->d[0] = rd32(m, sp - 16u); /* 0x0C75E4 */
    r->d[1] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u; /* 0x0C75E8 */
    return 0;
}
