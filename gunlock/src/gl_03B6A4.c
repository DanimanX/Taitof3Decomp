/* ROM 0x03B6A4: Set debris frame sequence 0x03BA83 and sprite table 0x0C4F30, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B6A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B6A4 move.l #$3ba83, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003BA83u);
    /* 0x03B6AC move.l #$c4f30, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4F30u);
    /* 0x03B6B4 bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
