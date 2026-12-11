/* ROM 0x02DC84: Append a spawn record for handler 0x0326E4 when the queue has room. */
#include "gl_auto.h"

int Gl_02DC84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t cursor = rd32(m, a5 + 0x982u); /* 0x02DC84 */

    if (cursor >= 0x408E88u) { /* 0x02DC88 / 0x02DC8E */
        r->a[1] = cursor;
        r->d[0] = set_word(r->d[0], 0x7FFu); /* 0x02DCB6 */
        r->d[1] = set_word(r->d[1], 0x7FFu); /* 0x02DCBA */
        r->d[2] = set_word(r->d[2], 0xFFFFu); /* 0x02DCBE */
        r->a[7] += 4u; /* 0x02DCC2 */
        return 0;
    }

    wr16(m, a5 + 0x986u, (uint16_t)(rd16(m, a5 + 0x986u) + 1u)); /* 0x02DC90 */
    r->d[0] -= rd32(m, a5 - 0x2968u); /* 0x02DC94 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8); /* 0x02DC98 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8); /* 0x02DC9A */

    wr16(m, cursor, 0u); /* 0x02DC9C */
    wr16(m, cursor + 2u, (uint16_t)r->d[4]); /* 0x02DC9E */
    wr16(m, cursor + 4u, (uint16_t)r->d[3]); /* 0x02DCA0 */
    wr16(m, cursor + 6u, (uint16_t)r->d[0]); /* 0x02DCA2 */
    wr16(m, cursor + 8u, (uint16_t)r->d[1]); /* 0x02DCA4 */
    wr16(m, cursor + 10u, (uint16_t)r->d[5]); /* 0x02DCA6 */
    wr32(m, cursor + 12u, r->a[0]); /* 0x02DCA8 */
    wr32(m, cursor + 16u, 0x0326E4u); /* 0x02DCAA */
    r->a[1] = cursor + 20u;
    wr32(m, a5 + 0x982u, r->a[1]); /* 0x02DCB0 */
    r->a[7] += 4u; /* 0x02DCB4 */
    return 0;
}
