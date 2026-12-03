/* ROM 0x0B9D16: step bouncing projectile (object A6): apply gravity (+0x28 += 0x1000,
 * high word clamped to 4), integrate position (+6/+0xA), bounce off floor y > 0xD6
 * while +0x26 >= 0 (decrementing bounce count), and deactivate when off-screen. */
#include "bb_auto.h"

int Bb_0B9D16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t vy = rd32(m, a6 + 0x28u) + 0x1000u;     /* 0x0B9D16 */
    uint32_t vx;

    wr32(m, a6 + 0x28u, vy);
    if ((int16_t)(uint16_t)(vy >> 16) > 4) {        /* 0x0B9D1E-0x0B9D24 */
        wr16(m, a6 + 0x28u, 4u);                    /* 0x0B9D26 */
    }
    vx = rd32(m, a6 + 0x2Cu);                       /* 0x0B9D2C */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);        /* 0x0B9D30 */
    vy = rd32(m, a6 + 0x28u);                       /* 0x0B9D34 */
    r->d[0] = vy;
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy);  /* 0x0B9D38 */

    if ((int16_t)rd16(m, a6 + 0x0Au) > 0x00D6) {    /* 0x0B9D3C-0x0B9D42 */
        uint8_t bounces = rd8(m, a6 + 0x26u);
        if (!(bounces & 0x80u)) {                   /* 0x0B9D44-0x0B9D48 */
            wr8(m, a6 + 0x26u, (uint8_t)(bounces - 1u)); /* 0x0B9D4A */
            wr32(m, a6 + 0x0Au, 0x00D60000u);       /* 0x0B9D4E */
            wr32(m, a6 + 0x28u, (uint32_t)(-(int32_t)rd32(m, a6 + 0x28u))); /* 0x0B9D56 */
        }
    }

    if ((int16_t)rd16(m, a6 + 6u) < -0x10 ||        /* 0x0B9D5A-0x0B9D60 */
        (int16_t)rd16(m, a6 + 6u) > 0x150 ||        /* 0x0B9D62-0x0B9D68 */
        (int16_t)rd16(m, a6 + 0x0Au) > 0x12C) {     /* 0x0B9D6A-0x0B9D70 */
        wr8(m, a6 + 0x22u, 0u);                     /* 0x0B9D74 */
        wr32(m, a6, 0u);                            /* 0x0B9D78 */
    }
    r->a[7] += 4u;                                  /* 0x0B9D72 / 0x0B9D7A rts */
    return 0;
}
