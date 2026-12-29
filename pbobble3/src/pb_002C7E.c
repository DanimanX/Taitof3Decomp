/* ROM 0x002C7E: stage one sprite tile entry from (A0+2) into the scratch
 * buffer at A5-0x23E2 + D0*4, combining tile flags with D1. */
#include "pb_auto.h"

int Pb_002C7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0] + 2u;                         /* 0x002C7E lea $2(a0),a0 */
    uint32_t a1 = r->a[5] - 0x23E2u;                    /* 0x002C82 lea -$23e2(a5),a1 */
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];

    a1 += (uint32_t)((int32_t)(int16_t)d0 * 4);         /* 0x002C86 lea (a1,d0.w*4),a1 */
    wr16(m, a1, rd16(m, a0));                           /* 0x002C8A move.w (a0)+,(a1) */
    a0 += 2u;
    d0 = (uint16_t)(rd16(m, a0) & 0xFF00u);             /* 0x002C8C..0x002C8E move.w (a0)+,d0 ; clr.b d0 */
    a0 += 2u;
    d1 = (uint16_t)((d1 ^ d0) & 0x03FFu);               /* 0x002C90..0x002C92 eor.w d0,d1 ; andi.w #$3ff,d1 */
    wr16(m, a1 + 2u, d1);                               /* 0x002C96 move.w d1,$2(a1) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                      /* 0x002C9A rts */
    return 0;
}
