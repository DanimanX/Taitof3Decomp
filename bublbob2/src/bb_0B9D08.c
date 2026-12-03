/* ROM 0x0B9D08: count down to the debris movement state and run its first tick. */
#include "bb_auto.h"

int Bb_0B9D08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t timer = rd8(m, a6 + 0x27u);

    wr8(m, a6 + 0x27u, (uint8_t)(timer - 1u));                 /* 0x0B9D08 */
    if (timer == 0u) {                                        /* 0x0B9D0C */
        wr32(m, r->a[4], 0x000B9D16u);                        /* 0x0B9D10 */
        /* ROM 0x0B9D16: move, bounce on the floor, and retire offscreen debris. */
        uint32_t vy = rd32(m, a6 + 0x28u) + 0x1000u;           /* 0x0B9D16 */
        wr32(m, a6 + 0x28u, vy);
        if ((int16_t)(vy >> 16) > 4) {                        /* 0x0B9D1E-0x0B9D24 */
            wr16(m, a6 + 0x28u, 4u);                          /* 0x0B9D26 */
            vy = 0x00040000u | (uint16_t)vy;
        }
        r->d[0] = rd32(m, a6 + 0x2Cu);                        /* 0x0B9D2C */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]);         /* 0x0B9D30 */
        r->d[0] = vy;                                         /* 0x0B9D34 */
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + vy);          /* 0x0B9D38 */
        uint8_t bounces = rd8(m, a6 + 0x26u);
        if ((int16_t)rd16(m, a6 + 0xAu) > 0xD6 &&              /* 0x0B9D3C-0x0B9D42 */
            (bounces & 0x80u) == 0u) {                         /* 0x0B9D44-0x0B9D48 */
            wr8(m, a6 + 0x26u, (uint8_t)(bounces - 1u));        /* 0x0B9D4A */
            wr32(m, a6 + 0xAu, 0x00D60000u);                   /* 0x0B9D4E */
            wr32(m, a6 + 0x28u, 0u - vy);                      /* 0x0B9D56 */
        }
        int16_t x = (int16_t)rd16(m, a6 + 6u);
        if (x < -16 || x > 0x150 ||                           /* 0x0B9D5A-0x0B9D68 */
            (int16_t)rd16(m, a6 + 0xAu) > 0x12C) {             /* 0x0B9D6A-0x0B9D70 */
            wr8(m, a6 + 0x22u, 0u);                           /* 0x0B9D74 */
            wr32(m, a6, 0u);                                  /* 0x0B9D78 */
        }
    }
    r->a[7] += 4u;                                            /* 0x0B9D0E/0x0B9D72/0x0B9D7A */
    return 0;
}
