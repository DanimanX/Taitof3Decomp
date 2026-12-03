/* ROM 0x0ABAFA: configure item A4 as state 8, adjust +0x12 by 0xFA0, set bit 7
 * of +1, add 5 to y (+0xA), set timer +0x26 = 0x258 (via 0x0ABBA0), and set
 * sprite/animation via 0x0ABBA6. */
#include "bb_auto.h"

/* ROM 0x0ABE70: attach animation script *(0x0AA418 + d2*4) to item A4 and step
 * it once via 0x0431AE. */
static void h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d2 = (int16_t)(uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (int32_t)d2 * 4)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    r->a[7] -= 4u; wr32(m, r->a[7], a4);       /* 0x0ABE88 pea (a4) */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x0431AE */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                             /* 0x0ABE90 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
}

int Bb_0ABAFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3];
    int16_t d0 = (int16_t)(uint16_t)r->d[0];

    wr8(m, a4 + 0x24u, 8u);                    /* 0x0ABAFA */
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a4 + 0x12u) + 0x0FA0u)); /* 0x0ABB00 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABB06 */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + 5u)); /* 0x0ABB12 */
    wr16(m, a4 + 0x26u, 0x0258u);              /* 0x0ABBA0 (overwrites 0x0ABB0C 0x4B0) */
    if (rd16(m, a3 + (int32_t)d0 * 8) != 0u) { /* 0x0ABBA6 tst.w (a3,d0.w*8) */
        push_long(m, r, 0x000ABBB0u);          /* 0x0ABBAC bsr.w 0x0ABE70 */
        h_0ABE70(m, r);
    } else {
        wr16(m, a4 + 4u, (uint16_t)r->d[2]);   /* 0x0ABBB2 */
    }
    r->a[7] += 4u;                             /* 0x0ABBB6 rts */
    return 0;
}
