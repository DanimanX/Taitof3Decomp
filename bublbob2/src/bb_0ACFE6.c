/* ROM 0x0ACFE6: boss-clear reward mode 1 (table 0x0AD048): look up bonus
 * value from 0x0AD118[(A5+0xF6 - 1) & 0x1F] into A5+0x104, set A5-0x326E=0xFF,
 * A5+0x1F6=1, set freeze bit A5+0x6A61[0], and switch item state to 0x1B. */
#include "bb_auto.h"

int Bb_0ACFE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d1 = (uint16_t)((rd16(m, a5 + 0x00F6u) - 1u) & 0x1Fu); /* 0x0ACFE6..0x0ACFEC */

    r->d[1] = set_word(r->d[1], d1);
    wr16(m, a5 + 0x0104u, rd16(m, 0x000AD118u + (uint32_t)d1 * 2u)); /* 0x0ACFF0 */
    wr8(m, a5 - 0x326Eu, 0xFFu);                         /* 0x0ACFF8 */
    wr8(m, a5 + 0x01F6u, 1u);                            /* 0x0ACFFC */
    wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | 1u)); /* 0x0AD002 */
    wr8(m, a4 + 0x24u, 0x1Bu);                           /* 0x0AD008 */
    r->a[7] += 4u;                                       /* 0x0AD00E rts */
    return 0;
}
