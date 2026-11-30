/* ROM 0x00D766: sprite record A6 from its animation: flip bit 4 of byte 0
 * copied into bit 1, tile from the set *(0x00D79A + 4*(A6+0x2A + A6+0x2C))
 * indexed by the current frame (*(*(A6+0x1E) + 4*(A6+0x22))), position from
 * +0x2E / +0x32. */
#include "bb_auto.h"

int Bb_00D766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0, a1;
    uint8_t b = rd8(m, a6);
    uint16_t d0;

    wr8(m, a6, (uint8_t)((b & ~0x02u) | ((b >> 3) & 0x02u))); /* 0x00D766 bfextu {3:1} ; bfins {6:1} */
    d0 = (uint16_t)(rd16(m, a6 + 0x2Au) + rd16(m, a6 + 0x2Cu)); /* 0x00D76E-0x00D772 */
    a0 = rd32(m, 0x0000D79Au + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x00D776 */
    a1 = rd32(m, a6 + 0x1Eu);                  /* 0x00D77A */
    d0 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x22u) * 4u); /* 0x00D77E-0x00D782 */
    wr16(m, a6 + 4u, rd16(m, a0 - 2u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x00D786 */
    wr16(m, a6 + 6u, rd16(m, a6 + 0x2Eu));     /* 0x00D78C */
    wr16(m, a6 + 0x0Au, rd16(m, a6 + 0x32u));  /* 0x00D792 */
    r->d[0] = d0;                              /* high word 0 from bfextu */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x00D798 rts */
    return 0;
}
