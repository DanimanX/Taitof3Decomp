/* ROM 0x02CFE4: set action D0.w = 0x33 and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86); trailing bra.w 0x02C068 is after the yield. */
#include "kk_auto.h"

int Kk_02CFE4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0033u);                          /* 0x02CFE4 move.w #$33, d0 */
    push_long(m, r, 0x0002CFEEu);                                  /* 0x02CFE8 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
