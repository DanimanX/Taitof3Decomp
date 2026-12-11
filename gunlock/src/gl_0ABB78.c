/* ROM 0x0ABB78: compute scaled scroll/offset delta (D0, D1) from byte 0x4000D2 and direction flag A5-0x5D51. */
#include "gl_auto.h"

int Gl_0ABB78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b = rd8(m, 0x004000D2u);
    uint32_t d0 = 0u;
    uint32_t d1 = 0x000000FEu;
    int32_t s1;

    if (rd8(m, a5 - 0x5D51u) == 0u) {               /* 0x0ABB7A..0x0ABB7E */
        /* 0x0ABB82..0x0ABBAE (no capture reaches it yet, not counted) */
        d1 = (d1 & 0xFFFFFF00u) | (uint32_t)(b & 0xFEu);
        s1 = (int32_t)(int16_t)(uint16_t)d1 * 0x0071;
        d1 = (uint32_t)s1;
        if ((b & 1u) != 0u)
            d1 += 0x00000100u;
        d0 = (uint32_t)b;
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 0x00D3);
    } else {
        d1 = (d1 & 0xFFFFFF00u) | (uint32_t)(b & 0xFEu); /* 0x0ABBB4..0x0ABBBA */
        s1 = (int32_t)(int16_t)(uint16_t)d1 * (int32_t)(int16_t)0xFF8Fu; /* 0x0ABBC0 muls.w #$ff8f, d1 */
        d1 = (uint32_t)s1;
        if ((b & 1u) != 0u)                          /* 0x0ABBC4..0x0ABBCC */
            d1 -= 0x00000100u;                       /* 0x0ABBD0 */
        d0 = (uint32_t)b;                            /* 0x0ABBD6 */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)0xFF7Du); /* 0x0ABBDC muls.w #$ff7d, d0 */
    }

    r->d[0] = d0 << 8;                               /* 0x0ABBE0 lsl.l #$8, d0 */
    r->d[1] = d1 << 8;                               /* 0x0ABBE2 lsl.l #$8, d1 */
    r->a[7] += 4u;                                   /* 0x0ABBE4 rts */
    return 0;
}
