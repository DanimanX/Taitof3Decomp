/* ROM 0x0ABB90: mask d0 to bit 0; if even, toggle bit 1 of (a4) and bit 0 of
 * +3(a4); set timer +0x26 = 0x258 and assign sprite/animation via 0x0ABBA6. */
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

int Bb_0ABB90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3];
    uint16_t d0 = (uint16_t)(r->d[0] & 1u);    /* 0x0ABB90 andi.w #1,d0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                            /* 0x0ABB94 bne $abba0 */
        wr8(m, a4, (uint8_t)(rd8(m, a4) ^ 0x02u));       /* 0x0ABB96 bchg #1,(a4) */
        wr8(m, a4 + 3u, (uint8_t)(rd8(m, a4 + 3u) ^ 1u)); /* 0x0ABB9A bchg #0,3(a4) */
    }
    wr16(m, a4 + 0x26u, 0x0258u);              /* 0x0ABBA0 */
    if (rd16(m, a3 + (uint32_t)d0 * 8u) != 0u) { /* 0x0ABBA6 tst.w (a3,d0.w*8) */
        push_long(m, r, 0x000ABBB0u);          /* 0x0ABBAC bsr.w 0x0ABE70 */
        h_0ABE70(m, r);
    } else {
        wr16(m, a4 + 4u, (uint16_t)r->d[2]);   /* 0x0ABBB2 */
    }
    r->a[7] += 4u;                             /* 0x0ABBB6 rts */
    return 0;
}
