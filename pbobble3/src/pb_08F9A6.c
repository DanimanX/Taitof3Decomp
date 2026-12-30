/* ROM 0x08F9A6: read two words from (A0)+ into A5+0x2FE1 (byte) and A5+0x2FDA (word), leaving D0.w as the first word. */
#include "pb_auto.h"

int Pb_08F9A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a0);                     /* 0x08F9A6 move.w (a0)+, d0 */
    uint16_t w2;

    a0 += 2u;
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a5 + 0x2FE1u, (uint8_t)d0w);             /* 0x08F9A8 move.b d0, $2fe1(a5) */
    w2 = rd16(m, a0);                               /* 0x08F9AC move.w (a0)+, $2fda(a5) */
    a0 += 2u;
    wr16(m, a5 + 0x2FDAu, w2);

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08F9B0 rts */
    return 0;
}
