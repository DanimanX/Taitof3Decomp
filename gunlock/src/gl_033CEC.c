/* ROM 0x033CEC: emit a single horizontally-flipped sprite entry at A0 from 1(A4) */
#include "gl_auto.h"

int Gl_033CEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d5w = (uint16_t)((uint16_t)r->d[5] | 0x0200u); /* 0x033CEE ori.w #$200,d5 */

    a0 -= 8u;                                           /* 0x033CEC subq.l #8,a0 */
    r->d[5] = set_word(r->d[5], d5w);
    wr16(m, a0, d5w);                                   /* 0x033CF2 move.w d5,(a0) */
    a0 -= 4u;                                           /* 0x033CF4 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                           /* 0x033CF6 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                           /* 0x033CF8 move.w $1(a4),-(a0) */
    wr16(m, a0, rd16(m, r->a[4] + 1u));

    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x033CFC rts */
    return 0;
}
