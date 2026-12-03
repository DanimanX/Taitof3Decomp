/* ROM 0x0D38F4: move in the current direction, doubling speed in state 1. */
#include "bb_auto.h"

int Bb_0D38F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t state = rd8(m, a6 + 0x63u);                  /* 0x0D38F4-0x0D3902 */

    if (state == 1u)                                    /* 0x0D3916-0x0D391C */
        r->d[5] <<= 1;                                  /* 0x0D391E */
    if (state <= 2u) {
        uint32_t x = rd32(m, a6 + 6u);
        if (rd8(m, a6 + 0x62u) == 0u)                   /* 0x0D3904 / 0x0D3920 */
            x += r->d[5];                               /* 0x0D390A / 0x0D3926 */
        else
            x -= r->d[5];                               /* 0x0D3910 / 0x0D392C */
        wr32(m, a6 + 6u, x);
    }
    r->a[7] += 4u;                                      /* 0x0D390E / 0x0D3914 / 0x0D392A / 0x0D3930 / 0x0D3932 */
    return 0;
}
