/* ROM 0x0E974C: copy the long of the 16-byte slot [A6+0xC] at A5-0x7FE4 to
 * A6-8 (task frame setup). */
#include "bb_auto.h"

int Bb_0E974C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x0Cu) << 4); /* 0x0E974C ; 0x0E9750 lsl.w #4 */
    uint32_t a0 = r->a[5] - 0x7FE4u;            /* 0x0E9752 */

    wr32(m, a6 - 8u, rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0)); /* 0x0E9756 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0E975C rts */
    return 0;
}
