/* ROM 0x035198: set action D0.w = 0x32 and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86); trailing bra.w 0x0337C8 is after the yield. */
#include "kk_auto.h"

int Kk_035198(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0032u);                          /* 0x035198 move.w #$32, d0 */
    push_long(m, r, 0x000351A2u);                                  /* 0x03519C jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
