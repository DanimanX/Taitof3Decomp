/* ROM 0x0D5108: read the horizontal movement speed by speed class. */
#include "bb_auto.h"

int Bb_0D5108(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed_class = rd16(m, r->a[6] + 0x4Cu);      /* 0x0D5108 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | speed_class;
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed_class * 4u); /* 0x0D510C */
    r->a[7] += 4u;                                       /* 0x0D5114 */
    return 0;
}
