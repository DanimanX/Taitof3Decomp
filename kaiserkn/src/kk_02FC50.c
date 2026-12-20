/* ROM 0x02FC50: task segment; set D0.w = 0x1A and call Kk_02A96A (stores D0.w to A2+0x58, sets D1 = 7, and yields 1 frame via 0x02A8A2 -> jsr $A86). */
#include "kk_auto.h"

int Kk_02FC50(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02FC50u:
        goto L_02FC50;
    default:
        return -1;
    }

L_02FC50:
    /* 0x02FC50  move.w #$1a, d0 */
    r->d[0] = set_word(r->d[0], 0x001Au);
    /* 0x02FC54  jsr $2a96a.l */
    push_long(m, r, 0x0002FC5Au);
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}
