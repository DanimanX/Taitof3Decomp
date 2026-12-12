/* ROM 0x00B6CC: clear bit (D0 mod 8) of nine flag bytes (eight at A6+0x1AE and
 * one at A6-0x12B5), then store D0's low byte into the word-indexed table at
 * A0 and return D0 with its low byte negated. */
#include "gl_auto.h"

int Gl_00B6CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d2 = r->d[2], d3 = r->d[3];
    uint32_t i, addr;
    uint8_t b;

    /* 0x00B6CC..0x00B6E8  bclr.b D0,$1AE(A6)  (x8, memory op: bit D0 mod 8) */
    for (i = 0; i < 8u; i++) {
        addr = a6 + 0x01AEu;
        b = (uint8_t)rd8(m, addr);
        b &= (uint8_t)~(1u << (d0 & 7u));
        wr8(m, addr, b);
    }

    /* 0x00B6EC  bclr.b D0,-$12B5(A6) */
    addr = a6 - 0x12B5u;
    b = (uint8_t)rd8(m, addr);
    b &= (uint8_t)~(1u << (d0 & 7u));
    wr8(m, addr, b);

    /* 0x00B6F0  add.w D3,D2 : word op, high half of D2 untouched */
    d2 = (d2 & 0xFFFF0000u) | ((uint16_t)((uint16_t)d2 + (uint16_t)d3));
    /* 0x00B6F2  add.w D2,D2 */
    d2 = (d2 & 0xFFFF0000u) | ((uint16_t)((uint16_t)d2 << 1));
    r->d[2] = d2;

    /* 0x00B6F4  move.b D0,(A0,D2.W) : signed 16-bit word index, D0 itself is
     * NOT a destination here (the capture leaves D0 bit-identical). */
    wr8(m, a0 + (uint32_t)(int16_t)(uint16_t)d2, (uint8_t)d0);

    /* 0x00B6F8  neg.b D0 : only the low byte is affected */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(0u - (uint8_t)d0);
    r->d[0] = d0;

    /* 0x00B6FA  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
