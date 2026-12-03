/* ROM 0x0ABDFC: item A4 enters state 0x32: set A5+0x6CE6 = 0xFF, add 0xFA0 to
 * score +0x12, record A4 at A5+0x6B98, clear A5+0x6CE8..9, show item (bit 7 of
 * +1), hit box 0x1717, timer 0x258, and init anim d2 via 0x0ABE70. */
#include "bb_auto.h"

/* ROM 0x0ABE70: init anim script from 0x0AA418[d2.w] and step via Bb_0431AE. */
static int h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (uint32_t)(int32_t)(int16_t)d2 * 4u)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    push_long(m, r, a4);                       /* 0x0ABE88 */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0ABE90 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
    return 0;
}

int Bb_0ABDFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr8(m, a5 + 0x6CE6u, 0xFFu);               /* 0x0ABDFC st.b */
    wr8(m, a4 + 0x24u, 0x32u);                 /* 0x0ABE00 */
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a4 + 0x12u) + 0x0FA0u)); /* 0x0ABE06 */
    wr32(m, a5 + 0x6B98u, a4);                 /* 0x0ABE0C */
    wr8(m, a5 + 0x6CE8u, 0u);                  /* 0x0ABE10 */
    wr8(m, a5 + 0x6CE9u, 0u);                  /* 0x0ABE14 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABE18 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABE1E */
    wr16(m, a4 + 0x26u, 0x0258u);              /* 0x0ABE24 */
    return h_0ABE70(m, r);                     /* 0x0ABE2A bra.b 0xabe70 */
}
