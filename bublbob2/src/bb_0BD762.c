/* ROM 0x0BD762: D5 = long table 0x01BCE0 [A6+0x4C] (signed word index). */
#include "bb_auto.h"

int Bb_0BD762(const f3mem_t *m, f3regs_t *r)
{
    uint16_t i = rd16(m, r->a[6] + 0x4Cu);      /* 0x0BD762 move.w $4c(a6),d0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | i;
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int32_t)(int16_t)i * 4)); /* 0x0BD766 */
    r->a[7] += 4u;                              /* 0x0BD76E rts */
    return 0;
}
