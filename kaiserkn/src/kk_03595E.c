/* ROM 0x03595E: task segment; set D0.w to 0x1F and call 0x02A96A (which writes A2+0x58, sets D1=7, and yields 1 frame via jsr $A86). */
#include "kk_auto.h"

int Kk_03595E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003595Eu:
        goto L_03595E;
    default:
        return -1;
    }

L_03595E:
    r->d[0] = set_word(r->d[0], 0x001Fu);                          /* 0x03595E move.w #$1f, d0 */
    push_long(m, r, 0x00035968u);                                  /* 0x035962 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
