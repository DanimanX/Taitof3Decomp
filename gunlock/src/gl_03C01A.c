/* ROM 0x03C01A: initialize particle emitter block at A4 via 0x03C02A, install tick handler 0x03C082, and tail-call 0x03C082. */
#include "gl_auto.h"

int Gl_03C01A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0003C01Eu);               /* 0x03C01A jsr $3c02a(pc) */
    if (Gl_03C02A(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 4u, 0x0003C082u);         /* 0x03C01E bra.w $3c07a ; 0x03C07A move.l #$3c082,$4(a4) */
    return Gl_03C082(m, r);                     /* fall through to 0x03C082 */
}
