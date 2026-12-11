/* ROM 0x0533EE: install handler 0x53636 at (A3) and seed position/velocity
 * at 0x14/0x18(A3) and 0x0C/0x10(A3) from D0/D1 and RNG bytes at A5-0x7F0A..-0x7F07. */
#include "gl_auto.h"

int Gl_0533EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int32_t d2;

    wr32(m, a3 + 0x0u, 0x00053636u);            /* 0x0533EE move.l #$53636, (a3) */
    wr16(m, a3 + 0x4u, 0u);                     /* 0x0533F4 clr.w $4(a3) */
    wr16(m, a3 + 0x6u, 0u);                     /* 0x0533F8 clr.w $6(a3) */

    /* 0x0533FC..0x053408: D0 += sext8(A5-0x7F0A) << 5 -> $14(A3) */
    d2 = (int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F0Au) << 5);
    d0 += (uint32_t)d2;
    wr32(m, a3 + 0x14u, d0);

    /* 0x05340C..0x053418: D1 += sext8(A5-0x7F09) << 5 -> $18(A3) */
    d2 = (int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F09u) << 5);
    d1 += (uint32_t)d2;
    wr32(m, a3 + 0x18u, d1);

    /* 0x05341C..0x053426: D2 = sext8(A5-0x7F08) << 2 -> $C(A3) */
    d2 = (int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F08u) << 2);
    wr32(m, a3 + 0x0Cu, (uint32_t)d2);

    /* 0x05342A..0x05343A: D2 = (sext8(A5-0x7F07) << 1) - 0x180 -> $10(A3) */
    d2 = (int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F07u) << 1) - 0x180;
    wr32(m, a3 + 0x10u, (uint32_t)d2);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (uint32_t)d2;
    r->a[7] += 4u;                              /* 0x05343E rts */
    return 0;
}
