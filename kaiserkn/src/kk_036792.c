/* ROM 0x036792: task segment; set D0.w to 0x0E and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via jsr $A86). */
#include "kk_auto.h"

int Kk_036792(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x000Eu);                          /* 0x036792 move.w #$e, d0 */
    push_long(m, r, 0x0003679Cu);                                  /* 0x036796 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);

    /* 0x03679C bra.w $337c8 (no capture reaches it yet, not counted) */
}
