/* ROM 0x03B744: Set debris frame sequence 0x03BA15 and sprite table 0x0C4D8C, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B744(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B744 move.l #$3ba15, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003BA15u);
    /* 0x03B74C move.l #$c4d8c, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4D8Cu);
    /* 0x03B754 bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
