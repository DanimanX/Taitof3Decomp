/* ROM 0x070306: advance A0 by signed D2.w, read byte into D0.b and next byte zero-extended into D1.l. */
#include "kk_auto.h"

int Kk_070306(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2];   /* 0x070306 adda.w d2,a0 */
    uint8_t d0b = rd8(m, a0);                                      /* 0x070308 move.b (a0)+,d0 */
    uint8_t d1b;

    a0 += 1u;
    d1b = rd8(m, a0);                                              /* 0x07030A..0x07030C moveq #0,d1 ; move.b (a0),d1 */

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)d0b;
    r->d[1] = (uint32_t)d1b;
    r->a[7] += 4u;                                                 /* 0x07030E rts */
    return 0;
}
