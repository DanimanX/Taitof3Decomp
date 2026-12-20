/* ROM 0x02A96A: task segment; store D0.w to A2+0x58, set D1=7, and call 0x02A8A2 which yields 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_02A96A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02A96Au:
        goto L_02A96A;
    default:
        return -1;
    }

L_02A96A:
    /* 0x02A96A  move.w d0, $58(a2) */
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);
    /* 0x02A96E  moveq #$8, d1 ; 0x02A970  subq.w #$1, d1 ; 0x02A972  bmi.w $2a500 (never taken, d1=7) */
    r->d[1] = 7u;
    /* 0x02A976  jsr $2a8a2(pc) */
    push_long(m, r, 0x0002A97Au);
    /* 0x02A8A2  move.w #$1, -(a7) ; 0x02A8A6  jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
