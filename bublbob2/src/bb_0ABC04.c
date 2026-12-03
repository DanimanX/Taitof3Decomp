/* ROM 0x0ABC04: configure item A4 as state 0xF, hit box 0x1717, timer 0x78, set
 * bit 6 of +3(a4), and assign sprite/animation via 0x0ABBA6. */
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

int Bb_0ABC04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3];
    int16_t d0 = (int16_t)(uint16_t)r->d[0];

    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABC04 */
    wr16(m, a4 + 0x26u, 0x0078u);              /* 0x0ABC0A */
    wr8(m, a4 + 3u, (uint8_t)(rd8(m, a4 + 3u) | 0x40u)); /* 0x0ABC10 bset #6,3(a4) */
    wr8(m, a4 + 0x24u, 0x0Fu);                 /* 0x0ABC16 */
    if (rd16(m, a3 + (int32_t)d0 * 8) != 0u) { /* 0x0ABBA6 tst.w (a3,d0.w*8) */
        push_long(m, r, 0x000ABBB0u);          /* 0x0ABBAC bsr.w 0x0ABE70 */
        h_0ABE70(m, r);
    } else {
        wr16(m, a4 + 4u, (uint16_t)r->d[2]);   /* 0x0ABBB2 */
    }
    r->a[7] += 4u;                             /* 0x0ABBB6 rts */
    return 0;
}
