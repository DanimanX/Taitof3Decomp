/* ROM 0x0332EC: continuation after 0x02AC2E call inside 0x0332BC; if Z is set (SR bit 2) branch to 0x030FF6, else load D0.w = (A0) and tail-call Kk_02A96A (which yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0332EC(const f3mem_t *m, f3regs_t *r)
{
    if ((r->sr & 0x0004u) != 0u) {                                 /* 0x0332EC beq.w $30ff6 */
        r->pc = 0x00030FF6u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                 /* 0x0332F0 move.w (a0), d0 */
    push_long(m, r, 0x000332F8u);                                  /* 0x0332F2 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
