/* ROM 0x0D5466: track changes in the enemy's target direction, then switch
 * animation or enter state 3 while the collision flag is set. */
#include "bb_auto.h"

int Bb_0D5466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t flags = rd8(m, enemy + 0x6Fu);     /* 0x0D5466-0x0D5474 */
    uint16_t timer;
    uint8_t direction;

    if (flags & 2u) {
        timer = (uint16_t)(rd16(m, enemy + 0x70u) - 1u); /* 0x0D54CE */
        wr16(m, enemy + 0x70u, timer);
        if (rd8(m, enemy + 2u) & 0x80u) {    /* 0x0D54D2-0x0D54DA, 0x0D54EA-0x0D54F0 */
            if (timer & 0x8000u) {
                wr8(m, enemy + 0x64u, 3u);    /* 0x0D54F2 */
                wr8(m, enemy + 0x6Fu, (uint8_t)(flags & ~3u)); /* 0x0D54F8-0x0D54FE */
            } else {
                wr32(m, enemy + 0x2Au, 0x000D4EE8u); /* 0x0D54DC */
                wr16(m, enemy + 0x2Eu, 0u);  /* 0x0D54E4-0x0D54E8 */
            }
        }
    } else if (flags & 1u) {
        timer = (uint16_t)(rd16(m, enemy + 0x70u) - 1u); /* 0x0D5496 */
        wr16(m, enemy + 0x70u, timer);
        if (timer & 0x8000u) {                /* 0x0D549A */
            wr16(m, enemy + 0x70u, 0x1Eu);    /* 0x0D549C */
            wr8(m, enemy + 0x6Fu, (uint8_t)(flags & ~1u)); /* 0x0D54A2-0x0D54A8 */
        } else {
            direction = rd8(m, enemy + 0x66u); /* 0x0D54AA */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | direction;
            if (direction != rd8(m, enemy + 0x6Eu)) { /* 0x0D54AE-0x0D54B2 */
                wr8(m, enemy + 0x6Fu, (uint8_t)((flags | 2u) & ~1u)); /* 0x0D54B4-0x0D54BA */
                wr8(m, enemy + 0x6Eu, direction); /* 0x0D54C0 */
                wr16(m, enemy + 0x70u, 0xB4u); /* 0x0D54C6-0x0D54CC */
            }
        }
    } else {
        direction = rd8(m, enemy + 0x66u);   /* 0x0D5476 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | direction;
        if (direction != rd8(m, enemy + 0x6Eu)) { /* 0x0D547A-0x0D547E */
            wr16(m, enemy + 0x70u, 0x1Eu);   /* 0x0D5482 */
            wr8(m, enemy + 0x6Eu, direction); /* 0x0D5488 */
            wr8(m, enemy + 0x6Fu, (uint8_t)(flags | 1u)); /* 0x0D548E-0x0D5494 */
        }
    }
    r->a[7] += 4u;                            /* 0x0D5504 */
    return 0;
}
