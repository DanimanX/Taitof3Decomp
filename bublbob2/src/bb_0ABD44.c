/* ROM 0x0ABD44: item A4 enters state 0x2A: set tile +4 = d2, show item
 * (bit 7 of +1), hit box 0x1717, clear timer +0x26. */
#include "bb_auto.h"

int Bb_0ABD44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 4u, (uint16_t)r->d[2]);       /* 0x0ABD44 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABD48 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABD4E */
    wr16(m, a4 + 0x26u, 0u);                   /* 0x0ABD54 */
    wr8(m, a4 + 0x24u, 0x2Au);                 /* 0x0ABD58 */
    r->a[7] += 4u;                             /* 0x0ABD5E rts */
    return 0;
}
