/* ROM 0x0D4192: load the enemy's horizontal speed into D5. */
#include "bb_auto.h"

int Bb_0D4192(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed_class = rd16(m, r->a[6] + 0x4Cu);         /* 0x0D4192 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | speed_class;
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)speed_class * 4u); /* 0x0D4196 */
    r->a[7] += 4u;                                           /* 0x0D419E */
    return 0;
}
