/* ROM 0x02D644: Append a spawn record for handler 0x032686 when the queue has room. */
#include "gl_auto.h"

int Gl_02D644(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t cursor = rd32(m, a5 - 0xA8Au); /* 0x02D644 */

    if (cursor >= 0x407F7Cu) { /* 0x02D648 / 0x02D64E */
        r->a[1] = cursor;
        r->d[0] = set_word(r->d[0], 0x7FFu); /* 0x02D676 */
        r->d[1] = set_word(r->d[1], 0x7FFu); /* 0x02D67A */
        r->d[2] = set_word(r->d[2], 0xFFFFu); /* 0x02D67E */
        r->a[7] += 4u; /* 0x02D682 */
        return 0;
    }

    wr16(m, a5 - 0xA86u, (uint16_t)(rd16(m, a5 - 0xA86u) + 1u)); /* 0x02D650 */
    r->d[0] -= rd32(m, a5 - 0x2968u); /* 0x02D654 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8); /* 0x02D658 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8); /* 0x02D65A */

    wr16(m, cursor, 0u); /* 0x02D65C */
    wr16(m, cursor + 2u, (uint16_t)r->d[4]); /* 0x02D65E */
    wr16(m, cursor + 4u, (uint16_t)r->d[3]); /* 0x02D660 */
    wr16(m, cursor + 6u, (uint16_t)r->d[0]); /* 0x02D662 */
    wr16(m, cursor + 8u, (uint16_t)r->d[1]); /* 0x02D664 */
    wr16(m, cursor + 10u, (uint16_t)r->d[5]); /* 0x02D666 */
    wr32(m, cursor + 12u, r->a[0]); /* 0x02D668 */
    wr32(m, cursor + 16u, 0x032686u); /* 0x02D66A */
    r->a[1] = cursor + 20u;
    wr32(m, a5 - 0xA8Au, r->a[1]); /* 0x02D670 */
    r->a[7] += 4u; /* 0x02D674 */
    return 0;
}
