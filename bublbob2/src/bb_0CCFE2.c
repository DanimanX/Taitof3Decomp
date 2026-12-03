/* ROM 0x0CCFE2: boss common damage/palette/death check; selects palette
 * 0xAE/0xAA from HP vs A5+0x6EF0, blinks +0 bit 2 while +0x72 > 0, processes
 * hit flag +3 bit 4 (decrementing HP +0x60 and A5+0x6F0C unless +0x76 bit 1),
 * and switches *(A4) to death state 0xCC776 when HP <= 0. */
#include "bb_auto.h"

int Bb_0CCFE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t thresh = rd16(m, a5 + 0x6EF0u);   /* 0x0CCFE2 */
    uint8_t blink;

    r->d[0] = set_word(r->d[0], thresh);
    if ((int16_t)thresh > (int16_t)rd16(m, a6 + 0x60u)) /* 0x0CCFE6-0x0CCFEA ble */
        wr8(m, a6 + 0x0Eu, 0xAEu);             /* 0x0CCFEC */
    else
        wr8(m, a6 + 0x0Eu, 0xAAu);             /* 0x0CCFF4 */

    blink = rd8(m, a6 + 0x72u);                /* 0x0CCFFA */
    if (blink != 0u) {                         /* 0x0CCFFE beq */
        wr8(m, a6 + 0x72u, (uint8_t)(blink - 1u)); /* 0x0CD000 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x04u)); /* 0x0CD004 */
    } else {
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u)); /* 0x0CD00A */
    }

    if (rd8(m, a6 + 3u) & 0x10u) {             /* 0x0CD00E-0x0CD014 */
        if (!(rd8(m, a6 + 0x76u) & 0x02u)) {   /* 0x0CD016-0x0CD01C */
            wr16(m, a6 + 0x60u, (uint16_t)(rd16(m, a6 + 0x60u) - 1u)); /* 0x0CD01E */
            wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u)); /* 0x0CD022 */
        }
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u)); /* 0x0CD026 */
        if (rd8(m, a6 + 0x72u) == 0u)          /* 0x0CD02C-0x0CD030 */
            wr8(m, a6 + 0x0Eu, 0x78u);         /* 0x0CD032 */
        wr8(m, a6 + 0x72u, 4u);                /* 0x0CD038 */
    }

    if ((int16_t)rd16(m, a6 + 0x60u) <= 0) {   /* 0x0CD03E-0x0CD044 */
        wr32(m, a4, 0x000CC776u);              /* 0x0CD046 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x20u)); /* 0x0CD04C */
        wr32(m, a6 + 0x26u, 0x000CC31Cu);      /* 0x0CD052 */
        wr32(m, a6 + 0x2Au, 0x000CC31Cu);      /* 0x0CD05A */
        wr16(m, a6 + 0x2Eu, 0u);               /* 0x0CD062 */
        wr8(m, a6 + 0x70u, 0u);                /* 0x0CD066 */
        wr8(m, a6 + 0x0Eu, 0u);                /* 0x0CD06A */
    }
    r->a[7] += 4u;                             /* 0x0CD06E rts */
    return 0;
}
