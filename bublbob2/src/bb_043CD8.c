/* ROM 0x043CD8: initialize a shot special bubble slot (A6, index D7) from shooter A0. */
#include "bb_auto.h"

int Bb_043CD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a6 = r->a[6];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w, quot, rem;
    uint32_t d1, d2;

    wr32(m, a6 + 0x30u, a0);                                             /* 0x043CD8 */
    wr8(m, a6 + 0x2Bu, 0u);                                              /* 0x043CDC */
    d0w = rd16(m, a0 + 0x6Eu);                                           /* 0x043CE2 */
    wr8(m, a6 + 0x0Eu, rd8(m, 0x042DFEu + (int32_t)(int16_t)d0w));       /* 0x043CE6 */
    wr32(m, a6 + 0x38u, rd32(m, 0x043D74u + (int32_t)(int16_t)d0w * 4)); /* 0x043CF0 */
    d0w = rd16(m, a0 + 0x7Au);                                           /* 0x043CFA */
    d1 = rd8(m, a5 + 0x25Eu + (int32_t)(int16_t)d0w);                    /* 0x043CFE-0x043D00 */
    d2 = rd8(m, a5 + 0x256u + (int32_t)(int16_t)d0w);                    /* 0x043D06-0x043D08 */
    d1 = rd16(m, 0x01A0ECu + (int32_t)(int16_t)d1 * 2);                  /* 0x043D0E */
    d2 = rd32(m, 0x01A0CCu + (int32_t)(int16_t)d2 * 4);                  /* 0x043D16 */
    r->d[0] = d2;                                                        /* 0x043D1E */
    d1 <<= 8;                                                            /* 0x043D20 */
    d2 >>= 8;                                                            /* 0x043D22 */
    quot = (uint16_t)(d1 / (uint16_t)d2);                                /* 0x043D24 */
    rem = (uint16_t)(d1 % (uint16_t)d2);
    d1 = ((uint32_t)rem << 16) | quot;
    r->d[1] = d1;
    r->d[2] = d2;
    wr8(m, a5 + 0x402u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x043D26 */
    wr8(m, a5 + 0x403u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x043D2C */
    wr8(m, a6 + 0x29u, 0xF3u);                                           /* 0x043D32 */
    r->a[7] += 4u;                                                       /* 0x043D38 rts */
    return 0;
}
