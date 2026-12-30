/* ROM 0x08F9B2: load byte flags A5+0x2FE1/A5+0x2FE2 and word A5+0x2FDA from (A0)+. */
#include "pb_auto.h"

int Pb_08F9B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0w = rd16(m, a0);                     /* 0x08F9B2 move.w (a0)+, d0 */
    uint8_t d0b = (uint8_t)d0w;

    a0 += 2u;
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a5 + 0x2FE1u, d0b);                      /* 0x08F9B4 move.b d0, $2fe1(a5) */
    wr8(m, a5 + 0x2FE2u, d0b);                      /* 0x08F9B8 move.b d0, $2fe2(a5) */
    wr16(m, a5 + 0x2FDAu, rd16(m, a0));             /* 0x08F9BC move.w (a0)+, $2fda(a5) */
    a0 += 2u;

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08F9C0 rts */
    return 0;
}
