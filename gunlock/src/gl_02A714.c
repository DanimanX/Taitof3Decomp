/* ROM 0x02A714: Append a spawn record for handler 0x03257E when the queue has room. */
#include "gl_auto.h"

int Gl_02A714(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t cursor = rd32(m, a5 + 0x1894u); /* 0x02A714 */

    if (cursor >= 0x409D9Au) { /* 0x02A718 / 0x02A71E */
        r->a[1] = cursor;
        r->d[0] = set_word(r->d[0], 0x7FFu); /* 0x02A746 */
        r->d[1] = set_word(r->d[1], 0x7FFu); /* 0x02A74A */
        r->d[2] = set_word(r->d[2], 0xFFFFu); /* 0x02A74E */
        r->a[7] += 4u; /* 0x02A752 */
        return 0;
    }

    wr16(m, a5 + 0x1898u, (uint16_t)(rd16(m, a5 + 0x1898u) + 1u)); /* 0x02A720 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, a5 - 0x4704u))); /* 0x02A724 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a5 - 0x4702u))); /* 0x02A728 */

    wr16(m, cursor, 0u); /* 0x02A72C */
    wr16(m, cursor + 2u, (uint16_t)r->d[4]); /* 0x02A72E */
    wr16(m, cursor + 4u, (uint16_t)r->d[3]); /* 0x02A730 */
    wr16(m, cursor + 6u, (uint16_t)r->d[0]); /* 0x02A732 */
    wr16(m, cursor + 8u, (uint16_t)r->d[1]); /* 0x02A734 */
    wr16(m, cursor + 10u, (uint16_t)r->d[5]); /* 0x02A736 */
    wr32(m, cursor + 12u, r->a[0]); /* 0x02A738 */
    wr32(m, cursor + 16u, 0x03257Eu); /* 0x02A73A */
    r->a[1] = cursor + 20u;
    wr32(m, a5 + 0x1894u, r->a[1]); /* 0x02A740 */
    r->a[7] += 4u; /* 0x02A744 */
    return 0;
}
