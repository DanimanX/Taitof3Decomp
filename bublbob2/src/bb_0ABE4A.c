/* ROM 0x0ABE4A: item A4 enters state 0x0E: show item (bit 7 of +1, bit 6 of
 * +2), hit box 0x1717, pick anim id from 0x0AC27C[+0x2C & 0xF], and init/step
 * anim via 0x0ABE70. */
#include "bb_auto.h"

int Bb_0ABE4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2;

    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABE4A */
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ABE50 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABE56 */
    wr8(m, a4 + 0x24u, 0x0Eu);                 /* 0x0ABE5C */
    d2 = (uint16_t)(rd16(m, a4 + 0x2Cu) & 0x000Fu); /* 0x0ABE62..0x0ABE66 */
    d2 = rd16(m, 0x000AC27Cu + (uint32_t)d2 * 2u); /* 0x0ABE6A */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    /* falls through to ROM 0x0ABE70 */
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
