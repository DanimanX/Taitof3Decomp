/* ROM 0x03A650: set D0.w to 0x000D and call Kk_02AB1E (clears A2+0x58, copies D0.w to D1.w, yields 1 frame via jsr $A86). */
#include "kk_auto.h"

int Kk_03A650(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x000Du);                          /* 0x03A650 move.w #$d, d0 */
    push_long(m, r, 0x0003A65Au);                                  /* 0x03A654 jsr $2ab1e.l */
    r->pc = 0x0002AB1Eu;
    return Kk_02AB1E(m, r);
    /* 0x03A65A movea.l (a7)+, a4 .. 0x03A666 jmp (a4) (not run in this copy, not counted here: validated in another file) */
}
