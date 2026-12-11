/* ROM 0x034738: emit a single XY-flipped sprite entry at A0 from (A4) */
#include "gl_auto.h"

int Gl_034738(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d5w = (uint16_t)((uint16_t)r->d[5] | 0x0300u); /* 0x03473A ori.w #$300,d5 */

    a0 -= 8u;                                           /* 0x034738 subq.l #8,a0 */
    r->d[5] = set_word(r->d[5], d5w);
    wr16(m, a0, d5w);                                   /* 0x03473E move.w d5,(a0) */
    a0 -= 4u;                                           /* 0x034740 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                           /* 0x034742 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                           /* 0x034744 move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, r->a[4]));

    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x034746 rts */
    return 0;
}
