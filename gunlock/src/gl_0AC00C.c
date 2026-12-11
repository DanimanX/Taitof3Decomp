/* ROM 0x0AC00C: clear the five text-layer banner rows with blank tile data. */
#include "gl_auto.h"

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

int Gl_0AC00C(const f3mem_t *m, f3regs_t *r)
{
    if (call_2c50(m, r, 0x2304u, 0x1Eu, 0x000AC068u, 0x000AC01Eu) < 0) /* 0x0AC00C..0x0AC018 */
        return -1;
    if (call_2c50(m, r, 0x2384u, 0x1Eu, 0x000AC068u, 0x000AC030u) < 0) /* 0x0AC01E..0x0AC02A */
        return -1;
    if (call_2c50(m, r, 0x2404u, 0x1Eu, 0x000AC068u, 0x000AC042u) < 0) /* 0x0AC030..0x0AC03C */
        return -1;
    if (call_2c50(m, r, 0x2484u, 0x1Eu, 0x000AC068u, 0x000AC054u) < 0) /* 0x0AC042..0x0AC04E */
        return -1;
    if (call_2c50(m, r, 0x0404u, 0x0Eu, 0x000AC068u, 0x000AC066u) < 0) /* 0x0AC054..0x0AC060 */
        return -1;

    r->a[7] += 4u;                                     /* 0x0AC066 */
    return 0;
}
