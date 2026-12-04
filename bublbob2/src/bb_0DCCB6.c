/* ROM 0x0DCCB6: load the current round's diagonal speed. */
#include "bb_auto.h"

int Bb_0DCCB6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t round = rd16(m, r->a[5] + 0x1C8u);   /* 0x0DCCB6 */
    r->d[0] = set_word(r->d[0], round);
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int16_t)round * 4u); /* 0x0DCCBA */
    r->a[7] += 4u;                                /* 0x0DCCC2: RTS */
    return 0;
}
