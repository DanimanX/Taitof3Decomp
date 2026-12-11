/* ROM 0x03C022: initialize particle emitter block at A4 via 0x03C02A, install tick handler 0x03C200, and tail-call 0x03C200. */
#include "gl_auto.h"

int Gl_03C022(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0003C026u);               /* 0x03C022 jsr $3c02a(pc) */
    if (Gl_03C02A(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 4u, 0x0003C200u);         /* 0x03C026 bra.w $3c1f8 ; 0x03C1F8 move.l #$3c200,$4(a4) */
    return Gl_03C200(m, r);                     /* fall through to 0x03C200 */
}
