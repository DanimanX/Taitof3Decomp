/* ROM 0x0431AE: animation step of object SP+4: when the frame timer +0x3C
 * runs out take the next (tile, time) pair from the script *(+0x38) at index
 * +0x3E (tile sign = flip bit 4, tile bit 14 = bit 0), or mark the end (bit 7
 * of +2); bit 1 of byte 0 = bit 0 of +3 xor the flip. Registers restored. */
#include "bb_auto.h"

int Bb_0431AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, r->a[7] + 4u), a0;
    uint16_t d0, d1;
    uint8_t b, x;
    uint32_t sp = r->a[7] - 20u;

    wr32(m, sp, r->d[0]); wr32(m, sp + 4u, r->d[1]); wr32(m, sp + 8u, r->d[2]); /* 0x0431AE movem.l */
    wr32(m, sp + 12u, r->a[0]); wr32(m, sp + 16u, r->a[6]);
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x80u)); /* 0x0431B6 */
    wr16(m, a6 + 0x3Cu, (uint16_t)(rd16(m, a6 + 0x3Cu) - 1u)); /* 0x0431BC subq.w #1 ; bpl */
    if (rd16(m, a6 + 0x3Cu) & 0x8000u) {
        d0 = (uint16_t)(rd16(m, a6 + 0x3Eu) + 1u); /* 0x0431C4 */
        a0 = rd32(m, a6 + 0x38u);              /* 0x0431CA */
        d1 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0431CE */
        if (d1 != 0u) {
            wr16(m, a6 + 0x3Eu, d0);           /* 0x0431D4 */
            b = (uint8_t)(rd8(m, a6) & ~0x10u); /* 0x0431D8 */
            if (d1 & 0x8000u) {                /* 0x0431DC */
                b |= 0x10u;
                d1 = (uint16_t)-d1;
            }
            b &= (uint8_t)~0x01u;              /* 0x0431E6 */
            if (d1 & 0x4000u) {                /* 0x0431EA bclr #14,d1 */
                d1 &= (uint16_t)~0x4000u;
                b |= 0x01u;
            }
            wr8(m, a6, b);
            wr16(m, a6 + 4u, d1);              /* 0x0431F4 */
            wr16(m, a6 + 0x3Cu, rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x0431F8 */
        } else {
            wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x80u)); /* 0x043200 */
            wr16(m, a6 + 0x3Eu, 0xFFFFu);
            wr16(m, a6 + 0x3Cu, 0u);
        }
    }
    x = (uint8_t)(((rd8(m, a6 + 3u) & 1u) != 0u) ^ ((rd8(m, a6) & 0x10u) != 0u)); /* 0x043212-0x043220 */
    wr8(m, a6, (uint8_t)((rd8(m, a6) & ~0x02u) | (x << 1))); /* 0x043222 bfins d0,-3(a6){30:1} */
    r->a[7] += 4u;                             /* 0x043228 movem.l (a7)+ ; rts */
    return 0;
}

