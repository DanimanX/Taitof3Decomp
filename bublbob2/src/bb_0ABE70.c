/* ROM 0x0ABE70: initialize item A4's animation script from 0x0AA418[d2.w]
 * (+0x38), reset frame index +0x3E to -1 and timer +0x3C to 0, set bit 3 of
 * +0x25, and advance one step via Bb_0431AE. */
#include "bb_auto.h"

int Bb_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t script = rd32(m, 0x000AA418u + (uint32_t)(int32_t)(int16_t)d2 * 4u);

    wr32(m, a4 + 0x38u, script);               /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    push_long(m, r, a4);                       /* 0x0ABE88 pea (a4) */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0ABE90 adda.w #4,a7 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
    return 0;
}
