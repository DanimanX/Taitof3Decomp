/* ROM 0x01905E: initialize player animation script pointer +0x2A from
 * 0x01AA78[+0x6E + +0x66], reset timer +0x2E to 0, and set state (A4) =
 * 0x01907E. */
#include "bb_auto.h"

int Bb_01905E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x6Eu) + rd16(m, a6 + 0x66u)); /* 0x01905E..0x019062 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr32(m, a6 + 0x2Au, rd32(m, 0x0001AA78u + (uint32_t)(int16_t)d0 * 4u)); /* 0x019066 move.l $1aa78(d0.w*4),$2a(a6) */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x019070 move.w #0,$2e(a6) */
    wr32(m, r->a[4], 0x0001907Eu);              /* 0x019076 move.l #$1907e,(a4) */
    r->a[7] += 4u;                              /* 0x01907C rts */
    return 0;
}
