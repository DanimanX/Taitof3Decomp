/* ROM 0x04B7E6: select tilemap plane A0 and state pointer A1 for plane (D0 & 3) and offset A0 by (A5-0x626) + 2*D1.w. */
#include "pb_auto.h"

int Pb_04B7E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 3u); /* 0x04B7E6 andi.w #$3, d0 */
    uint32_t idx = d0 & 3u;
    uint32_t a0 = rd32(m, 0x0004B804u + idx * 4u);          /* 0x04B7EA movea.l $4b804(pc, d0.w*4), a0 */
    uint32_t a1 = rd32(m, 0x0004B814u + idx * 4u);          /* 0x04B7F2 movea.l $4b814(pc, d0.w*4), a1 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04B7FA adda.w -$626(a5), a0 */
    a0 += d1_ext;                                            /* 0x04B7FE adda.w d1, a0 */
    a0 += d1_ext;                                            /* 0x04B800 adda.w d1, a0 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                           /* 0x04B802 rts */
    return 0;
}
