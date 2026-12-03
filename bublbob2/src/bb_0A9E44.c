/* ROM 0x0A9E44: spawn a bonus sparkle via 0x0AFC24 at item A4's (x, y) with value
 * *(0x0A9EB4 + d3*2), then set its sprite *(a2 + d2*4) and player palette
 * from 0x0A9EA4 + player d1's +0x6E/+0x66 sum. Modifies d5, a1, a3. */
#include "bb_auto.h"

int Bb_0A9E44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4], a2 = r->a[2];
    int16_t d3 = (int16_t)(uint16_t)r->d[3], d2 = (int16_t)(uint16_t)r->d[2];
    uint16_t d5 = rd16(m, 0x000A9EB4u + (int32_t)d3 * 2); /* 0x0A9E44 */

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->a[7] -= 2u; wr16(m, r->a[7], d5);                  /* 0x0A9E4A */
    r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a4 + 6u));    /* 0x0A9E4C */
    r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a4 + 0x0Au)); /* 0x0A9E50 */
    push_long(m, r, 0x000A9E5Au);                         /* 0x0A9E54 jsr 0x0AFC24 */
    Bb_0AFC24(m, r);
    r->a[7] += 6u;                                        /* 0x0A9E5A */
    if (!(r->sr & 1u)) {                                  /* 0x0A9E5E bcs $a9e80 */
        uint32_t a3 = r->a[3], p_off = ((uint32_t)(uint16_t)r->d[1]) << 7;
        uint32_t a1 = a5 - 0x36B8u + p_off;               /* 0x0A9E66-0x0A9E70 */
        uint16_t pal = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9E72-0x0A9E76 */

        wr16(m, a3 + 4u, rd16(m, a2 + (int32_t)d2 * 4));  /* 0x0A9E60 */
        r->a[1] = a1;
        r->d[5] = (p_off & 0xFFFF0000u) | pal;
        wr8(m, a3 + 0x0Eu, rd8(m, 0x000A9EA4u + (int32_t)(int16_t)pal)); /* 0x0A9E7A */
    }
    r->a[7] += 4u;                                        /* 0x0A9E80 rts */
    return 0;
}
