/* ROM 0x09D9D0: advance the angle A5+0x2400 by 0x200 and update the two
 * orbiting sprite slots at A5-0x6B98 and A5-0x6B78 (mirrored/direct angles,
 * sin/cos radius 0x18, and looping word animation table at +0x38). */
#include "bb_auto.h"

static void orbit_slot(const f3mem_t *m, f3regs_t *r, uint32_t a6, uint32_t d0)
{
    uint32_t d1, a0;
    uint16_t w;

    d1 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00005B16u + d0 * 2u) * 0x1800 >> 8); /* 0x09D9F6 / 0x09DA56 */
    d1 = (d1 >> 16) | (d1 << 16);              /* swap */
    d1 = set_word(d1, (uint16_t)d1 + rd16(m, a6 + 0x3Cu));
    wr16(m, a6 + 6u, (uint16_t)d1);
    d1 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00005D16u + d0 * 2u) * 0x1800 >> 8);
    d1 = (d1 >> 16) | (d1 << 16);              /* swap */
    d1 = set_word(d1, (uint16_t)d1 + rd16(m, a6 + 0x3Eu));
    r->d[1] = d1;
    wr16(m, a6 + 0xAu, (uint16_t)d1);
    for (;;) {
        d0 = set_word(d0, rd16(m, a6 + 0x36u)); /* 0x09DA26 / 0x09DA86 */
        wr16(m, a6 + 0x36u, (uint16_t)((uint16_t)d0 + 1u));
        a0 = rd32(m, a6 + 0x38u);
        w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u);
        wr16(m, a6 + 4u, w);
        if (w != 0u)
            break;
        wr16(m, a6 + 0x36u, 0u);
    }
    r->d[0] = d0;
    r->a[0] = a0;
}

int Bb_09D9D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = a5 - 0x6B98u;                /* 0x09D9DA lea -$6B98(a5),a6 */

    wr16(m, a5 + 0x2400u, (uint16_t)(rd16(m, a5 + 0x2400u) + 0x200u)); /* 0x09D9D0 */
    if (rd8(m, a6) & 0x80u)                    /* 0x09D9E2 btst #7,(a6) */
        orbit_slot(m, r, a6, (uint8_t)(0x80u - rd8(m, a5 + 0x2400u))); /* 0x09D9E8-0x09DA40 */
    a6 += 0x20u;                               /* 0x09DA42 adda.w #$20,a6 */
    if (rd8(m, a6) & 0x80u)                    /* 0x09DA46 btst #7,(a6) */
        orbit_slot(m, r, a6, rd8(m, a5 + 0x2400u)); /* 0x09DA4C-0x09DAA0 */
    r->a[6] = a6;
    r->a[7] += 4u;                             /* 0x09DAA2 rts */
    return 0;
}
