/* ROM 0x000DA6: upload playfield and text scroll registers to 0x660000 from A5 scroll state and ROM base offsets (0x000D76 normal / 0x000D8A flipped). */
#include "gl_auto.h"

int Gl_000DA6(const f3mem_t *m, f3regs_t *r)
{
    static const int32_t layer_x_off[4] = { -0x7F54, -0x7F4C, -0x7F44, -0x7F3C };
    static const int32_t layer_y_off[4] = { -0x7F58, -0x7F50, -0x7F48, -0x7F40 };
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00660000u;                 /* 0x000DA6 lea.l $660000.l, a0 */
    int flip = rd8(m, a5 - 0x5D51u) != 0u;     /* 0x000DAC tst.b -$5d51(a5) */
    uint32_t a1 = flip ? 0x00000D8Au : 0x00000D76u; /* 0x000E3C; 0x000DB4 (no capture reaches it yet, not counted) */
    uint32_t d0;
    uint16_t w;
    int i;

    w = (uint16_t)((uint16_t)(-rd16(m, a5 - 0x7F36u)) + rd16(m, a1)); /* 0x000E40..0x000E46 */
    a1 += 2u;
    wr16(m, a0 + 0x18u, w);                    /* 0x000E48 */

    w = (uint16_t)((uint16_t)(-rd16(m, a5 - 0x7F38u)) + rd16(m, a1)); /* 0x000E4C..0x000E52 */
    a1 += 2u;
    wr16(m, a0 + 0x1Au, w);                    /* 0x000E54 */

    r->d[4] = 0x0000000Au;                     /* 0x000E58 moveq #$a, d4 */
    r->d[5] = 0x00000009u;                     /* 0x000E5A moveq #$9, d5 */

    d0 = 0u;
    for (i = 0; i < 4; i++) {
        d0 = rd32(m, (uint32_t)((int32_t)a5 + layer_x_off[i])); /* 0x000E5C.. */
        if (flip) d0 = (uint32_t)(-(int32_t)d0); /* neg.l d0 (unflipped 0x000DD4 path: no capture reaches it yet, not counted) */
        d0 ^= 0x0000FFFFu;                     /* not.w d0 */
        d0 >>= 10;                             /* lsr.l d4, d0 */
        w = (uint16_t)((uint16_t)d0 + rd16(m, a1)); /* add.w (a1)+, d0 */
        a1 += 2u;
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a0 + (uint32_t)(i * 2), w);

        d0 = rd32(m, (uint32_t)((int32_t)a5 + layer_y_off[i]));
        if (flip) d0 = (uint32_t)(-(int32_t)d0); /* neg.l d0 */
        d0 >>= 9;                              /* lsr.l d5, d0 */
        w = (uint16_t)((uint16_t)d0 + rd16(m, a1)); /* add.w (a1)+, d0 */
        a1 += 2u;
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a0 + 8u + (uint32_t)(i * 2), w);
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x000ED2 rts */
    return 0;
}
