/* ROM 0x0019E8: unpack (D2.w + 1) big-endian 16-bit words from (A2)+ as four
 * 4-bit nibbles each (most-significant nibble first) into bytes at (A1)+. */
#include "bb_auto.h"

int Bb_0019E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2 = r->a[2];
    uint32_t d2 = r->d[2], d3 = r->d[3];

    for (;;) {
        int k;
        uint16_t w = rd16(m, a2);               /* 0x0019E8 move.w (a2)+,d3 */

        a2 += 2u;
        d3 = (d3 & 0xFFFF0000u) | w;
        for (k = 0; k < 4; k++) {               /* 0x0019EA..0x001A06 */
            uint16_t cur = (uint16_t)d3;
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)((cur << 4) | (cur >> 12)); /* rol.w #4,d3 */
            wr8(m, a1, (uint8_t)(d3 & 0x0Fu));  /* move.b d3,(a1) ; andi.b #$f,(a1)+ */
            a1 += 1u;
        }
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x001A0A dbra d2,0x0019E8 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x001A0E rts */
    return 0;
}
