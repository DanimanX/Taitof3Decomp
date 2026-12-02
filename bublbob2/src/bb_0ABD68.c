/* ROM 0x0ABD68: item A4 enters state 0x2E: tile from 0x0AC31C by its kind
 * +0x2C, shown (bit 7 of +1), hit box 0x1717, score 0x488 (+0x12). */
#include "bb_auto.h"

int Bb_0ABD68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = rd16(m, a4 + 0x2Cu);

    wr8(m, a4 + 0x24u, 0x2Eu);                 /* 0x0ABD68 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;    /* 0x0ABD6E */
    wr16(m, a4 + 4u, rd16(m, 0x000AC31Cu + (uint32_t)(int32_t)(int16_t)d2 * 2u)); /* 0x0ABD72 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABD7A */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABD80 */
    wr16(m, a4 + 0x12u, 0x0488u);              /* 0x0ABD86 */
    r->a[7] += 4u;                             /* 0x0ABD8C rts */
    return 0;
}
