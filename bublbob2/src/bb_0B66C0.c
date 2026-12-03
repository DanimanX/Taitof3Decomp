/* ROM 0x0B66C0: redraw all six ranking lines. */
#include "bb_auto.h"

int Bb_0B66C0(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 5u;  /* 0x0B66C0 */
    r->d[6] &= 0xFFFF0000u;                  /* 0x0B66C4 */
    do {
        r->a[0] = rd32(m, 0x000B670Cu + (uint16_t)r->d[6] * 4u); /* 0x0B66C6 */
        push_long(m, r, 0x000B66D0u);       /* 0x0B66CC */
        if (Bb_0B66D8(m, r) < 0)
            return -1;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] + 1u); /* 0x0B66D0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); /* 0x0B66D2 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                           /* 0x0B66D6 */
    return 0;
}
