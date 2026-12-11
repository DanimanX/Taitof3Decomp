/* ROM 0x03B6CC: Set debris frame sequence 0x03BA87 and sprite table 0x0C4E94, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B6CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B6CC move.l #$3ba87, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003BA87u);
    /* 0x03B6D4 move.l #$c4e94, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4E94u);
    /* 0x03B6DC bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
