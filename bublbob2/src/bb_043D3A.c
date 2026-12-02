/* ROM 0x043D3A: initialize a floating special bubble slot (A6, index D7) from caller stack args. */
#include "bb_auto.h"

int Bb_043D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w;

    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);                           /* 0x043D3A bset #6,$2(a6) */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);                           /* 0x043D40 bset #5,$1(a6) */
    wr8(m, a6 + 0x2Bu, 1u);                                              /* 0x043D46 */
    d0w = (uint16_t)((rd16(m, sp + 0x36u) << 2) + rd16(m, sp + 0x32u));  /* 0x043D4C-0x043D52 */
    wr32(m, a6 + 0x38u, rd32(m, 0x043D84u + (int32_t)(int16_t)d0w * 4)); /* 0x043D56 */
    wr16(m, a5 + 0x402u + (uint32_t)d7_off, 0x0258u);                    /* 0x043D5C */
    d0w = rd16(m, sp + 0x34u);                                           /* 0x043D64 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr8(m, a6 + 0x29u, (uint8_t)d0w);                                    /* 0x043D68 */
    wr8(m, a6 + 0x0Eu, 0u);                                              /* 0x043D6C */
    r->a[7] += 4u;                                                       /* 0x043D72 rts */
    return 0;
}
