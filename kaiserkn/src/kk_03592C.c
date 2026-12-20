/* ROM 0x03592C: set action D0=4 and call 0x02AA22 (stores A2+0x58=4, D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86). */
#include "kk_auto.h"

int Kk_03592C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 4u);                               /* 0x03592C move.w #$4, d0 */
    push_long(m, r, 0x00035936u);                                  /* 0x035930 jsr $2aa22.l */
    /* 0x02AA22 move.w d0, $58(a2) */
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);
    /* 0x02AA26 moveq #$8, d1 ; 0x02AA28 subq.w #$1, d1 ; 0x02AA2A bmi.w $2a500 (never taken, d1=7) */
    r->d[1] = 7u;
    /* 0x02AA2E jsr $2a8a2(pc) */
    push_long(m, r, 0x0002AA32u);
    /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w (frame yield) */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
