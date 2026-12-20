/* ROM 0x03591E: set action D0.w = 0x41 and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86); trailing bra.w 0x0337C8 is after the yield. */
#include "kk_auto.h"

int Kk_03591E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0041u);                          /* 0x03591E move.w #$41, d0 */
    push_long(m, r, 0x00035928u);                                  /* 0x035922 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
