/* ROM 0x0DDFBE: advance the enemy phase when it crosses the threshold. */
#include "bb_auto.h"

int Bb_0DDFBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], globals = r->a[5];
    uint16_t value = rd16(m, enemy + 0x60u);     /* 0x0DDFBE */
    uint16_t threshold = rd16(m, globals + 0x6F3Au);

    r->d[0] = set_word(r->d[0], value);           /* 0x0DDFBE */
    if ((int16_t)value < (int16_t)threshold) {  /* 0x0DDFC2-0x0DDFC6 */
        uint8_t phase = rd8(m, enemy + 0x70u);
        if ((int8_t)phase < 5) {                 /* 0x0DDFC8-0x0DDFCE */
            uint16_t step = rd16(m, globals + 0x6EF2u); /* 0x0DDFD0 */
            r->d[0] = set_word(r->d[0], step);
            wr16(m, globals + 0x6F3Au, threshold - step); /* 0x0DDFD4 */
            wr8(m, enemy + 0x70u, phase + 1u);   /* 0x0DDFD8 */
            wr8(m, enemy + 0x73u, 0u);           /* 0x0DDFDC */
            wr8(m, enemy + 0x74u, 0u);           /* 0x0DDFE0 */
            wr8(m, enemy + 0x76u, rd8(m, enemy + 0x76u) & ~0x40u); /* 0x0DDFE4 */
            wr16(m, enemy + 0x64u, 0x40u);      /* 0x0DDFEA */
        }
    }
    r->a[7] += 4u;                              /* 0x0DDFF0 */
    return 0;
}
