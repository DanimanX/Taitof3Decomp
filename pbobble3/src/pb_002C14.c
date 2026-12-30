/* ROM 0x002C14: emit one sprite entry into (A1) from D0.w, A5-0x23E8/A5-0x23E4, and (A0)+, advancing A5-0x23F4 and count A5-0x2362. */
#include "pb_auto.h"

int Pb_002C14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0;
    uint16_t d1w;

    wr16(m, a1, (uint16_t)r->d[0]);                 /* 0x002C14 move.w d0, (a1)+ */
    a1 += 2u;

    d0 = rd32(m, a5 - 0x23E8u) & 0x0FFF0FFFu;       /* 0x002C16..0x002C1A move.l -$23e8(a5), d0 ; andi.l #$fff0fff, d0 */
    wr32(m, a1, d0);                                /* 0x002C20 move.l d0, (a1)+ */
    a1 += 4u;

    d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x23E4u) & 0x03FFu)); /* 0x002C22..0x002C26 */
    d1w = (uint16_t)(rd16(m, a0) & 0x0300u);        /* 0x002C2A..0x002C2C move.w (a0)+, d1 ; andi.w #$300, d1 */
    a0 += 2u;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 ^ d1w)); /* 0x002C30 eor.w d1, d0 */
    wr16(m, a1, (uint16_t)d0);                      /* 0x002C32 move.w d0, (a1) */

    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002C34 addq.w #$1, -$2362(a5) */
    a1 += 8u;                                       /* 0x002C38 addq.w #$8, a1 */
    wr32(m, a5 - 0x23F4u, a1);                      /* 0x002C3A move.l a1, -$23f4(a5) */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x002C3E rts */
    return 0;
}
