/* ROM 0x0ACD8C: reset foreground scroll/mix registers and upload two palette blocks. */
#include "gl_auto.h"

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

int Gl_0ACD8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 4u, 0x000ACDE2u);                     /* 0x0ACD8C */
    wr32(m, 0x4000B4u, 0u);                            /* 0x0ACD94 */
    wr32(m, 0x4000B0u, 0u);                            /* 0x0ACD9A */
    wr8(m, 0x4000CEu, 0u);                             /* 0x0ACDA0 */
    wr8(m, 0x4000D3u, 0x80u);                          /* 0x0ACDA8 */
    wr32(m, 0x4000ACu, 0u);                            /* 0x0ACDB0 */
    wr32(m, 0x4000A8u, 0u);                            /* 0x0ACDB6 */

    if (call_2c50(m, r, 0x2804u, 0x1Eu, 0x000B1D6Au, 0x000ACDCEu) < 0) /* 0x0ACDBC..0x0ACDC8 */
        return -1;
    if (call_2c50(m, r, 0x2504u, 0x1Eu, 0x000B1BB8u, 0x000ACDE0u) < 0) /* 0x0ACDCE..0x0ACDDA */
        return -1;

    r->a[7] += 4u;                                     /* 0x0ACDE0 */
    return 0;
}
