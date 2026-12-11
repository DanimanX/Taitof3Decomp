/* ROM 0x03B76C: Set debris frame sequence 0x03B9F1 and sprite table 0x0C4D38, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B76C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B76C move.l #$3b9f1, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003B9F1u);
    /* 0x03B774 move.l #$c4d38, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4D38u);
    /* 0x03B77C bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
