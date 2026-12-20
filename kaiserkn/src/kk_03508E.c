/* ROM 0x03508E: task segment; clear A2+0x58 and call 0x02A8A2 which yields 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_03508E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003508Eu:
        goto L_03508E;
    default:
        return -1;
    }

L_03508E:
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x03508E clr.w $58(a2) */
    push_long(m, r, 0x00035098u);                                  /* 0x035092 jsr $2a8a2.l */
    /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x00000A86u;
    return 0;
}
