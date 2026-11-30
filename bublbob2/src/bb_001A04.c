/* ROM 0x001A04: tail of the nibble unpacker 0x0019E8 (entered with the last
 * nibble of D3 ready): store it as (A1)+ = D3 & 0xF, then for D2.w more
 * words at (A2)+ store their four nibbles high first. */
#include "bb_auto.h"

int Bb_001A04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2 = r->a[2];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    int k;

    wr8(m, a1, (uint8_t)d3);                    /* 0x001A04 move.b d3,(a1) */
    wr8(m, a1, (uint8_t)(rd8(m, a1) & 0x0Fu));  /* 0x001A06 andi.b #$f,(a1)+ */
    a1 += 1u;
    for (;;) {
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x001A0A dbra d2,0x0019E8 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a2);  /* 0x0019E8 move.w (a2)+,d3 */
        a2 += 2u;
        for (k = 0; k < 4; k++) {
            uint16_t w = (uint16_t)d3;
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)((w << 4) | (w >> 12)); /* rol.w #4,d3 */
            wr8(m, a1, (uint8_t)d3);            /* move.b d3,(a1) */
            wr8(m, a1, (uint8_t)(rd8(m, a1) & 0x0Fu)); /* andi.b #$f,(a1)+ */
            a1 += 1u;
        }
    }
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x001A0E rts */
    return 0;
}
