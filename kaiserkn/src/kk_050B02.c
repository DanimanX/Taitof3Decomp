/* ROM 0x050B02: compute a fixed-point value from D0 using a table constant at A5+0x4656 */
#include "kk_auto.h"

int Kk_050B02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x050B02: addi.w #$3C, D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)(r->d[0] + 0x003Cu));

    /* 0x050B06: muls.w $4656(A5), D0 — signed 16×16→32, full result in D0 */
    {
        int16_t d0w = (int16_t)r->d[0];
        int16_t memw = (int16_t)rd16(m, a5 + 0x4656u);
        int32_t prod = (int32_t)d0w * (int32_t)memw;
        r->d[0] = (uint32_t)prod;
    }

    /* 0x050B0A: asl.l #4, D0 */
    r->d[0] <<= 4;

    /* 0x050B0C: swap D0 */
    r->d[0] = ((r->d[0] & 0x0000FFFFu) << 16) |
              ((r->d[0] & 0xFFFF0000u) >> 16);

    /* 0x050B0E: rts */
    r->a[7] += 4u;
    return 0;
}
