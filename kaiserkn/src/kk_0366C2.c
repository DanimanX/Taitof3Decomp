/* ROM 0x0366C2: load word (A0) into D0.w, call Kk_02A96A (stores D0.w to A2+0x58, sets D1=7, yields 1 frame via jsr $A86), then bra.w $337C8 (unreachable after yield). */
#include "kk_auto.h"

int Kk_0366C2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = rd16(m, r->a[0]);                               /* 0x0366C2 move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x000366CAu);                                  /* 0x0366C4 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
    /* 0x0366CA bra.w $337c8 (no capture reaches it yet, not counted) */
}
