/* ROM 0x0ABDE2: item A4 enters state 0x33: pick anim id from 0x0AC29C[+0x2C & 0xF],
 * init anim via 0x0ABE70, then set bit 7 of +1, hit box 0x1717, timer 0x258,
 * and step anim again via 0x0ABE70. */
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

int Bb_0ABDE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2;

    wr8(m, a4 + 0x24u, 0x33u);                 /* 0x0ABDE2 */
    d2 = (uint16_t)(rd16(m, a4 + 0x2Cu) & 0x000Fu); /* 0x0ABDE8..0x0ABDEC */
    d2 = rd16(m, 0x000AC29Cu + (uint32_t)d2 * 2u); /* 0x0ABDF0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    push_long(m, r, 0x000ABDFAu);              /* 0x0ABDF6 bsr.w 0xabe70 */
    if (h_0ABE70(m, r) < 0)
        return -1;
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABE18 (via bra 0x0ABDFA) */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABE1E */
    wr16(m, a4 + 0x26u, 0x0258u);              /* 0x0ABE24 */
    return h_0ABE70(m, r);                     /* 0x0ABE2A bra.b 0xabe70 */
}
