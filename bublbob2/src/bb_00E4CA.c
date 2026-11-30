/* ROM 0x00E4CA: sprite record A6 from its animation (no flip copy):
 * tile from the set *(0x00E4F6 + 4*(A6+0x2A + A6+0x2C))
 * indexed by the current frame (*(*(A6+0x1E) + 4*(A6+0x22))), position from
 * +0x2E / +0x32. */
#include "bb_auto.h"

int Bb_00E4CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0, a1;
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a6 + 0x2Au) + rd16(m, a6 + 0x2Cu)); /* 0x00E4CA-0x00E4CE */
    a0 = rd32(m, 0x0000E4F6u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x00E4D2 */
    a1 = rd32(m, a6 + 0x1Eu);                  /* 0x00E4D6 */
    d0 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x22u) * 4u); /* 0x00E4DA-0x00E4DE */
    wr16(m, a6 + 4u, rd16(m, a0 - 2u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x00E4E2 */
    wr16(m, a6 + 6u, rd16(m, a6 + 0x2Eu));     /* 0x00E4E8 */
    wr16(m, a6 + 0x0Au, rd16(m, a6 + 0x32u));  /* 0x00E4EE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;                            
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x00E4F4 rts */
    return 0;
}
