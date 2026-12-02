/* ROM 0x0C53FC: move a curved effect and reverse its turn at a wall. */
#include "bb_auto.h"

int Bb_0C53FC(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x103u); /* 0x0C53FC */
    wr16(m, r->a[6] + 0x16u, 0x5u); /* 0x0C5400 */
    if (rd8(m, r->a[6] + 0x26u) != 0u) /* 0x0C5406-0x0C540A */
        goto turn_clockwise;
    wr8(m, r->a[6] + 0x23u, rd8(m, r->a[6] + 0x23u) - 0x1u); /* 0x0C540C */
    goto move_effect; /* 0x0C5410 */

turn_clockwise:
    wr8(m, r->a[6] + 0x23u, rd8(m, r->a[6] + 0x23u) + 0x1u); /* 0x0C5412 */

move_effect:
    r->d[0] = 0x0u; /* 0x0C5416 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[6] + 0x23u)); /* 0x0C5418 */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C541C */
    push_word(m, r, 0x40u); /* 0x0C541E */
    push_long(m, r, 0x0u); /* 0x0C5422 */
    push_long(m, r, 0x0u); /* 0x0C5428 */
    push_long(m, r, 0x0C5434u); /* 0x0C542E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 0x4u); /* 0x0C5434 */
    r->d[1] = rd32(m, r->a[7]); /* 0x0C5438 */
    r->a[7] += 0xCu; /* 0x0C543A */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[6] + 0x6u) + r->d[0]); /* 0x0C543E */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[6] + 0xAu) + r->d[1]); /* 0x0C5442 */
    r->d[0] = 0x0u; /* 0x0C5446 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[6] + 0x23u)); /* 0x0C5448 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x40u); /* 0x0C544C */
    if ((int8_t)r->d[0] >= 0) /* 0x0C5450 */
        goto check_left_wall;
    if ((rd8(m, r->a[6] + 0x1u) & 0x4u) == 0u) /* 0x0C5452-0x0C5458 */
        goto check_angle;
    goto reverse_turn; /* 0x0C545A */

check_left_wall:
    if ((rd8(m, r->a[6] + 0x1u) & 0x8u) == 0u) /* 0x0C545C-0x0C5462 */
        goto check_angle;

reverse_turn:
    wr8(m, r->a[6] + 0x26u, rd8(m, r->a[6] + 0x26u) ^ 0x1u); /* 0x0C5464 */
    wr8(m, r->a[6] + 0x23u, rd8(m, r->a[6] + 0x23u) + 0x80u); /* 0x0C546A */

check_angle:
    if (rd8(m, r->a[6] + 0x23u) != 0xC0u) /* 0x0C5470-0x0C5476 */
        goto animate;
    wr32(m, r->a[4], 0xC5490u); /* 0x0C5478 */

animate:
    push_long(m, r, r->a[6]); /* 0x0C547E */
    push_long(m, r, 0x0C5486u); /* 0x0C5480 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5486 */
    r->d[0] = rd32(m, r->a[7]); /* 0x0C548A */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C548A */
    r->a[0] = rd32(m, r->a[7] + 0x8u); /* 0x0C548A */
    r->a[7] += 12u; /* 0x0C548A */
    r->a[7] += 4u; /* 0x0C548E */
    return 0;
}
