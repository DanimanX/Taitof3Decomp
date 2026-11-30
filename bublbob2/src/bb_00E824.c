/* ROM 0x00E824: sprite animation step of object A6 with the script *(+0x1E)
 * of (tile, time) word pairs: the timer +0x24 counts down; when it runs out
 * the next pair (index +0x22) is taken. A (0, 0) pair marks the end (bit 7
 * of +2) and restarts; (0, n) chains to the script that follows it. */
#include "bb_auto.h"

int Bb_00E824(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = rd32(m, a6 + 0x1Eu);
    uint16_t d0, t;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x80u)); /* 0x00E828 */
    for (;;) {
        t = (uint16_t)(rd16(m, a6 + 0x24u) - 1u);
        wr16(m, a6 + 0x24u, t);                /* 0x00E82E subq.w #1 ; bmi */
        if (!(t & 0x8000u))
            break;
        for (;;) {
            d0 = (uint16_t)(rd16(m, a6 + 0x22u) + 1u); /* 0x00E836-0x00E83A */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u) != 0u) { /* 0x00E83C */
                wr16(m, a6 + 0x22u, d0);       /* 0x00E842 */
                wr16(m, a6 + 0x24u, rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x00E846 */
                break;                         /* 0x00E84C bra 0x00E82E */
            }
            if (rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 4u) == 0u) { /* 0x00E84E */
                wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x80u)); /* 0x00E854 */
            } else {
                a0 = a0 + 4u + (uint32_t)(int32_t)(int16_t)d0 * 4u; /* 0x00E85C */
                wr32(m, a6 + 0x1Eu, a0);       /* 0x00E860 */
            }
            wr16(m, a6 + 0x22u, 0xFFFFu);      /* 0x00E864 ; bra 0x00E836 */
        }
    }
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x00E834 rts */
    return 0;
}
