/* ROM 0x0DD4B6: move toward (160, 128) and switch animation when within eight pixels on both axes. */
#include "bb_auto.h"

int Bb_0DD4B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t dx = (uint16_t)(rd16(m, obj + 6u) - 0xA0u); /* 0x0DD4B6-0x0DD4BA */
    uint16_t dy;

    if (dx & 0x8000u)                         /* 0x0DD4BE */
        dx = (uint16_t)(0u - dx);             /* 0x0DD4C0 */
    if ((int16_t)dx <= 8) {                    /* 0x0DD4C2-0x0DD4C6 */
        dy = (uint16_t)(rd16(m, obj + 0xAu) - 0x80u); /* 0x0DD4C8-0x0DD4CC */
        if (dy & 0x8000u)                     /* 0x0DD4D0 */
            dy = (uint16_t)(0u - dy);         /* 0x0DD4D2 */
        if ((int16_t)dy <= 8) {                /* 0x0DD4D4-0x0DD4D8 */
            r->d[0] = set_word(r->d[0], dy);
            wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD4DA */
            wr32(m, obj + 0x6Cu, 0u);          /* 0x0DD4DE */
            wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x20u); /* 0x0DD4E2 */
            wr32(m, obj + 0x26u, 0x0DC6A4u);   /* 0x0DD4E8 */
            wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD4F0 */
            wr16(m, obj + 0x2Eu, 0u);          /* 0x0DD4F6 */
            goto done;                          /* 0x0DD4FA */
        }
    }
    r->d[0] = rd32(m, obj + 0x68u);             /* 0x0DD4FC */
    wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[0]); /* 0x0DD500 */
    r->d[0] = rd32(m, obj + 0x6Cu);             /* 0x0DD504 */
    wr32(m, obj + 0xAu, rd32(m, obj + 0xAu) + r->d[0]); /* 0x0DD508 */
done:
    r->a[7] += 4u;                             /* 0x0DD50C */
    return 0;
}
