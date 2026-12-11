/* ROM 0x03B780: Set debris frame sequence 0x03BA15 and sprite table 0x0C4D38, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B780 move.l #$3ba15, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003BA15u);
    /* 0x03B788 move.l #$c4d38, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4D38u);
    /* 0x03B790 bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
