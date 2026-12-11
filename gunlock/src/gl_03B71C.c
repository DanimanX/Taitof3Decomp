/* ROM 0x03B71C: Set debris frame sequence 0x03B987 and sprite table 0x0C4CA8, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B71C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B71C move.l #$3b987, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003B987u);
    /* 0x03B724 move.l #$c4ca8, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4CA8u);
    /* 0x03B72C bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
