/* ROM 0x0BEFFE: step enemy movement, collision, and keep state handler at 0x0BEFFE. */
#include "bb_auto.h"

/* ROM 0x0BF016: compute horizontal speed D5 from enemy +0x4C speed-table index. */
static void h_0BF016(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = rd16(m, a6 + 0x4Cu);          /* 0x0BF016 */
    uint32_t d5;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d5 = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0BF01A */
    if (d5 & 0x80000000u)                      /* 0x0BF022-0x0BF024 */
        d5 = 0u - d5;                          /* 0x0BF026 */
    d5 += 0x10000u;                            /* 0x0BF028 */
    r->d[5] = d5;
    r->a[7] += 4u;                             /* 0x0BF02E */
}

int Bb_0BEFFE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0BF002u);                /* 0x0BEFFE */
    h_0BF016(m, r);
    push_long(m, r, 0x0BF006u);                /* 0x0BF002 */
    if (Bb_0BF030(m, r) < 0)
        return -1;
    push_long(m, r, 0x0BF00Au);                /* 0x0BF006 */
    if (Bb_0BF068(m, r) < 0)
        return -1;
    push_long(m, r, 0x0BF00Eu);                /* 0x0BF00A */
    if (Bb_0BF108(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x000BEFFEu);             /* 0x0BF00E */
    r->a[7] += 4u;                             /* 0x0BF014 */
    return 0;
}
