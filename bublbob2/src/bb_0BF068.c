/* ROM 0x0BF068: count active projectiles and arm another shot when the timer expires. */
#include "bb_auto.h"

int Bb_0BF068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], enemy = r->a[6];
    uint32_t effect = a5 - 0x60B8u;                      /* 0x0BF076 */
    uint16_t round = rd16(m, a5 + 0x6D3Cu);             /* 0x0BF06A */
    uint16_t limit = rd16(m, 0x0BF0C8u + 2u * (uint32_t)(int32_t)(int16_t)round); /* 0x0BF06E */
    r->d[0] = 0u;                                       /* 0x0BF068 */
    r->d[2] = set_word(r->d[2], limit);                 /* 0x0BF06A–0x0BF06E */

    uint16_t counter = 0x3Fu;                           /* 0x0BF07A */
    do {
        if ((rd8(m, effect) & 0x80u) && rd16(m, effect + 0x18u) == 0x2626u) { /* 0x0BF07E–0x0BF08A */
            ++r->d[0];                                  /* 0x0BF08C */
            if ((int16_t)r->d[0] > (int16_t)limit) {     /* 0x0BF08E–0x0BF090 */
                r->a[1] = effect;
                r->d[1] = set_word(r->d[1], counter);
                goto done;
            }
        }
        effect += 0x40u;                                /* 0x0BF092 */
    } while (counter-- != 0u);                          /* 0x0BF096 */
    r->a[1] = effect;
    r->d[1] = set_word(r->d[1], counter);

    uint16_t timer = (uint16_t)(rd16(m, enemy + 0x60u) - 1u);
    wr16(m, enemy + 0x60u, timer);                       /* 0x0BF09A */
    if (timer & 0x8000u) {                               /* 0x0BF09E */
        timer = (uint16_t)(rd16(m, enemy + 0x78u) << 2);  /* 0x0BF0A0–0x0BF0A6 */
        uint16_t adjustment = (uint16_t)(round << 2);   /* 0x0BF0AA–0x0BF0AE */
        r->d[1] = set_word(r->d[1], adjustment);
        wr16(m, enemy + 0x60u, (uint16_t)(timer + adjustment)); /* 0x0BF0B0 */
        wr32(m, enemy + 0x2Au, 0x0BEE80u);               /* 0x0BF0B4 */
        wr16(m, enemy + 0x2Eu, 0u);                      /* 0x0BF0BC */
        wr8(m, enemy + 0x63u, 1u);                       /* 0x0BF0C0 */
    }

done:
    r->a[7] += 4u;                                      /* 0x0BF0C6 */
    return 0;
}
