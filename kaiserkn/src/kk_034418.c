/* ROM 0x034418: set D0.w to 0x1F and call Kk_02A96A (yields 1 frame via jsr $A86). */
#include "kk_auto.h"

int Kk_034418(const f3mem_t *m, f3regs_t *r)
{
    /* 0x034418  move.w #$1f, d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);
    /* 0x03441C  jsr $2a96a.l */
    push_long(m, r, 0x00034422u);
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
    /* 0x034422 jsr $2ae04.l .. 0x03443E bra.w $337c8 (no capture reaches it yet, not counted) */
}
