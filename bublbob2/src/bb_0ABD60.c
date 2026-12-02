/* ROM 0x0ABD60: item A4 enters state 0x31: shown (bit 7 of +1), hit box
 * 0x1717, score 0x488 (+0x12). */
#include "bb_auto.h"

int Bb_0ABD60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x24u, 0x31u);                 /* 0x0ABD60 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABD7A */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABD80 */
    wr16(m, a4 + 0x12u, 0x0488u);              /* 0x0ABD86 */
    r->a[7] += 4u;                             /* 0x0ABD8C rts */
    return 0;
}
