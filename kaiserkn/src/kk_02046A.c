/* ROM 0x02046A: set D3/D4/D5 sprite parameters from A3 and A2+0x0C and tail-call 0x003E34. */
#include "kk_auto.h"

int Kk_02046A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d3w = rd16(m, a3 + 4u);                               /* 0x02046A move.w $4(a3),d3 */
    uint16_t d4_hi = rd16(m, a3 + 8u);                             /* 0x02046E..0x020472 move.w $8(a3),d4 ; swap d4 */
    uint16_t d5w = (uint16_t)(0x000Eu | rd16(m, r->a[2] + 0x0Cu)); /* 0x020478..0x02047C move.w #$e,d5 ; or.w $c(a2),d5 */

    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    r->d[4] = ((uint32_t)d4_hi << 16) | 0x000Fu;                   /* 0x020474 move.w #$f,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    return Kk_003E34(m, r);                                        /* 0x020480 jmp $3e34.w */
}
